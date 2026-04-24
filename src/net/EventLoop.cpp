// =============================================================================
//  src/net/EventLoop.cpp
//  OWNER: [ostouayr]
//  PURPOSE: top-level glue.  Builds listening sockets, drives the poll loop,
//           sweeps idle connections once per second.  Fully working for M1.
// =============================================================================

#include "EventLoop.hpp"
#include "Socket.hpp"
#include "Connection.hpp"
#include "Config.hpp"

#include <iostream>
#include <ctime>

EventLoop::EventLoop(const Config& cfg)
	: _cfg(cfg), _registry(), _listeners(), _connections()
{
	buildListeners();
}

EventLoop::~EventLoop() {
	// Tear down every live client first so their destructors can unregister.
	for (std::map<int, Connection*>::iterator it = _connections.begin();
	     it != _connections.end(); ++it) {
		_registry.unregisterFd(it->first);
		delete it->second;
	}
	_connections.clear();

	for (std::size_t i = 0; i < _listeners.size(); ++i) {
		_registry.unregisterFd(_listeners[i]->fd());
		delete _listeners[i];
	}
	_listeners.clear();
}

// Build one ListenSocket per server block and register it for POLLIN.
void EventLoop::buildListeners() {
	for (std::size_t i = 0; i < _cfg.servers.size(); ++i) {
		const ServerConfig& srv = _cfg.servers[i];
		ListenSocket* ls = new ListenSocket(srv.host, srv.port, &srv, this);
		_listeners.push_back(ls);
		_registry.registerFd(ls->fd(), POLLIN, ls);
	}
}

// ---- called from ListenSocket::onPollIn ------------------------------------
void EventLoop::acceptConnection(int client_fd,
                                 const struct sockaddr_in& addr,
                                 const ServerConfig* srv) {
	Connection* c = new Connection(client_fd, addr, srv, this);
	_connections[client_fd] = c;
	_registry.registerFd(client_fd, POLLIN, c);
}

// ---- called from Connection / CgiSession ----------------------------------
void EventLoop::closeConnection(int client_fd) {
	std::map<int, Connection*>::iterator it = _connections.find(client_fd);
	if (it == _connections.end()) return;
	_registry.unregisterFd(client_fd);
	delete it->second;  // destructor close()s the fd
	_connections.erase(it);
}

// Once per run-iteration: drop anyone idle for too long.
void EventLoop::sweepIdleConnections() {
	const std::time_t now = std::time(0);
	std::vector<int> victims;
	for (std::map<int, Connection*>::iterator it = _connections.begin();
	     it != _connections.end(); ++it) {
		if (it->second->isIdle(now, CLIENT_TIMEOUT_SECONDS)) {
			victims.push_back(it->first);
		}
	}
	for (std::size_t i = 0; i < victims.size(); ++i) {
		closeConnection(victims[i]);
	}
}

// ---- main loop -------------------------------------------------------------
void EventLoop::run(bool* keep_running) {
	// 1 second timeout so we come back regularly for idle sweeps even if
	// nothing happens on the sockets.
	while (*keep_running) {
		_registry.run(1000, keep_running);
		sweepIdleConnections();
	}
}
