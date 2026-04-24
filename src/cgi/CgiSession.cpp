// =============================================================================
//  src/cgi/CgiSession.cpp
//  OWNER: [oachbani]
//  PURPOSE: one running CGI child.  STUB.  This is the hardest file in the
//           project — read the entire CgiSession.hpp header before starting.
// =============================================================================

#include "CgiSession.hpp"
#include "EventLoop.hpp"
#include "Connection.hpp"
#include "ErrorPages.hpp"

#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <cerrno>
#include <cstdlib>

// Timeout after which we kill the CGI process (subject: "A request to your
// server should never hang indefinitely").
static const int CGI_TIMEOUT_SECONDS = 10;

CgiSession::CgiSession(const Request& req,
                       const LocationConfig& loc,
                       const std::string& fs_path,
                       const ServerConfig& srv)
	: _interpreter()
	, _script_path(fs_path)
	, _stdin_body(req.body)
	, _env()
	, _pid(-1)
	, _stdin_pipe_w(-1)
	, _stdout_pipe_r(-1)
	, _stdin_off(0)
	, _raw_output()
	, _stdout_eof(false)
	, _exited(false)
	, _exit_status(0)
	, _start_time(0)
	, _response()
	, _response_built(false)
	, _registry(0)
	, _loop(0)
	, _owner(0)
{
	// TODO [oachbani]: pick the interpreter by looking at `fs_path`'s
	// extension and loc.cgi[ext].  Store the full path in _interpreter.
	(void)loc;

	buildEnvFromRequest(req, srv);
}

CgiSession::~CgiSession() {
	// Defensive cleanup.  Under normal operation, start()'s pipes are closed
	// and the child is reaped long before this runs.
	if (_stdin_pipe_w  >= 0) ::close(_stdin_pipe_w);
	if (_stdout_pipe_r >= 0) ::close(_stdout_pipe_r);
	if (_pid > 0 && !_exited) {
		::kill(_pid, SIGKILL);
		int st;
		::waitpid(_pid, &st, 0);
	}
}

// ---- env (CGI/1.1) --------------------------------------------------------
void CgiSession::buildEnvFromRequest(const Request& req, const ServerConfig& srv) {
	(void)req;
	(void)srv;
	// TODO [oachbani]: populate the canonical CGI environment variables.
	//   REQUEST_METHOD    = req.method_str
	//   REQUEST_URI       = req.uri
	//   QUERY_STRING      = req.query
	//   PATH_INFO         = ...                     (see CGI 1.1 spec)
	//   SCRIPT_NAME       = mapped URI path
	//   SCRIPT_FILENAME   = _script_path            (php wants this)
	//   CONTENT_LENGTH    = (req.body.size())
	//   CONTENT_TYPE      = req.getHeader("content-type")
	//   SERVER_PROTOCOL   = "HTTP/1.1"
	//   SERVER_NAME       = srv.host
	//   SERVER_PORT       = srv.port (as string)
	//   GATEWAY_INTERFACE = "CGI/1.1"
	//   REDIRECT_STATUS   = "200"                   (php-cgi requires this)
	//   For each request header H: V  ->  HTTP_H (uppercase, '-' -> '_')
}

// ---- start() --------------------------------------------------------------
void CgiSession::start(FdRegistry& registry, EventLoop* loop, Connection* owner) {
	_registry = &registry;
	_loop     = loop;
	_owner    = owner;
	_start_time = std::time(0);

	// TODO [oachbani]:
	//   1. int in_pipe[2], out_pipe[2];
	//      pipe(in_pipe); pipe(out_pipe);
	//   2. pid = fork();
	//      if pid == 0 (child):
	//          - dup2(in_pipe[0],  STDIN_FILENO);
	//          - dup2(out_pipe[1], STDOUT_FILENO);
	//          - close all 4 pipe fds (after dup2, the originals are no
	//            longer needed in the child).
	//          - chdir() to the script's directory (subject: "run in the
	//            correct directory for relative path file access").
	//          - build argv { interpreter, script_path, NULL }
	//          - build envp from _env
	//          - execve(interpreter, argv, envp);
	//          - exit(127) if exec fails (do NOT throw in the child).
	//      else parent:
	//          - close in_pipe[0] and out_pipe[1] (child-only ends).
	//          - fcntl(F_SETFL, O_NONBLOCK) on both retained fds.
	//          - _stdin_pipe_w  = in_pipe[1];
	//            _stdout_pipe_r = out_pipe[0];
	//          - registry.registerFd(_stdin_pipe_w,  POLLOUT, this);
	//            registry.registerFd(_stdout_pipe_r, POLLIN,  this);
	//          - If _stdin_body.empty(): close(_stdin_pipe_w) and
	//            unregister immediately so the child sees EOF.
	(void)registry;
	(void)loop;
	(void)owner;
}

// ---- IFdHandler methods ---------------------------------------------------
void CgiSession::onPollIn() {
	// TODO [oachbani]:
	//   char buf[4096];
	//   ssize_t n = read(_stdout_pipe_r, buf, sizeof(buf));
	//   n <= 0 -> close pipe, unregister, _stdout_eof = true.
	//   n  > 0 -> _raw_output.append(buf, n).
	//   If _stdout_eof AND _exited -> parseOutputAndFillResponse();
	//     hand Response back to _owner and flip its state.
}

void CgiSession::onPollOut() {
	// TODO [oachbani]:
	//   Feed the next slice of _stdin_body:
	//     ssize_t n = write(_stdin_pipe_w,
	//                       &_stdin_body[_stdin_off],
	//                       _stdin_body.size() - _stdin_off);
	//   n <= 0 -> close, unregister (child died).
	//   _stdin_off += n.
	//   When _stdin_off == _stdin_body.size() -> close + unregister
	//     (EOF on child's stdin is what tells it "request body is over").
}

void CgiSession::onPollErr() {
	// Pipe peer gone.  Treat same as EOF.
	if (_stdin_pipe_w  >= 0) {
		_registry->unregisterFd(_stdin_pipe_w);
		::close(_stdin_pipe_w);
		_stdin_pipe_w = -1;
	}
	if (_stdout_pipe_r >= 0) {
		_registry->unregisterFd(_stdout_pipe_r);
		::close(_stdout_pipe_r);
		_stdout_pipe_r = -1;
		_stdout_eof    = true;
	}
}

// ---- lifecycle helpers ----------------------------------------------------
bool CgiSession::isTimedOut(std::time_t now) const {
	return (now - _start_time) > CGI_TIMEOUT_SECONDS;
}

void CgiSession::sendSignal(int sig) {
	if (_pid > 0 && !_exited) ::kill(_pid, sig);
}

bool CgiSession::reapIfExited() {
	if (_pid <= 0 || _exited) return _exited;
	int status = 0;
	pid_t r = ::waitpid(_pid, &status, WNOHANG);
	if (r == _pid) {
		_exited      = true;
		_exit_status = status;
		return true;
	}
	return false;
}

void CgiSession::parseOutputAndFillResponse() {
	// TODO [oachbani]:
	//   CGI output begins with header lines (name: value\r\n) terminated by
	//   \r\n\r\n (or \n\n).  Parse them:
	//     - "Status: 200 OK" (non-standard but common) -> status_code
	//     - "Content-Type: ..." -> forward verbatim
	//     - anything else       -> forward verbatim
	//   If no Status header, default to 200.
	//   The rest of the bytes become Response::body.
	//   If no Content-Length header and the CGI produced data, we use the
	//   size we have (subject notes "EOF marks end of CGI output").
	_response.setStatus(501);
	_response.setHeader("Content-Type", "text/plain");
	_response.setBodyFromString("CGI output parsing not yet implemented\n");
	_response_built = true;
}

const Response& CgiSession::buildResponse() {
	if (!_response_built) parseOutputAndFillResponse();
	return _response;
}
