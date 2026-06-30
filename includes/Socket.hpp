#ifndef SOCKET_HPP
#define SOCKET_HPP

#include "Common.hpp"
#include "FdRegistry.hpp"

class EventLoop;

class ListenSocket : public IFdHandler {
public:
    ListenSocket(const std::string& host,
                 int port,
                 const ServerConfig* cfg,
                 EventLoop* loop);

    ~ListenSocket();

    int                  fd()  const;
    const ServerConfig*  cfg() const;

    virtual void onPollIn(int fd);
    virtual void onPollOut(int fd);
    virtual void onPollErr(int fd);

private:
    int                  _fd;
    const ServerConfig*  _cfg;
    EventLoop*           _loop;

    ListenSocket(const ListenSocket&);
    ListenSocket& operator=(const ListenSocket&);
};

#endif
