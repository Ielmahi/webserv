// =============================================================================
//  src/net/Connection.cpp
//  OWNER: [ostouayr]
//
//  Per-client connection bookkeeping.
// =============================================================================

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
      current_response() {
    // TODO [ostouayr]: parser is allocated by ListenSocket::onPollIn after
    //                  accept(), not here, so we don't depend on RequestParser's
    //                  full definition in the header.
}

Connection::~Connection() {
    // TODO [ostouayr]:
    //   delete parser;          // safe on null
    //   delete cgi_session;     // safe on null; its dtor closes pipes + reaps
    //   if (fd >= 0) close(fd);
    delete parser;
    parser = NULL;
    delete cgi_session;
    cgi_session = NULL;
    if (fd >= 0)
        close(fd);
    fd = -1;
}

bool Connection::isIdle(int timeout_seconds) const {
    // TODO [ostouayr]: return (time(NULL) - last_activity) > timeout_seconds.
    if(time(NULL) - last_activity > timeout_seconds)
        return (true);
    return false;
}
