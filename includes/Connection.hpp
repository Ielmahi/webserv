#ifndef CONNECTION_HPP
#define CONNECTION_HPP

#include "Common.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include <netinet/in.h>
#include <ctime>

struct Connection {
    int                  fd;                     // client socket
    sockaddr_in          client_addr;            // peer address
    ConnState            state;                  // see Common.hpp
    std::time_t          last_activity;          // for idle timeout
    const ServerConfig*  server_cfg;             // which server this client hit

    std::vector<char>    recv_buf;               // bytes read, not yet parsed
    std::vector<char>    send_buf;               // bytes to send, not yet sent

    RequestParser*       parser;                 // [ilelmahi] owns the type
    Request              current_request;
    CgiSession*          cgi_session;            // [oachbani] owns the type
    Response             current_response;

    Connection();
    ~Connection();

    bool isIdle(int timeout_seconds) const;

private:
    Connection(const Connection&);
    Connection& operator=(const Connection&);
};

#endif
