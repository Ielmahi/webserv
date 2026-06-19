// =============================================================================
//  includes/FdRegistry.hpp
//  OWNER: [ostouayr]  -- the ONE place that touches the poll() fd array
//
//  Contract: anyone who needs a fd watched (listening sockets, client
//  sockets, CGI pipes) calls registerFd(). Nobody else touches _pollfds.
//  This is enforced socially, not by the type system. Respect it.
// =============================================================================

#ifndef FD_REGISTRY_HPP
#define FD_REGISTRY_HPP

#include "Common.hpp"
#include <cerrno>
#include <poll.h>
#include <map>
#include <vector>

class EventLoop;

// -----------------------------------------------------------------------------
// IFdHandler  --  any object that wants poll callbacks implements this
// -----------------------------------------------------------------------------
class IFdHandler {
public:
    virtual ~IFdHandler();

    // [implementer-specific]: called when poll reports POLLIN
    virtual void onPollIn(int fd)  = 0;
    // [implementer-specific]: called when poll reports POLLOUT
    virtual void onPollOut(int fd) = 0;
    // [implementer-specific]: called on POLLERR / POLLHUP / POLLNVAL
    virtual void onPollErr(int fd) = 0;
};

// -----------------------------------------------------------------------------
// FdRegistry  --  the poll() loop driver
// -----------------------------------------------------------------------------
class FdRegistry {
public:
    FdRegistry(EventLoop* loop);
    ~FdRegistry();

    // [ostouayr]: add fd with the given event mask (POLLIN | POLLOUT | ...)
    void registerFd(int fd, short events, IFdHandler* h);

    // [ostouayr]: remove fd from the poll set; does NOT close the fd
    void unregisterFd(int fd);

    // [ostouayr]: toggle POLLOUT interest on a fd that is already registered
    void setWritable(int fd, bool yes);

    // [ostouayr]: blocks in poll() forever, dispatches to handlers
    void run();

    // [ostouayr]: makes run() return on next iteration (signal handler safe)
    void stop();


    // [ostouayr]: read-only view of pollfds (for diagnostics only)
    const std::vector<struct pollfd>& pollFds() const;

private:
    std::vector<struct pollfd>     _pollfds;
    std::map<int, IFdHandler*>     _handlers;
    bool                           _running;
    EventLoop                       *_loop;

    FdRegistry(const FdRegistry&);
    FdRegistry& operator=(const FdRegistry&);
};

#endif // FD_REGISTRY_HPP
