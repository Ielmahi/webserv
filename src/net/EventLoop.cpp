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
    : _config(cfg), _registry(this), _listeners(), _connections(),
      _ClientHandler(this), _client_timeout(60) {
    // TODO [ostouayr]: pick reasonable default timeout (60s is safe).
}

EventLoop::~EventLoop() {
    // TODO [ostouayr]:
    //   for (each Connection*) delete it; (its dtor closes fd, frees parser/cgi)
    //   for (each ListenSocket*) delete it;
    //   _registry destructor runs automatically.
    for (std::map<int, Connection*>::iterator it = _connections.begin();
         it != _connections.end();
         ++it)
    {
        delete it->second;
    }
    _connections.clear();

    for (size_t i = 0; i < _listeners.size(); ++i)
    {
        delete _listeners[i];
    }
    _listeners.clear();
}

void EventLoop::setup() {
    if (_config.servers.empty())
        throw std::runtime_error("EventLoop::setup: no servers configured");

    for (std::size_t i = 0; i < _config.servers.size(); ++i)
    {
        const ServerConfig& s = _config.servers[i];
        ListenSocket* ls = new ListenSocket(s.host, s.port, &s, this);
        _listeners.push_back(ls);
    }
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

void EventLoop::sweepTimeouts()
{
    time_t now = time(NULL);
    std::vector<int> toRemove;

    for (std::map<int, Connection*>::iterator it = _connections.begin();
         it != _connections.end();
         ++it)
    {
        Connection *conn = it->second;

        if (conn->state == CONN_WAITING_CGI)
        {
            if (conn->cgi_session && conn->cgi_session->isTimedOut())
            {
                 conn->cgi_session->kill();

                 Response res;
                res.status_code = 504;
                res.status_message = "Gateway Timeout";

                conn->send_buf = ResponseSerializer::serialize(res);
                conn->state = CONN_WRITING_RESPONSE;

                _registry.setWritable(conn->fd, true);
    }
        }
        if (now - conn->last_activity > _client_timeout)
            toRemove.push_back(it->first);
    }
    for (size_t i = 0; i < toRemove.size(); ++i)
        removeConnection(toRemove[i]);
}

// Extract a status code from a parser error reason like "400 Bad Request: ...".
static int statusFromReason(const std::string& reason)
{
    if (reason.size() < 3) return 400;
    int code = std::atoi(reason.c_str());
    if (code >= 400 && code < 600) return code;
    return 400;
}

void ClientHandler::onPollIn(int fd)
{
    Connection* connection = _loop->getConnection(fd);
    if (connection == NULL)
    {
        _loop->removeConnection(fd);
        return;
    }

    char buff[4096];
    ssize_t n = recv(fd, buff, sizeof(buff), 0);
    if (n <= 0)
    {
        _loop->removeConnection(fd);
        return;
    }
    connection->last_activity = time(NULL);

    ParseResult r = connection->parser->feedBytes(
        buff, static_cast<std::size_t>(n));

    if (r == PARSE_INCOMPLETE)
        return;

    Response resp;
    static const std::map<int, std::string> empty_pages;
    const std::map<int, std::string>& pages =
        connection->server_cfg ? connection->server_cfg->error_pages
                               : empty_pages;

    if (r == PARSE_ERROR)
    {
        int code = statusFromReason(connection->parser->errorReason());
        resp = ResponseSerializer::buildErrorResponse(code, pages);
    }
    else
    {
        connection->current_request = connection->parser->getRequest();

        if (connection->server_cfg == NULL)
        {
            resp = ResponseSerializer::buildErrorResponse(500, pages);
        }
        else
        {
            Router router(_loop->config(), *connection->server_cfg);
            CgiSession* out_cgi = NULL;
            resp = router.route(connection->current_request, *connection,
                                out_cgi, *_loop);
            if (out_cgi != NULL)
            {
                connection->cgi_session = out_cgi;
                connection->state       = CONN_WAITING_CGI;
                return;
            }
        }
    }

    connection->current_response = resp;
    std::vector<char> wire = ResponseSerializer::serialize(resp);
    connection->send_buf.insert(connection->send_buf.end(),
                                wire.begin(), wire.end());
    connection->state = CONN_WRITING_RESPONSE;
    _loop->registry().setWritable(fd, true);
}

void ClientHandler::onPollOut(int fd)
{
    Connection* connection = _loop->getConnection(fd);
    if (connection == NULL)
        return;
    if (connection->send_buf.empty())
    {
        _loop->registry().setWritable(fd, false);
        if (connection->state == CONN_WRITING_RESPONSE)
            _loop->removeConnection(fd);
        return;
    }
    ssize_t n = send(fd, &connection->send_buf[0], connection->send_buf.size(), 0);
    if (n <= 0)
    {
        _loop->removeConnection(fd);
        return;
    }
    connection->send_buf.erase(connection->send_buf.begin(),
                               connection->send_buf.begin() + n);
    if (connection->send_buf.empty())
    {
        _loop->registry().setWritable(fd, false);
        if (connection->state == CONN_WRITING_RESPONSE)
            _loop->removeConnection(fd);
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

void EventLoop::completeCgi(Connection& connection) {
    if (connection.cgi_session == NULL)
        return;
    if (!connection.cgi_session->finished())
        return;
    if (connection.state != CONN_WAITING_CGI)
        return;

    connection.current_response = connection.cgi_session->response();
    std::vector<char> wire = ResponseSerializer::serialize(connection.current_response);
    connection.send_buf.insert(connection.send_buf.end(),
                               wire.begin(), wire.end());
    connection.state = CONN_WRITING_RESPONSE;
    _registry.setWritable(connection.fd, true);
}

FdRegistry&    EventLoop::registry()        { return _registry; }
const Config&  EventLoop::config()   const  { return _config; }
