// =============================================================================
//  includes/CgiSession.hpp
//  OWNER: [oachbani]  -- fork+execve a CGI script, plumb stdin/stdout via pipes
//
//  Implements IFdHandler so its pipe fds participate in [ostouayr]'s poll loop.
//  Subject IV.3: chunked requests must be un-chunked before being fed to CGI.
//                If CGI returns no Content-Length, EOF marks end of body.
//                CGI must run in the script's directory (chdir before execve).
// =============================================================================

#ifndef CGI_SESSION_HPP
#define CGI_SESSION_HPP

#include "Common.hpp"
#include "Config.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include "FdRegistry.hpp"
#include "EventLoop.hpp"
#include <unistd.h>
#include <cctype>
#include <sys/types.h>
#include <ctime>
#include <sys/wait.h>

class EventLoop;

class CgiSession : public IFdHandler {
public:
    CgiSession(const Request& req,
               const std::string& script_fs_path,
               const std::string& interpreter,
               const LocationConfig& loc,
               Connection& conn,
               EventLoop& loop);

    ~CgiSession();

    // [oachbani]: pipe(), fork(), dup2(), execve(). Registers pipe fds
    //             with EventLoop's FdRegistry. Returns false on syscall failure
    //             (caller must respond with 500).
    bool start();

    // [oachbani]: child stdout has data -> read into _cgi_output
    virtual void onPollIn(int fd);
    // [oachbani]: child stdin is writable -> push next chunk of req body
    virtual void onPollOut(int fd);
    // [oachbani]: pipe error -> kill child, mark finished
    virtual void onPollErr(int fd);

    // [oachbani]: true if started_at is older than CGI timeout (e.g. 10s)
    bool isTimedOut() const;

    // [oachbani]: SIGTERM (then SIGKILL) the child, close pipes
    void kill();

    // [oachbani]: waitpid(WNOHANG); on exit, parse _cgi_output -> _response
    void reapChild();

    bool             finished() const;
    const Response&  response() const;

private:
    const Request&        _req;
    std::string           _script_path;
    std::string           _interpreter;
    const LocationConfig& _loc;
    Connection&           _conn;
    EventLoop&            _loop;

    pid_t                 _pid;
    int                   _pipe_in[2];      // server -> child stdin
    int                   _pipe_out[2];     // child stdout -> server
    std::size_t           _body_written;    // bytes of req.body sent to child
    std::vector<char>     _cgi_output;
    std::time_t           _started_at;
    bool                  _finished;
    bool                  _child_reaped;
    Response              _response;

    // [oachbani]: build the envp array (REQUEST_METHOD, QUERY_STRING, ...)
    std::vector<std::string> buildEnv() const;

    // [oachbani]: split _cgi_output at \r\n\r\n into headers + body,
    //             populate _response.
    void parseCgiOutput();
    void closePipeFd(int& fd);
    void finishWithStatus(int status_code);
    void finalizeCgiOutput();
    void notifyIfFinished();

    CgiSession(const CgiSession&);
    CgiSession& operator=(const CgiSession&);
};

#endif // CGI_SESSION_HPP
