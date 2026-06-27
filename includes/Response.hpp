// =============================================================================
//  includes/Response.hpp
//  OWNER: [ilelmahi]  -- response object built by [oachbani], serialized here
//
//  Flow: oachbani::Router::route() returns a Response.
//        ResponseSerializer::serialize() turns it into wire bytes.
//        ostouayr's send() loop ships those bytes.
// =============================================================================

#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "Common.hpp"

struct Response {
    int                                  status_code;     // 200, 404, ...
    std::string                          status_message;  // "OK", "Not Found"
    std::map<std::string, std::string>   headers;
    // [ilelmahi]: Set-Cookie must be allowed to appear MULTIPLE times, which a
    //             map<string,string> cannot represent. Stored separately so the
    //             serializer emits one "Set-Cookie:" line per entry.
    std::vector<std::string>             set_cookies;
    std::vector<char>                    body;

    Response();

    // [ilelmahi]: clear all fields
    void reset();

    // [ilelmahi]: sets code AND auto-fills status_message via ErrorPages
    void setStatus(int code);

    // [ilelmahi]: overwrites any existing header with same key
    void setHeader(const std::string& k, const std::string& v);

    // [ilelmahi]: queue one Set-Cookie header value, e.g.
    //             "session_id=abc; Path=/; HttpOnly". May be called repeatedly.
    void addSetCookie(const std::string& cookie);

    // [ilelmahi]: replace body contents from a string (typical for HTML)
    void setBodyFromString(const std::string& s);
};

// -----------------------------------------------------------------------------
// ResponseSerializer  --  Response  ->  raw HTTP/1.1 bytes
// -----------------------------------------------------------------------------
class ResponseSerializer {
public:
    // [ilelmahi]: builds "HTTP/1.1 <code> <msg>\r\n<headers>\r\n\r\n<body>"
    //             auto-adds Content-Length if missing
    static std::vector<char> serialize(const Response& r);

    // [ilelmahi]: builds an error response. If error_pages has a custom
    //             page for `code` AND it's readable, use it; otherwise
    //             fall back to ErrorPages::defaultBody().
    static Response buildErrorResponse(int code,
                                       const std::map<int, std::string>& error_pages);
};

#endif // RESPONSE_HPP
