// =============================================================================
//  src/http/ErrorPages.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "ErrorPages.hpp"

std::string ErrorPages::messageFor(int code) {
    // TODO [ilelmahi]: switch on common codes
    //   200 OK
    //   201 Created
    //   204 No Content
    //   301 Moved Permanently
    //   302 Found
    //   400 Bad Request
    //   403 Forbidden
    //   404 Not Found
    //   405 Method Not Allowed
    //   408 Request Timeout
    //   413 Payload Too Large
    //   500 Internal Server Error
    //   501 Not Implemented
    //   505 HTTP Version Not Supported
    //   default -> "Unknown"
    (void)code;
    return "Unknown";
}

std::string ErrorPages::defaultBody(int code) {
    // TODO [ilelmahi]: return a tiny HTML page like
    //   "<html><body><h1>404 Not Found</h1></body></html>"
    //   uses messageFor(code) for the title.
    (void)code;
    return "";
}
