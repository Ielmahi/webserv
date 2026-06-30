#ifndef CONNECTION_HPP
#define CONNECTION_HPP

#include "Common.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include <netinet/in.h>
#include <ctime>

struct Connection {
    int                  fd;
    sockaddr_in          client_addr;
    ConnState            state;
    std::time_t          last_activity;
    const ServerConfig*  server_cfg;

    std::vector<char>    recv_buf;
    std::vector<char>    send_buf;

    RequestParser*       parser;
    Request              current_request;
    CgiSession*          cgi_session;
    Response             current_response;

    Connection();
    ~Connection();

    bool isIdle(int timeout_seconds) const;

private:
    Connection(const Connection&);
    Connection& operator=(const Connection&);
};

#endif
