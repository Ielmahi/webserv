// =============================================================================
//  src/cgi/CgiSession.cpp
//  OWNER: [oachbani]
//
//  fork+execve a CGI script, pipe its stdin/stdout, integrate with poll().
//  This is the highest-risk module in the project. Read the subject IV.3
//  CGI bullet points carefully before starting.
// =============================================================================

#include "CgiSession.hpp"
#include "EventLoop.hpp"
#include <fcntl.h>
#include <limits.h>
#include <signal.h>

CgiSession::CgiSession(const Request& req,
                       const std::string& script_fs_path,
                       const std::string& interpreter,
                       const LocationConfig& loc,
                       Connection& conn,
                       EventLoop& loop)
    : _req(req), _script_path(script_fs_path), _interpreter(interpreter),
      _loc(loc), _conn(conn), _loop(loop),
      _pid(-1), _body_written(0), _cgi_output(),
      _started_at(0), _finished(false), _child_reaped(false), _response() {
      _pipe_in[0]  = _pipe_in[1]  = -1;
      _pipe_out[0] = _pipe_out[1] = -1;
}

CgiSession::~CgiSession() {
    if (_pid > 0 && !_child_reaped) {
        ::kill(_pid, SIGKILL);
        waitpid(_pid, NULL, 0);
        _child_reaped = true;
    }
    closePipeFd(_pipe_in[0]);
    closePipeFd(_pipe_in[1]);
    closePipeFd(_pipe_out[0]);
    closePipeFd(_pipe_out[1]);
}

bool CgiSession::start() {
    if (pipe(_pipe_in) < 0)
        return false;
    if (pipe(_pipe_out)< 0)
    {
        closePipeFd(_pipe_in[0]);
        closePipeFd(_pipe_in[1]);
        return false;        
    }
    _pid = fork();
    if (_pid < 0)
    {
        closePipeFd(_pipe_in[0]);
        closePipeFd(_pipe_in[1]);
        closePipeFd(_pipe_out[0]);
        closePipeFd(_pipe_out[1]);
        return false;
    }
    if (_pid == 0)
    {
        close(_pipe_in[1]);
        close(_pipe_out[0]);

        dup2(_pipe_in[0], STDIN_FILENO);
        dup2(_pipe_out[1], STDOUT_FILENO);

        close(_pipe_in[0]);
        close(_pipe_out[1]);

        std :: string filename = _script_path;
        size_t last_slash = _script_path.find_last_of('/');
        if (last_slash != std::string::npos)
        {
            std :: string dir = _script_path.substr(0, last_slash);
            chdir(dir.c_str());
            filename = _script_path.substr(last_slash + 1);
        }
        char *argv[3];
        argv[0] = const_cast <char*>(_interpreter.c_str());
        argv[1] = const_cast<char*>(filename.c_str());
        argv[2] = NULL;

        std::vector<std :: string> env_strings = this->buildEnv();
        std::vector<char*> envp;
        for (size_t i = 0; i < env_strings.size(); i++)
            envp.push_back(const_cast<char*>(env_strings[i].c_str()));
        envp.push_back(NULL);

        execve(argv[0], argv, &envp[0]);
        std :: exit(EXIT_FAILURE);
    }
    close(_pipe_in[0]);
    _pipe_in[0] = -1;
    close(_pipe_out[1]);
    _pipe_out[1] = -1;
    fcntl(_pipe_in[1], F_SETFL, O_NONBLOCK);
    fcntl(_pipe_out[0], F_SETFL, O_NONBLOCK);
    _loop.registry().registerFd(_pipe_in[1], POLLOUT, this);
    _loop.registry().registerFd(_pipe_out[0], POLLIN, this);
    
    _started_at = std::time(NULL);
    return true;
}

void CgiSession::onPollIn(int fd) {
    char buffer[64536];

    ssize_t bytes_readed = read(fd, buffer, sizeof(buffer));
    if (bytes_readed > 0)
    {
        _cgi_output.insert(_cgi_output.end() , buffer, buffer + bytes_readed);
        return;
    }
    else if (bytes_readed == 0)
    {
        closePipeFd(_pipe_out[0]);
        this->finalizeCgiOutput();
    }
    else if (bytes_readed == -1)
    {
        closePipeFd(_pipe_out[0]);
        finishWithStatus(500);
    }
}

void CgiSession::onPollOut(int fd) 
{
    size_t total_size = _req.body.size();
    if (total_size == 0)
    {
        closePipeFd(_pipe_in[1]);
        return;
    }
    size_t bytes_remaining = total_size - _body_written;
    size_t chunk_size = 64000;

    if (bytes_remaining < chunk_size)
        chunk_size = bytes_remaining;
    ssize_t bytes_sent = write(fd, &_req.body[0] + _body_written, chunk_size);
    if (bytes_sent > 0 )
        _body_written += bytes_sent;
    else if ( bytes_sent == -1)
    {
        closePipeFd(_pipe_in[1]);
        finishWithStatus(500);
        return ;
    }
    if (_body_written >= total_size)
    {
        closePipeFd(_pipe_in[1]);
    }
}

void CgiSession::onPollErr(int fd) {
    if (fd == _pipe_out[0])
    {
        char buffer[64536];
        ssize_t bytes_readed = read(fd, buffer, sizeof(buffer));
        while (bytes_readed > 0)
        {
            _cgi_output.insert(_cgi_output.end(), buffer, buffer + bytes_readed);
            bytes_readed = read(fd, buffer, sizeof(buffer));
        }
        closePipeFd(_pipe_out[0]);
        finalizeCgiOutput();
        return;
    }
    if (fd == _pipe_in[1])
    {
        closePipeFd(_pipe_in[1]);
        if (_pipe_out[0] == -1)
            finishWithStatus(502);
    }
}

bool CgiSession::isTimedOut() const {
    const int CGI_TIMEOUT = 10;

    if (_finished || _started_at == 0)
        return false;
    return (time(NULL) - _started_at) > CGI_TIMEOUT;
}

void CgiSession::kill() {
    if (_finished)
        return;
    closePipeFd(_pipe_in[0]);
    closePipeFd(_pipe_in[1]);
    closePipeFd(_pipe_out[0]);
    closePipeFd(_pipe_out[1]);
    if (_pid > 0 && !_child_reaped)
    {
        ::kill(_pid, SIGKILL);
        waitpid(_pid, NULL, 0);
        _child_reaped = true;
    }
    _response.setStatus(504);
    _finished = true;
    notifyIfFinished();
}

void CgiSession::reapChild() {
    int status;
    pid_t result = waitpid(_pid, &status, WNOHANG);
    if (result == _pid)
        _child_reaped = true;
    this->parseCgiOutput();
}

bool             CgiSession::finished() const { return _finished; }
const Response&  CgiSession::response() const { return _response; }

std::vector<std::string> CgiSession::buildEnv() const {
   std::vector<std::string> env;

    env.push_back("GATEWAY_INTERFACE=CGI/1.1");
    env.push_back("SERVER_PROTOCOL=" + _req.version); 
    env.push_back("SERVER_SOFTWARE=Webserv/1.0");

    env.push_back("REQUEST_METHOD=" + _req.method_str);
    env.push_back("SCRIPT_NAME=" + _script_path);
    // Required by the 42 cgi_tester: it builds a URL from HTTP_HOST + REQUEST_URI
    // and refuses to run without PATH_INFO. _req.uri keeps the query string,
    // _req.path is the decoded path with the query stripped.
    env.push_back("REQUEST_URI=" + _req.uri);
    env.push_back("PATH_INFO=" + _req.path);
    // Required by PHP's CGI SAPI to select the script and pass its
    // force-redirect safety check.  Other CGI interpreters ignore them.
    std::string script_filename = _script_path;
    char working_directory[PATH_MAX];
    if (!_script_path.empty() && _script_path[0] != '/'
        && getcwd(working_directory, sizeof(working_directory)) != NULL)
    {
        std::string::size_type slash = _script_path.find_last_of('/');
        std::string filename = (slash == std::string::npos)
            ? _script_path : _script_path.substr(slash + 1);
        script_filename = std::string(working_directory) + "/" + filename;
    }
    env.push_back("SCRIPT_FILENAME=" + script_filename);
    env.push_back("REDIRECT_STATUS=1");
    env.push_back("QUERY_STRING=" + _req.query);

    std::string contentType = _req.getHeader("content-type");
    if (!contentType.empty()) {
        env.push_back("CONTENT_TYPE=" + contentType);
    }

    std::string contentLength = _req.getHeader("content-length");
    if (!contentLength.empty()) {
        env.push_back("CONTENT_LENGTH=" + contentLength);
    }

    std::map<std::string, std::string>::const_iterator it = _req.headers.begin();
    for (; it != _req.headers.end(); ++it) {
        std::string key = it->first;
        std::string value = it->second;
        if (key == "content-type" || key == "content-length") {
            continue;
        }
    std::string env_key = "HTTP_";
        for (size_t i = 0 ; i < key.length(); i++)
        {
            if (key[i] == '-')
                env_key += '_';
            else
                env_key += std::toupper(key[i]);
        }
        env.push_back(env_key + "=" + value);
    }
    return env;
}

void CgiSession::parseCgiOutput() {
    const char separator [] = "\r\n\r\n";

    std::vector<char>::iterator split_pos = std :: search(_cgi_output.begin(), _cgi_output.end(), separator, separator + 4);

    if (split_pos == _cgi_output.end())
    {
        _response.setStatus(502);
        _finished = true;
        return;
    }

    std :: vector<char> :: iterator body_start = split_pos + 4;
    _response.body.assign(body_start, _cgi_output.end());
    std :: string header_text(_cgi_output.begin(), split_pos + 2);

    _response.setStatus(200);
    size_t line_start = 0;
    size_t line_end = header_text.find("\r\n");

    while (line_end != std :: string::npos)
    {
        std :: string line = header_text.substr(line_start , line_end - line_start);
        size_t colon_pos = line.find(":");

        if (colon_pos != std :: string::npos)
        {
            std :: string key = line.substr(0, colon_pos);
            std :: string value = line.substr(colon_pos + 1);

            for (size_t i = 0; i < key.length(); ++i) {
                key[i] = std::tolower(key[i]);
            }

            size_t value_start = value.find_first_not_of(" \t");
            if (value_start != std::string::npos) {
                value = value.substr(value_start);
            } else {
                value = "";
            }
            if (key == "status")
            {
                int custom_status = std :: atoi(value.c_str());
                if (custom_status > 0)
                    _response.setStatus(custom_status);
            }
            else
                _response.setHeader(key, value);
        }
        line_start = line_end + 2;
        line_end = header_text.find("\r\n", line_start);
    }
    _finished = true;
}

void CgiSession::closePipeFd(int& fd) {
    if (fd == -1)
        return;
    _loop.registry().unregisterFd(fd);
    close(fd);
    fd = -1;
}

void CgiSession::finishWithStatus(int status_code) {
    if (_finished)
        return;
    _response.setStatus(status_code);
    _finished = true;
    notifyIfFinished();
}

void CgiSession::finalizeCgiOutput() {
    if (_finished)
        return;
    if (_pid > 0 && !_child_reaped)
    {
        int status;
        pid_t result = waitpid(_pid, &status, WNOHANG);
        if (result == _pid)
            _child_reaped = true;
    }
    if (_cgi_output.empty())
    {
        _response.setStatus(502);
        _finished = true;
    }
    else
        parseCgiOutput();
    notifyIfFinished();
}

void CgiSession::notifyIfFinished() {
    if (_finished)
        _loop.completeCgi(_conn);
}
