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

    bool start();

    virtual void onPollIn(int fd);

    virtual void onPollOut(int fd);

    virtual void onPollErr(int fd);

    bool isTimedOut() const;

    void kill();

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
    int                   _pipe_in[2];
    int                   _pipe_out[2];
    std::size_t           _body_written;
    std::vector<char>     _cgi_output;
    std::time_t           _started_at;
    bool                  _finished;
    bool                  _child_reaped;
    Response              _response;

    std::vector<std::string> buildEnv() const;

    void parseCgiOutput();
    void closePipeFd(int& fd);
    void finishWithStatus(int status_code);
    void finalizeCgiOutput();
    void notifyIfFinished();

    CgiSession(const CgiSession&);
    CgiSession& operator=(const CgiSession&);
};

#endif
