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
      _ClientHandler(this), _client_timeout(60) {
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
    _listeners.push_back(ls);
}

void EventLoop::run() {
    // TODO [ostouayr]:
    //   _registry.run();
    //   (timeout sweep can live in _registry's loop, or be polled here via
    //    a side channel -- either is fine. Keep it simple.)
    _registry.run();
}

void EventLoop::stop() {
    _registry.stop();
}

ClientHandler::ClientHandler(EventLoop* loop) : _loop(loop)
{
}

void EventLoop::addConnection(Connection* c) {
    _connections[c->fd] = c;
    _registry.registerFd(c->fd, POLLIN, &_ClientHandler);
}

void ClientHandler::onPollErr(int fd)
{
    _loop->removeConnection(fd);
}

void ClientHandler::onPollIn(int fd)
{
    char buff[4096];
    int n = 0;
    n = recv(fd, buff, sizeof(buff), 0);
    if (n <= 0)
    {
        _loop->removeConnection(fd);
        return ;
    }
    Connection* connection = _loop->getConnection(fd);
    connection->recv_buf.insert(connection->recv_buf.end(), buff, buff + n);
    connection->last_activity = time(NULL);
    std::string response =
    "HTTP/1.1 200 OK\r\n"
    "Content-Length: 5\r\n"
    "Content-Type: text/plain\r\n"
    "\r\n"
    "Hello";

    connection->send_buf.insert(connection->send_buf.end(),
                            response.begin(), response.end());

    // char end[] = "\r\n\r\n";
    // std::vector<char>::iterator it = std::search(
    //     connection->recv_buf.begin(),
    //      connection->recv_buf.end(),
    //       end, end + 4);
    // if (it == connection->recv_buf.end())
    //     return ;
    _loop->registry().setWritable(fd, true);
}

void ClientHandler::onPollOut(int fd)
{
    Connection* connection = _loop->getConnection(fd);
    if (connection == NULL)
        return ;
    if (connection->send_buf.empty())
    {
      _loop->registry().setWritable(fd, false);
        return ;
    }
    ssize_t n = send(fd, &connection->send_buf[0], connection->send_buf.size(), 0);
    if (n <= 0)
    {
        _loop->removeConnection(fd);
        return;
    }
    connection->send_buf.erase(connection->send_buf.begin(), connection->send_buf.begin() + n);
    if (connection->send_buf.empty())
    {
        _loop->registry().setWritable(fd, false);
        return ;
    }
}

Connection* EventLoop::getConnection(int fd)
{
    std::map<int, Connection*>::iterator it = _connections.find(fd);
    if (it != _connections.end())
        return (it->second);
    return (NULL);
}

void EventLoop::removeConnection(int fd) {
    std::map<int, Connection*>::iterator it = _connections.find(fd);
    if (it == _connections.end())
        return ;
    _registry.unregisterFd(fd);
    delete it->second;
    _connections.erase(it);
}

FdRegistry&    EventLoop::registry()        { return _registry; }
const Config&  EventLoop::config()   const  { return _config; }
