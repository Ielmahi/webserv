// =============================================================================
//  includes/Request.hpp
//  OWNER: [ilelmahi]  -- the parsed HTTP request that flows to [oachbani]
//
//  Filled in by RequestParser. Read by Router and CgiSession.
//  Header keys are stored LOWERCASED so lookups are case-insensitive.
// =============================================================================

#ifndef REQUEST_HPP
#define REQUEST_HPP

#include "Common.hpp"

struct Request {
    std::string                          method_str;     // "GET"
    HttpMethod                           method;         // METHOD_GET
    std::string                          uri;            // "/a/b?x=1"
    std::string                          path;           // "/a/b"   (no query)
    std::string                          query;          // "x=1"
    std::string                          version;        // "HTTP/1.1"
    std::map<std::string, std::string>   headers;        // keys lowercased
    std::vector<char>                    body;

    Request();

    // [ilelmahi]: clear all fields, ready for next request on same conn
    void reset();

    // [ilelmahi]: case-insensitive lookup; "" if not present
    std::string getHeader(const std::string& name) const;

    // [ilelmahi]: true if Content-Length > 0 OR Transfer-Encoding: chunked
    bool hasBody() const;

    // [ilelmahi]: parse the "Cookie" header ("a=1; b=2") into a map.
    //             Empty map if the header is absent. Used by SessionStore.
    std::map<std::string, std::string> getCookies() const;
};

#endif // REQUEST_HPP
