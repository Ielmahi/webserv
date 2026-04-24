// =============================================================================
//  src/net/FdRegistry.cpp
//  OWNER: [ostouayr]
//  PURPOSE: poll()-backed fd registry.  Fully working.  Nobody else writes to
//           _pollfds or _handlers; all modifications go through the public
//           API.
// =============================================================================

#include "FdRegistry.hpp"

#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <stdexcept>

FdRegistry::FdRegistry()
	: _pollfds(), _handlers() {}

FdRegistry::~FdRegistry() {
	// We don't close the fds here — ownership of each fd lives with the
	// IFdHandler (ListenSocket, Connection, CgiSession).  Those destructors
	// close().  FdRegistry just forgets about them.
}

int FdRegistry::findIndex(int fd) const {
	for (std::size_t i = 0; i < _pollfds.size(); ++i) {
		if (_pollfds[i].fd == fd) return static_cast<int>(i);
	}
	return -1;
}

void FdRegistry::registerFd(int fd, short events, IFdHandler* handler) {
	if (fd < 0 || handler == 0) {
		throw std::runtime_error("FdRegistry::registerFd: bad fd/handler");
	}
	if (findIndex(fd) != -1) {
		throw std::runtime_error("FdRegistry::registerFd: fd already registered");
	}
	struct pollfd pfd;
	pfd.fd      = fd;
	pfd.events  = events;
	pfd.revents = 0;
	_pollfds.push_back(pfd);
	_handlers[fd] = handler;
}

void FdRegistry::unregisterFd(int fd) {
	const int idx = findIndex(fd);
	if (idx == -1) return;
	_pollfds.erase(_pollfds.begin() + idx);
	_handlers.erase(fd);
}

void FdRegistry::setWritable(int fd, bool on) {
	const int idx = findIndex(fd);
	if (idx == -1) return;
	if (on) _pollfds[idx].events |=  POLLOUT;
	else    _pollfds[idx].events &= ~POLLOUT;
}

void FdRegistry::run(int timeout_ms, bool* keep_running) {
	while (keep_running == 0 || *keep_running) {
		// poll() may fail with EINTR when we receive SIGINT.  That's how we
		// unblock cleanly — we check *keep_running at the top of the loop.
		const int n = ::poll(_pollfds.empty() ? 0 : &_pollfds[0],
		                     _pollfds.size(), timeout_ms);
		if (n < 0) {
			if (errno == EINTR) continue;
			std::cerr << "poll(): " << std::strerror(errno) << std::endl;
			return;
		}
		if (n == 0) {
			// Timeout — caller (EventLoop) wants a chance to sweep idle conns.
			return;
		}

		// Snapshot the current set: a handler may call registerFd /
		// unregisterFd / setWritable and mutate _pollfds while we dispatch.
		// Iterating a live vector would be undefined.
		std::vector<struct pollfd> snapshot = _pollfds;
		for (std::size_t i = 0; i < snapshot.size(); ++i) {
			const short ev = snapshot[i].revents;
			if (ev == 0) continue;

			// The fd may have been unregistered by a previous handler in this
			// same batch (e.g. a listen socket accept causing us to close the
			// client immediately).  Look it up fresh.
			std::map<int, IFdHandler*>::iterator it = _handlers.find(snapshot[i].fd);
			if (it == _handlers.end()) continue;
			IFdHandler* h = it->second;

			if (ev & (POLLERR | POLLHUP | POLLNVAL)) { h->onPollErr(); continue; }
			if (ev & POLLIN)  h->onPollIn();
			// Re-check: onPollIn may have closed the connection.
			if (_handlers.find(snapshot[i].fd) == _handlers.end()) continue;
			if (ev & POLLOUT) h->onPollOut();
		}
		// Drop out to let EventLoop run its idle sweep between poll calls.
		return;
	}
}
