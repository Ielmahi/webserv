// =============================================================================
//  src/http/ResponseSerializer.cpp
//  OWNER: [ilelmahi]
//
//  Response struct  ->  raw HTTP/1.1 wire bytes.
// =============================================================================

#include "Response.hpp"
#include "ErrorPages.hpp"

std::vector<char> ResponseSerializer::serialize(const Response& r) {
    // TODO [ilelmahi]:
    //   1. Build status line: "HTTP/1.1 <code> <message>\r\n"
    //   2. Auto-add "Content-Length: <body.size()>" if not already in headers.
    //   3. Add "Connection: close" (or "keep-alive" if you implement it).
    //   4. For each header in r.headers: append "<key>: <value>\r\n"
    //   5. Append "\r\n" to terminate headers.
    //   6. Append r.body bytes.
    //   7. Return as vector<char>.
    (void)r;
    return std::vector<char>();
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
