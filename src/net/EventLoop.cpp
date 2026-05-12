// =============================================================================
//  src/net/EventLoop.cpp
//  OWNER: [ostouayr]
//
//  Top-level orchestrator. This file is the SPINE of the server.
//  It also defines the IFdHandler that drives the parse->route->serialize
//  pipeline on each Connection (typically as an inner/anon class).
// =============================================================================

#include "EventLoop.hpp"
#include "Socket.hpp"
#include "Connection.hpp"
#include "RequestParser.hpp"
#include "Router.hpp"
#include "CgiSession.hpp"
#include "Response.hpp"

EventLoop::EventLoop(const Config& cfg)
    : _config(cfg), _registry(), _listeners(), _connections(),
      _client_timeout(60), _ClientHandler(this) {
    // TODO [ostouayr]: pick reasonable default timeout (60s is safe).
}

EventLoop::~EventLoop() {
    // TODO [ostouayr]:
    //   for (each Connection*) delete it; (its dtor closes fd, frees parser/cgi)
    //   for (each ListenSocket*) delete it;
    //   _registry destructor runs automatically.
}

void EventLoop::setup() {

    // TODO [ostouayr]:
    //   for (size_t i = 0; i < _config.servers.size(); ++i) {
    //     const ServerConfig& s = _config.servers[i];
    //     ListenSocket* ls = new ListenSocket(s.host, s.port, &s, this);
    //     _listeners.push_back(ls);
    //     // ListenSocket ctor already registered itself with _registry.
    //   }
    ListenSocket *ls = new ListenSocket("0.0.0.0", 8080, NULL, this);
}

void EventLoop::run() {
    // TODO [ostouayr]:
    //   _registry.run();
    //   (timeout sweep can live in _registry's loop, or be polled here via
    //    a side channel -- either is fine. Keep it simple.)
}

void EventLoop::stop() {
    _registry.stop();
}

ClientHandler::ClientHandler(EventLoop* loop) : _loop(loop)
{

}

void EventLoop::addConnection(Connection* c) {
    // TODO [ostouayr]:
    //   _connections[c->fd] = c;
    //   _registry.registerFd(c->fd, POLLIN, /* the ClientHandler for this conn */);
    //
    //   The ClientHandler is the object that implements onPollIn/onPollOut for
    //   client sockets. Two common designs:
    //     A. Make Connection itself implement IFdHandler.
    //     B. Have a single ClientPipeline IFdHandler keyed by fd that looks up
    //        the Connection from _connections.
    //   Either works; pick one and stick to it. If A: rename header to make
    //   Connection inherit from IFdHandler.
    _connections[c->fd] = c;
    _registry.registerFd(c->fd, POLLIN, &_ClientHandler);
}

void EventLoop::removeConnection(int fd) {
    // TODO [ostouayr]:
    //   std::map<int,Connection*>::iterator it = _connections.find(fd);
    //   if (it == _connections.end()) return;
    //   _registry.unregisterFd(fd);
    //   delete it->second;
    //   _connections.erase(it);
    (void)fd;
}

FdRegistry&    EventLoop::registry()        { return _registry; }
const Config&  EventLoop::config()   const  { return _config; }
