// =============================================================================
//  includes/EventLoop.hpp
//  OWNER: [ostouayr]
//  PURPOSE: top-level orchestrator.  Owns the FdRegistry, the listening
//           sockets, and the map of live Connections.  main() creates one
//           EventLoop, calls run(), blocks until a signal flips the flag.
// =============================================================================

#ifndef EVENT_LOOP_HPP
#define EVENT_LOOP_HPP

#include "Common.hpp"
#include "FdRegistry.hpp"

class ListenSocket;

class EventLoop {
public:
	explicit EventLoop(const Config& cfg);
	~EventLoop();

	// Main entry.  Blocks until *keep_running becomes false.
	void run(bool* keep_running);

	// ---- exposed for Connection / ListenSocket / CgiSession ----
	FdRegistry& registry() { return _registry; }
	const Config& config() const { return _cfg; }

	// ListenSocket::onPollIn calls this with the fresh client fd + addr.
	void acceptConnection(int client_fd,
	                      const struct sockaddr_in& addr,
	                      const ServerConfig* srv);

	// Called by Connection when it wants to be removed (disconnect, error,
	// response fully drained).  EventLoop unregisters from poll and deletes
	// the Connection.
	void closeConnection(int client_fd);

	// How long a client may be idle before we drop it.  Checked once per loop
	// iteration by sweepIdleConnections().
	static const int CLIENT_TIMEOUT_SECONDS = 60;

private:
	const Config&                  _cfg;
	FdRegistry                     _registry;
	std::vector<ListenSocket*>     _listeners;
	std::map<int, Connection*>     _connections;

	void buildListeners();
	void sweepIdleConnections();

	EventLoop(const EventLoop&);
	EventLoop& operator=(const EventLoop&);
};

#endif // EVENT_LOOP_HPP
