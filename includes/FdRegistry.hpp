// =============================================================================
//  includes/FdRegistry.hpp
//  OWNER: [ostouayr]
//  PURPOSE: single source of truth for every fd watched by poll().  Anyone who
//           needs to add an fd (listen sockets, client sockets, CGI pipes)
//           goes through this API.  NOBODY outside this class touches a raw
//           pollfd array.  Ever.
// =============================================================================

#ifndef FD_REGISTRY_HPP
#define FD_REGISTRY_HPP

#include "Common.hpp"
#include <poll.h>

// Handler interface.  Every fd registered with FdRegistry points at an
// IFdHandler.  When poll() reports a readiness event, FdRegistry dispatches
// to the matching method.
class IFdHandler {
public:
	virtual ~IFdHandler() {}
	virtual void onPollIn()  = 0;   // POLLIN  (data ready)
	virtual void onPollOut() = 0;   // POLLOUT (send buffer has room)
	virtual void onPollErr() = 0;   // POLLERR / POLLHUP / POLLNVAL
};

class FdRegistry {
public:
	FdRegistry();
	~FdRegistry();

	// Register/unregister an fd.  `events` is a POLLIN/POLLOUT bitmask.
	// For a listening socket, use POLLIN.  For a writable-only CGI pipe stdin,
	// use POLLOUT.  Most client sockets start with POLLIN only and get
	// POLLOUT added via setWritable(fd, true) when there is data to send.
	void registerFd(int fd, short events, IFdHandler* handler);
	void unregisterFd(int fd);

	// Toggle POLLOUT on/off for an already-registered fd.
	void setWritable(int fd, bool on);

	// Main loop.  Runs until *keep_running becomes false.
	// `timeout_ms` is passed straight to poll().
	void run(int timeout_ms, bool* keep_running);

	// Visible so EventLoop can iterate for idle-timeout sweeps.
	std::size_t size() const { return _pollfds.size(); }

private:
	std::vector<struct pollfd>     _pollfds;
	std::map<int, IFdHandler*>     _handlers;

	int findIndex(int fd) const;

	FdRegistry(const FdRegistry&);
	FdRegistry& operator=(const FdRegistry&);
};

#endif // FD_REGISTRY_HPP
