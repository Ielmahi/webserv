// =============================================================================
//  includes/Connection.hpp
//  OWNER: [ostouayr]   (layout is shared; ilelmahi & oachbani read/mutate
//                       specific fields via documented entry-points only)
//  PURPOSE: one struct per accepted client.  Lives from accept() until
//           disconnect.  Central piece — do NOT add fields without peer review.
// =============================================================================

#ifndef CONNECTION_HPP
#define CONNECTION_HPP

#include "Common.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include "FdRegistry.hpp"

#include <netinet/in.h>
#include <ctime>

class EventLoop;

class Connection : public IFdHandler {
public:
	// --- identity / transport ----------------------------------------------
	int                 fd;
	struct sockaddr_in  client_addr;

	// --- which server (from config) accepted this client -------------------
	const ServerConfig* server_cfg;

	// --- state machine (see ConnState in Common.hpp) -----------------------
	ConnState           state;

	// --- I/O buffers (owned by ostouayr, read by ilelmahi) -----------------
	std::vector<char>   recv_buf;  // raw bytes from recv(), consumed by parser
	std::vector<char>   send_buf;  // wire-format response, drained by send()
	std::size_t         send_off;  // how many bytes of send_buf have been sent

	// --- HTTP state (owned by ilelmahi) ------------------------------------
	RequestParser*      parser;
	Request             current_request;
	Response            current_response;

	// --- CGI state (owned by oachbani) -------------------------------------
	CgiSession*         cgi_session;  // NULL unless state == CS_CGI_RUNNING

	// --- timeout tracking (owned by ostouayr) ------------------------------
	std::time_t         last_activity;

	// --- back-reference so handlers can call loop.setWritable etc. ---------
	EventLoop*          loop;

	Connection(int fd,
	           const struct sockaddr_in& addr,
	           const ServerConfig* srv,
	           EventLoop* owner);
	virtual ~Connection();

	// True when now - last_activity > timeout_seconds.
	bool isIdle(std::time_t now, int timeout_seconds) const;

	// ---- IFdHandler ----
	virtual void onPollIn();
	virtual void onPollOut();
	virtual void onPollErr();

private:
	// non-copyable
	Connection(const Connection&);
	Connection& operator=(const Connection&);
};

#endif // CONNECTION_HPP
