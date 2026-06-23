// =============================================================================
//  src/net/Socket.cpp
//  OWNER: [ostouayr]
//
//  Listening socket. Implements IFdHandler so accept() runs from poll loop.
// =============================================================================

#include "Socket.hpp"
#include "EventLoop.hpp"
#include "Connection.hpp"
#include "RequestParser.hpp"

ListenSocket::ListenSocket(const std::string& host, int port,
                           const ServerConfig* cfg, EventLoop* loop)
    : _fd(-1), _cfg(cfg), _loop(loop) {
    // TODO [ostouayr]:
    //   1. _fd = socket(AF_INET, SOCK_STREAM, 0);   throw on -1
    //   2. int yes = 1;
    //      setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    //   3. fcntl(_fd, F_SETFL, O_NONBLOCK);
    //   4. fill sockaddr_in with host/port (use getaddrinfo or inet_pton);
    //   5. bind(_fd, ...);   throw on failure
    //   6. listen(_fd, SOMAXCONN);
    //   7. register self with the loop's FdRegistry: registerFd(_fd, POLLIN, this).
    _fd = socket(AF_INET, SOCK_STREAM, 0);
    if (_fd == -1)
        throw std::runtime_error("Socket Failed");
    int yes = 1;
    setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
    fcntl(_fd, F_SETFL, O_NONBLOCK);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(_fd, (struct sockaddr *)&addr, sizeof (addr)) == -1)
        throw std::runtime_error("bind filed");
    listen(_fd, 10);
    _loop->registry().registerFd(_fd, POLLIN, this);
    (void) host;
}

ListenSocket::~ListenSocket() {
    // TODO [ostouayr]: if (_fd >= 0) close(_fd);
    if (_fd >= 0)
        close(_fd);
}

int ListenSocket::fd() const { return _fd; }

const ServerConfig* ListenSocket::cfg() const { return _cfg; }

void ListenSocket::onPollIn(int fd) {
    // TODO [ostouayr]:
    //   loop:
    //     int cfd = accept(_fd, (sockaddr*)&addr, &len);
    //     if (cfd < 0) break;   // remember: NO errno checking after read/write,
    //                           // but accept counts as a separate syscall and
    //                           // returning -1 is enough signal here.
    //     fcntl(cfd, F_SETFL, O_NONBLOCK);
    //     Connection* c = new Connection;
    //     c->fd = cfd; c->client_addr = addr; c->server_cfg = _cfg;
    //     c->parser = new RequestParser;
    //     c->state  = CONN_READING_REQUEST;
    //     c->last_activity = time(NULL);
    //     _loop->addConnection(c);
    struct sockaddr_in addr;
    while (true)
    {
        socklen_t len = sizeof(addr);
        int newFd = accept(_fd, (sockaddr*)&addr, &len);
        if (newFd < 0)
            break;
        fcntl(newFd, F_SETFL, O_NONBLOCK);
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

void ListenSocket::onPollOut(int /*fd*/) {
    // listen sockets never write
}

void ListenSocket::onPollErr(int /*fd*/) {
    // TODO [ostouayr]: log + best-effort recover (rare on a listen socket).
}
