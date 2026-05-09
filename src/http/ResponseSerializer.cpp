// =============================================================================
//  src/http/ResponseSerializer.cpp
//  OWNER: [ilelmahi]
//
//  Response struct  ->  raw HTTP/1.1 wire bytes.
// =============================================================================

#include "Response.hpp"
#include "ErrorPages.hpp"
#include <sstream>

std::vector<char> ResponseSerializer::serialize(const Response& r) {
    std::ostringstream oss;

    oss << "HTTP/1.1 " << r.status_code << " " << r.status_message << "\r\n";

    if (r.headers.find("Content-Length") == r.headers.end())
        oss << "Content-Length: " << r.body.size() << "\r\n";

    if (r.headers.find("Connection") == r.headers.end())
        oss << "Connection: close\r\n";

    for (std::map<std::string, std::string>::const_iterator it = r.headers.begin();
         it != r.headers.end(); ++it) {
        oss << it->first << ": " << it->second << "\r\n";
    }

    oss << "\r\n";

    std::string head = oss.str();
    std::vector<char> out(head.begin(), head.end());
    out.insert(out.end(), r.body.begin(), r.body.end());
    return out;
}

Response ResponseSerializer::buildErrorResponse(
        int code,
        const std::map<int, std::string>& error_pages) {
    // TODO [ilelmahi]:
    //   Response r;
    //   r.setStatus(code);
    //   if (error_pages.count(code) and file is readable) {
    //       open it, copy bytes into r.body, MIME from extension
    //   } else {
    //       r.setBodyFromString(ErrorPages::defaultBody(code));
    //       r.setHeader("Content-Type", "text/html");
    //   }
    //   return r;
    (void)code; (void)error_pages;
    return Response();
}
