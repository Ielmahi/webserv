#include "Socket.hpp"
#include "EventLoop.hpp"
#include "Connection.hpp"
#include "RequestParser.hpp"

ListenSocket::ListenSocket(const std::string& host, int port,
                           const ServerConfig* cfg, EventLoop* loop)
    : _fd(-1), _cfg(cfg), _loop(loop) {

    _fd = socket(AF_INET, SOCK_STREAM, 0);
    if (_fd == -1)
        throw std::runtime_error("Socket Failed");
    int yes = 1;
    if (setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) == -1)
        throw std::runtime_error("Setsockopt Failed");
    if (fcntl(_fd, F_SETFL, O_NONBLOCK) == -1)
        throw std::runtime_error("Fcntl Failed");
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(_fd, (struct sockaddr *)&addr, sizeof (addr)) == -1)
        throw std::runtime_error("Bind Failed");
    if (listen(_fd, 10) == -1)
        throw std::runtime_error("Listen Failed");
    _loop->registry().registerFd(_fd, POLLIN, this);
    (void) host;
}

ListenSocket::~ListenSocket()
{
    if (_fd >= 0)
        close(_fd);
}

int ListenSocket::fd() const
{
    return _fd;
}

const ServerConfig* ListenSocket::cfg() const { return _cfg; }

void ListenSocket::onPollIn(int fd) {

    struct sockaddr_in addr;
    while (true)
    {
        socklen_t len = sizeof(addr);
        int newFd = accept(_fd, (sockaddr*)&addr, &len);
        if (newFd < 0)
            throw std::runtime_error("accept failed");
        if (fcntl(newFd, F_SETFL, O_NONBLOCK) == -1)
            throw std::runtime_error("fcntl failed");
        Connection* c = new Connection;
        c->fd = newFd;
        c->client_addr = addr;
        c->server_cfg = _cfg;
        c->parser = new RequestParser;
        c->state = CONN_READING_REQUEST;
        c->last_activity = time(NULL);
        _loop->addConnection(c);
    }
    (void)fd;
}

void ListenSocket::onPollOut(int /*fd*/)
{

}

void ListenSocket::onPollErr(int /*fd*/)
{

}
