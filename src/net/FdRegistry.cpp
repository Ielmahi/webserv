// =============================================================================
//  src/net/FdRegistry.cpp
//  OWNER: [ostouayr]
//
//  The poll() driver. THE only place poll() is called.
// =============================================================================

#include "FdRegistry.hpp"
#include "EventLoop.hpp"

// -----------------------------------------------------------------------------
// IFdHandler
// -----------------------------------------------------------------------------
IFdHandler::~IFdHandler() {}

// -----------------------------------------------------------------------------
// FdRegistry
// -----------------------------------------------------------------------------
FdRegistry::FdRegistry(EventLoop* loop)
    : _pollfds(), _handlers(), _running(false), _loop(loop) {}

FdRegistry::~FdRegistry() {
    // TODO [ostouayr]: do NOT close fds here -- their owners (ListenSocket,
    //                  Connection, CgiSession) close them in their dtors.
    //                  Just clear the containers.
}

void FdRegistry::registerFd(int fd, short events, IFdHandler* h) {
    // TODO [ostouayr]:
    //   - guard: if fd already in _handlers, replace events + handler
    //   - else: push struct pollfd{fd, events, 0} to _pollfds
    //           and _handlers[fd] = h
    struct pollfd fds;
    std::map<int, IFdHandler*>::iterator it = _handlers.find(fd);
    if (it == _handlers.end())
    {
        fds.fd = fd;
        fds.events = events;
        fds.revents = 0;
        _pollfds.push_back(fds);
        _handlers[fd] = h;
    }
    else
    {
        fds.fd = fd;
        fds.revents = 0;
        for(size_t i = 0; i < _pollfds.size(); i++)
        {
            if (_pollfds[i].fd == fd)
            {
                fds.events = events;
                _pollfds[i] = fds;
            }
        }
        _handlers[fd] = h;
    }
}

void FdRegistry::unregisterFd(int fd) {
    // TODO [ostouayr]:
    //   - erase fd from _handlers
    //   - find and erase the matching entry in _pollfds (linear scan ok)
    _handlers.erase(fd);
    for (size_t i = 0; i < _pollfds.size(); i++)
    {
        if (_pollfds[i].fd == fd)
        {
            _pollfds.erase(_pollfds.begin() + i);
            return ;
        }
    }
}

void FdRegistry::setWritable(int fd, bool yes) {
    // TODO [ostouayr]:
    //   - find pollfd entry for `fd`
    //   - if yes: set POLLOUT bit in events; else clear it
    //   - leave POLLIN bit untouched
    for (size_t i = 0; i < _pollfds.size(); i++)
    {
        if (_pollfds[i].fd == fd)
        {
            if (yes == true)
            {
                _pollfds[i].events |= POLLOUT;
            }
            else
                _pollfds[i].events &= ~POLLOUT;
            return ;
        }
    }
}

void FdRegistry::run() {
    // TODO [ostouayr]:
    //   _running = true;
    //   while (_running) {
    //     int n = poll(&_pollfds[0], _pollfds.size(), 1000);  // 1s tick
    //     if (n < 0) { if (errno == EINTR) continue; throw or break; }
    //     SNAPSHOT _pollfds before iterating -- handlers may unregister fds.
    //     for each entry with revents:
    //        if POLLIN  -> handler->onPollIn(fd)
    //        if POLLOUT -> handler->onPollOut(fd)
    //        if POLLERR|POLLHUP|POLLNVAL -> handler->onPollErr(fd)
    //     (also: timeout sweep -- ask EventLoop, or expose a tick callback)
    //   }
    _running = true;
    while (_running)
    {
        int n = poll(&_pollfds[0], _pollfds.size(), 1000);
        if (n < 0)
        {
            if (errno == EINTR)
                continue;
            else
                break;
        }
        if (n == 0)
        {
            this->_loop->sweepTimeouts();
            continue;
        }
        std::vector<struct pollfd> snapshot = _pollfds;
        for (size_t i = 0; i < snapshot.size(); i++)
        {
             if (snapshot[i].revents == 0)
                continue;
             if (snapshot[i].revents & (POLLERR | POLLHUP | POLLNVAL))
            {
                int fd = snapshot[i].fd;
                std::map<int, IFdHandler*>::iterator it = _handlers.find(fd);
                if (it == _handlers.end())
                continue;
                IFdHandler *handler = it->second;
                handler->onPollErr(fd);
                continue;
            }

            else if (snapshot[i].revents & POLLIN)
            {
                int fd = snapshot[i].fd;
               std::map<int, IFdHandler*>::iterator it = _handlers.find(fd);
               if (it  ==  _handlers.end())
                    continue;
               IFdHandler *handler = it->second;
               handler->onPollIn(fd);
            }
            if (snapshot[i].revents & POLLOUT)
            {
                int fd = snapshot[i].fd;
                std::map<int, IFdHandler*>::iterator it = _handlers.find(fd);
                if (it == _handlers.end())
                    continue;
                IFdHandler *handler = it->second;
                handler->onPollOut(fd);
            }
        }
        this->_loop->sweepTimeouts();
    }
    //
    //   IMPORTANT: subject says "Checking the value of errno to adjust the
    //              server behaviour is strictly forbidden after performing
    //              a read or write operation." -- the EINTR check above is
    //              on poll(), not on read/write, so it's fine.
}


void FdRegistry::stop() {
    _running = false;
}

const std::vector<struct pollfd>& FdRegistry::pollFds() const {
    return _pollfds;
}
