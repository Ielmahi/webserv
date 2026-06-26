#include "Connection.hpp"
#include "RequestParser.hpp"
#include "CgiSession.hpp"
#include <unistd.h>

Connection::Connection()
    : fd(-1),
      client_addr(),
      state(CONN_READING_REQUEST),
      last_activity(0),
      server_cfg(0),
      recv_buf(),
      send_buf(),
      parser(0),
      current_request(),
      cgi_session(0),
      current_response()
{

}

Connection::~Connection()
{

    delete parser;
    parser = NULL;
    delete cgi_session;
    cgi_session = NULL;
    if (fd >= 0)
        close(fd);
    fd = -1;
}

bool Connection::isIdle(int timeout_seconds) const
{

    if(time(NULL) - last_activity > timeout_seconds)
        return (true);
    return false;
}
