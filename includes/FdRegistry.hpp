#ifndef FD_REGISTRY_HPP
#define FD_REGISTRY_HPP

#include "Common.hpp"
#include <cerrno>
#include <poll.h>
#include <map>
#include <vector>

class EventLoop;

class IFdHandler {
public:
    virtual ~IFdHandler();

    virtual void onPollIn(int fd)  = 0;

    virtual void onPollOut(int fd) = 0;

    virtual void onPollErr(int fd) = 0;
};

class FdRegistry {
public:
    FdRegistry(EventLoop* loop);
    ~FdRegistry();

    void registerFd(int fd, short events, IFdHandler* h);

    void unregisterFd(int fd);

    void setWritable(int fd, bool yes);

    void run();

    void stop();

    const std::vector<struct pollfd>& pollFds() const;

private:
    std::vector<struct pollfd>     _pollfds;
    std::map<int, IFdHandler*>     _handlers;
    bool                           _running;
    EventLoop                       *_loop;

    FdRegistry(const FdRegistry&);
    FdRegistry& operator=(const FdRegistry&);
};

#endif
