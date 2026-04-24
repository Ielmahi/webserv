// =============================================================================
//  includes/CgiSession.hpp
//  OWNER: [oachbani]
//  PURPOSE: one running CGI child process.  Created by Router when the URI
//           matches a CGI extension.  Owns two pipes (child stdin, child
//           stdout) and the PID.  Implements IFdHandler so its pipe fds can
//           live in the same poll() loop as everything else (critical: the
//           subject forbids any fd outside the single poll loop).
//
//  LIFECYCLE:
//    1. ctor stores args (interpreter, script path, env, body bytes).
//    2. start(FdRegistry&, EventLoop*, Connection*):
//         - pipe() x2, fork(), execve() in child
//         - parent closes unused ends, sets both fds non-blocking
//         - registerFd on stdin-pipe (POLLOUT) and stdout-pipe (POLLIN)
//    3. onPollOut: write a chunk of request body to child stdin.  When done,
//       close() stdin pipe, unregister from FdRegistry.
//    4. onPollIn: read child stdout into _output until EOF.
//    5. When child exits (waitpid WNOHANG returns pid>0) and stdout EOF is
//       reached: parse CGI headers/body, build Response, flip the owning
//       Connection state from CS_CGI_RUNNING to CS_WRITING_RESPONSE.
//    6. Timeout check: EventLoop calls isTimedOut(); if true, kill() with
//       SIGTERM (escalate to SIGKILL after a grace period), then 504.
// =============================================================================

#ifndef CGI_SESSION_HPP
#define CGI_SESSION_HPP

#include "Common.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include "Config.hpp"
#include "FdRegistry.hpp"

#include <ctime>
#include <sys/types.h>

class EventLoop;
class Connection;

class CgiSession : public IFdHandler {
public:
	CgiSession(const Request& req,
	           const LocationConfig& loc,
	           const std::string& fs_path,
	           const ServerConfig& srv);
	virtual ~CgiSession();

	// pipe + fork + execve.  Registers both pipe ends with registry.
	// [oachbani] TODO: implement the full lifecycle described at top.
	void start(FdRegistry& registry, EventLoop* loop, Connection* owner);

	// Timeout / reaping helpers, called once per loop iteration by EventLoop.
	bool isTimedOut(std::time_t now) const;
	void sendSignal(int sig);
	bool reapIfExited();  // calls waitpid(WNOHANG); returns true if child gone

	// Once finished, Router/Connection copies this out.
	const Response& buildResponse();

	// ---- IFdHandler ----
	virtual void onPollIn();   // stdout pipe readable
	virtual void onPollOut();  // stdin pipe writable
	virtual void onPollErr();

private:
	// inputs
	std::string                        _interpreter;  // e.g. /usr/bin/php-cgi
	std::string                        _script_path;  // filesystem path to the script
	std::vector<char>                  _stdin_body;   // un-chunked request body
	std::map<std::string, std::string> _env;          // built from req + srv in start()

	// child + pipes
	pid_t       _pid;
	int         _stdin_pipe_w;   // parent writes request body here
	int         _stdout_pipe_r;  // parent reads CGI output here
	std::size_t _stdin_off;      // bytes already written

	// accumulators
	std::vector<char>  _raw_output;  // entire child stdout
	bool               _stdout_eof;
	bool               _exited;
	int                _exit_status;
	std::time_t        _start_time;

	// result
	Response           _response;
	bool               _response_built;

	// back-refs for cleanup / state handoff
	FdRegistry*  _registry;
	EventLoop*   _loop;
	Connection*  _owner;

	void buildEnvFromRequest(const Request& req, const ServerConfig& srv);
	void parseOutputAndFillResponse();

	CgiSession(const CgiSession&);
	CgiSession& operator=(const CgiSession&);
};

#endif // CGI_SESSION_HPP
