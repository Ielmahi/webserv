// =============================================================================
//  src/net/Connection.cpp
//  OWNER: [ostouayr]
//  PURPOSE: per-client handler.  Implements the state machine transition
//           from reading -> routing -> writing.
//
//  M1 BEHAVIOR (current): "echo server".  Everything received is copied to
//  send_buf and sent back.  This proves the poll loop, non-blocking I/O and
//  buffer management work end-to-end before the HTTP layer exists.
//
//  HOW TO MOVE TO M2 (hello-world HTTP, [ilelmahi] + [ostouayr] job):
//      - replace the "echo" block below with:
//          ParseResult pr = parser->feedBytes(buf, nread, current_request);
//          if (pr == PR_COMPLETE) {
//              CgiSession* cgi = 0;
//              current_response = Router::route(current_request,
//                                               *server_cfg, &cgi);
//              if (cgi) { cgi_session = cgi; state = CS_CGI_RUNNING; ... }
//              else {
//                  send_buf = ResponseSerializer::serialize(current_response);
//                  state    = CS_WRITING_RESPONSE;
//                  loop->registry().setWritable(fd, true);
//              }
//          }
//          else if (pr == PR_ERROR) { build 400, same as above }
// =============================================================================

#include "Connection.hpp"
#include "EventLoop.hpp"
#include "RequestParser.hpp"
#include "CgiSession.hpp"

#include <sys/socket.h>
#include <unistd.h>
#include <iostream>

static const std::size_t RECV_CHUNK = 4096;

Connection::Connection(int fd_,
                       const struct sockaddr_in& addr,
                       const ServerConfig* srv,
                       EventLoop* owner)
	: fd(fd_)
	, client_addr(addr)
	, server_cfg(srv)
	, state(CS_READING_REQUEST)
	, recv_buf()
	, send_buf()
	, send_off(0)
	, parser(new RequestParser())
	, current_request()
	, current_response()
	, cgi_session(0)
	, last_activity(std::time(0))
	, loop(owner)
{}

Connection::~Connection() {
	if (parser)      { delete parser;      parser      = 0; }
	if (cgi_session) { delete cgi_session; cgi_session = 0; }
	if (fd >= 0)     { ::close(fd);        fd          = -1; }
}

bool Connection::isIdle(std::time_t now, int timeout_seconds) const {
	return (now - last_activity) > timeout_seconds;
}

// ---------------------------------------------------------------------------
// onPollIn: bytes ready to read from the client.
// ---------------------------------------------------------------------------
void Connection::onPollIn() {
	char buf[RECV_CHUNK];
	const ssize_t n = ::recv(fd, buf, sizeof(buf), 0);

	// Per the subject, we cannot inspect errno after recv().  We can only
	// branch on the return value.
	if (n <= 0) {
		// n == 0: peer closed cleanly.  n < 0 on a non-blocking socket after
		// poll said POLLIN is treated as a hard error: close the client.
		loop->closeConnection(fd);
		return;
	}

	last_activity = std::time(0);

	// -------------------- M1 ECHO  ---------------------------------------
	// TODO [ostouayr + ilelmahi]: replace this block with the real pipeline
	// (see the HOW TO MOVE TO M2 comment at the top of the file).
	send_buf.insert(send_buf.end(), buf, buf + n);
	state = CS_WRITING_RESPONSE;
	loop->registry().setWritable(fd, true);
	// ----------------------------------------------------------------------
}

// ---------------------------------------------------------------------------
// onPollOut: socket has room to send.
// ---------------------------------------------------------------------------
void Connection::onPollOut() {
	if (send_off >= send_buf.size()) {
		// Nothing left to send — stop asking for POLLOUT.
		loop->registry().setWritable(fd, false);

		// For M1 we leave the connection open so the user can keep echoing.
		// When [ilelmahi] implements HTTP, switch to:
		//   - "Connection: close"  -> loop->closeConnection(fd);
		//   - keep-alive           -> reset parser/current_request/send_buf,
		//                             set state = CS_READING_REQUEST.
		return;
	}

	const std::size_t remaining = send_buf.size() - send_off;
	const ssize_t     sent      = ::send(fd,
	                                     &send_buf[send_off],
	                                     remaining,
	                                     0);
	if (sent <= 0) {
		// Cannot check errno; treat any failure as peer gone.
		loop->closeConnection(fd);
		return;
	}
	send_off += static_cast<std::size_t>(sent);
	last_activity = std::time(0);

	// If we drained everything, clear the buffer so it doesn't grow unboundedly
	// across successive echo exchanges.
	if (send_off == send_buf.size()) {
		send_buf.clear();
		send_off = 0;
		loop->registry().setWritable(fd, false);
	}
}

void Connection::onPollErr() {
	loop->closeConnection(fd);
}
