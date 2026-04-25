// =============================================================================
//  includes/Socket.hpp
//  OWNER: [ostouayr]  -- the listening socket, one per host:port pair
//
//  Implements IFdHandler: when poll() says POLLIN on the listen fd,
//  onPollIn() runs accept() and produces a new Connection.
// =============================================================================

#ifndef SOCKET_HPP
#define SOCKET_HPP

#include "Common.hpp"
#include "FdRegistry.hpp"

class EventLoop;  // forward decl, defined in EventLoop.hpp

class ListenSocket : public IFdHandler {
public:
    // [ostouayr]: socket(), setsockopt(SO_REUSEADDR), fcntl(O_NONBLOCK),
    //             bind(), listen(). Throws std::runtime_error on failure.
    ListenSocket(const std::string& host,
                 int port,
                 const ServerConfig* cfg,
                 EventLoop* loop);

    ~ListenSocket();

    int                  fd()  const;
    const ServerConfig*  cfg() const;

    // [ostouayr]: accept() loop; for each new client, build a Connection
    //             and hand it off to EventLoop::addConnection().
    virtual void onPollIn(int fd);
    virtual void onPollOut(int fd);   // no-op: listen sockets never write
    virtual void onPollErr(int fd);

private:
    int                  _fd;
    const ServerConfig*  _cfg;
    EventLoop*           _loop;

    ListenSocket(const ListenSocket&);
    ListenSocket& operator=(const ListenSocket&);
};

#endif // SOCKET_HPP
