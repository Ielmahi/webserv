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
    // TODO [oachbani]:
    //   _pipe_in[0]  = _pipe_in[1]  = -1;
    //   _pipe_out[0] = _pipe_out[1] = -1;
}

CgiSession::~CgiSession() {
    // TODO [oachbani]:
    //   close any of the four pipe fds that are still open.
    //   if (_pid > 0 && !_child_reaped) {
    //       kill(_pid, SIGKILL);
    //       waitpid(_pid, NULL, 0);     // brief blocking is fine on shutdown
    //   }
}

bool CgiSession::start() {
    // TODO [oachbani]:
    //   1. pipe(_pipe_in);   pipe(_pipe_out);   on -1 return false.
    //   2. set parent-side fds non-blocking with fcntl(F_SETFL, O_NONBLOCK):
    //        parent will write to _pipe_in[1]   (child reads from [0])
    //        parent will read  from _pipe_out[0](child writes to [1])
    //   3. _started_at = time(NULL);
    //   4. _pid = fork();
    //      child (pid == 0):
    //         dup2(_pipe_in[0],  STDIN_FILENO);
    //         dup2(_pipe_out[1], STDOUT_FILENO);
    //         close all four pipe fds in child.
    //         chdir to dirname(_script_path);     // subject IV.3
    //         build argv = { interpreter, basename(script), NULL }
    //                  or  { script,                    NULL } if interpreter == ""
    //         build envp from buildEnv() -> char*[]
    //         execve(...). If returns: _exit(1) -- never run parent code in child.
    //      parent:
    //         close child-side fds (_pipe_in[0], _pipe_out[1]).
    //         register both parent fds with the FdRegistry:
    //             _loop.registry().registerFd(_pipe_in[1],  POLLOUT, this);
    //             _loop.registry().registerFd(_pipe_out[0], POLLIN,  this);
    //         if request body is empty: close _pipe_in[1] now (signals EOF).
    //   5. return true.
    return false;
}

void CgiSession::onPollIn(int fd) {
    // TODO [oachbani]: read up to 64KiB from `fd` (which == _pipe_out[0]),
    //                  append to _cgi_output. On 0 bytes: EOF -> close
    //                  _pipe_out[0], unregisterFd, reapChild().
    (void)fd;
}

void CgiSession::onPollOut(int fd) {
    // TODO [oachbani]: write next chunk of _req.body starting at _body_written
    //                  to `fd` (== _pipe_in[1]). Update _body_written.
    //                  When all body sent: close _pipe_in[1], unregisterFd
    //                  (so child sees EOF on stdin -- subject IV.3 says CGI
    //                  expects EOF for chunked-unchunked bodies).
    (void)fd;
}

void CgiSession::onPollErr(int fd) {
    // TODO [oachbani]: kill(); _finished = true; _response = 502 Bad Gateway.
    (void)fd;
}

bool CgiSession::isTimedOut() const {
    // TODO [oachbani]:
    //   const int CGI_TIMEOUT = 10;   // seconds; tune later
    //   return (time(NULL) - _started_at) > CGI_TIMEOUT;
    return false;
}

void CgiSession::kill() {
    // TODO [oachbani]:
    //   if (_pid > 0) ::kill(_pid, SIGTERM);
    //   record a "needs SIGKILL" timestamp; if still alive after 1s, SIGKILL.
    //   close all open pipe fds, unregisterFd().
    //   _finished = true.
}

void CgiSession::reapChild() {
    // TODO [oachbani]:
    //   int status;
    //   pid_t r = waitpid(_pid, &status, WNOHANG);
    //   if (r == 0) return;        // child still running, retry next tick
    //   _child_reaped = true;
    //   parseCgiOutput();
    //   _finished = true;
}

bool             CgiSession::finished() const { return _finished; }
const Response&  CgiSession::response() const { return _response; }

std::vector<std::string> CgiSession::buildEnv() const {
    // TODO [oachbani]: standard CGI/1.1 env vars (RFC 3875). At minimum:
    //   GATEWAY_INTERFACE=CGI/1.1
    //   SERVER_PROTOCOL=HTTP/1.1
    //   SERVER_SOFTWARE=webserv/1.0
    //   SERVER_NAME, SERVER_PORT
    //   REQUEST_METHOD = req.method_str
    //   QUERY_STRING   = req.query
    //   PATH_INFO, SCRIPT_NAME, SCRIPT_FILENAME
    //   CONTENT_TYPE   = req.getHeader("content-type")
    //   CONTENT_LENGTH = req.body.size()  (as string)
    //   REMOTE_ADDR    (from conn.client_addr)
    //   For every other request header X-Foo: HTTP_X_FOO=<value> (uppercased,
    //   '-' -> '_').
    return std::vector<std::string>();
}

void CgiSession::parseCgiOutput() {
    // TODO [oachbani]:
    //   1. Find "\r\n\r\n" (or "\n\n") in _cgi_output -- separates CGI
    //      headers from body.
    //   2. Parse headers like an HTTP response:
    //        Status: 302 Found    -> sets _response.status_code
    //        Content-Type: ...    -> goes to _response.headers
    //        Location: ...        -> implies 302 if no Status given
    //   3. Default status is 200 if no Status header.
    //   4. _response.body = bytes after the blank line.
    //   5. If CGI output had no Content-Length, the EOF we already saw on
    //      stdout marks end of body (subject IV.3).
}
