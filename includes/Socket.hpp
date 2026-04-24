// =============================================================================
//  includes/Socket.hpp
//  OWNER: [ostouayr]
//  PURPOSE: listening socket abstraction.  One ListenSocket per
//           host:port pair declared in the config.  Implements IFdHandler so
//           the FdRegistry can hand it POLLIN events (a new client to accept).
// =============================================================================

#ifndef SOCKET_HPP
#define SOCKET_HPP

#include "Common.hpp"
#include "FdRegistry.hpp"

class EventLoop;

class ListenSocket : public IFdHandler {
public:
	// Build + bind + listen + set non-blocking.  Throws on error.
	ListenSocket(const std::string& host,
	             int port,
	             const ServerConfig* srv_cfg,
	             EventLoop* owner);
	virtual ~ListenSocket();

	int fd() const { return _fd; }
	const ServerConfig* config() const { return _cfg; }

	// ---- IFdHandler ----
	virtual void onPollIn();   // accept() a new client, hand it to EventLoop
	virtual void onPollOut();  // never happens for a listening socket
	virtual void onPollErr();

private:
	int                   _fd;
	std::string           _host;
	int                   _port;
	const ServerConfig*   _cfg;
	EventLoop*            _loop;

	ListenSocket(const ListenSocket&);
	ListenSocket& operator=(const ListenSocket&);
};

#endif // SOCKET_HPP
