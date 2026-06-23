// =============================================================================
//  includes/EventLoop.hpp
//  OWNER: [ostouayr]  -- top-level orchestrator, glues everything together
//
//  Owns: the FdRegistry, all ListenSockets, all live Connections.
//  Drives: the parse -> route -> serialize -> send pipeline (callbacks
//  implemented inside this class as IFdHandler implementations).
// =============================================================================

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

    // [ostouayr]: build ListenSockets for every server { } block,
    //             register them with the FdRegistry. Throws on error.
    void setup();

    // [ostouayr]: enter the FdRegistry::run() loop; never returns
    //             unless stop() is called.
    void run();

    // [ostouayr]: signal-safe stop request
    void stop();

    // [ostouayr]: takes ownership; called by ListenSocket::onPollIn after accept()
    void addConnection(Connection* c);

    // [ostouayr]: called when a client disconnects or errors out
    //             unregisters fd, closes it, deletes the Connection
    void removeConnection(int fd);

    // [ostouayr]: called by CgiSession when its response is ready to send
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



#endif // EVENT_LOOP_HPP
