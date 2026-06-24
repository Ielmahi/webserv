#ifndef EVENT_LOOP_HPP
#define EVENT_LOOP_HPP

#include "Common.hpp"
#include "Config.hpp"
#include "sys/socket.h"
#include <netinet/in.h>
#include "FdRegistry.hpp"
#include "stdexcept"
#include "fcntl.h"
#include <unistd.h>
#include <algorithm>
#include <iostream>

class ListenSocket;
class EventLoop;

class ClientHandler : public IFdHandler
{
    public:
    ClientHandler(EventLoop* loop);

    void    onPollIn(int fd);
    void    onPollOut(int fd);
    void    onPollErr(int fd);

    ~ClientHandler(){}

    private:
        EventLoop* _loop;
};

class EventLoop {
public:
    EventLoop(const Config& cfg);
    ~EventLoop();

    void setup();

    void run();

    void stop();

    void addConnection(Connection* c);

    void removeConnection(int fd);

    void completeCgi(Connection& connection);

    Connection* getConnection(int fd);

    void sweepTimeouts(void);

    FdRegistry&           registry();
    const Config&         config() const;

private:
    const Config&                       _config;
    FdRegistry                          _registry;
    std::vector<ListenSocket*>          _listeners;
    std::map<int, Connection*>          _connections;
    ClientHandler                      _ClientHandler;
    int                                 _client_timeout;   // seconds

    EventLoop(const EventLoop&);
    EventLoop& operator=(const EventLoop&);
};



#endif
