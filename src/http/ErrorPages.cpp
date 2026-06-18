// =============================================================================
//  src/http/ErrorPages.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "ErrorPages.hpp"
#include <sstream>

std::string ErrorPages::messageFor(int code)
{
    switch (code)
    {
        case 200: return "OK";
        case 201: return "Created";
        case 204: return "No Content";
        case 301: return "Moved Permanently";
        case 302: return "Found";
        case 400: return "Bad Request";
        case 403: return "Forbidden";
        case 404: return "Not Found";
        case 405: return "Method Not Allowed";
        case 408: return "Request Timeout";
        case 413: return "Payload Too Large";
        case 500: return "Internal Server Error";
        case 501: return "Not Implemented";
        case 502: return "Bad Gateway";
        case 504: return "Gateway Timeout";
        case 505: return "HTTP Version Not Supported";
        default:  return "Unknown";
    }
}

std::string ErrorPages::defaultBody(int code)
{
    std::ostringstream oss;
    oss << "<html><body><h1>"
        << code << " " << messageFor(code)
        << "</h1></body></html>";
    return oss.str();
}
