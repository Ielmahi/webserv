// =============================================================================
//  src/http/ResponseSerializer.cpp
//  OWNER: [ilelmahi]
//
//  Response struct  ->  raw HTTP/1.1 wire bytes.
// =============================================================================

#include "Response.hpp"
#include "ErrorPages.hpp"
#include "MimeTypes.hpp"
#include <sstream>
#include <fstream>
#include <iterator>

std::vector<char> ResponseSerializer::serialize(const Response& r)
{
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
    // [ilelmahi]: Set-Cookie lives outside the map because it may repeat.
    for (std::vector<std::string>::const_iterator it = r.set_cookies.begin();
         it != r.set_cookies.end(); ++it) {
        oss << "Set-Cookie: " << *it << "\r\n";
    }
    oss << "\r\n";
    std::string head = oss.str();
    std::vector<char> out(head.begin(), head.end());
    out.insert(out.end(), r.body.begin(), r.body.end());
    return out;
}

Response ResponseSerializer::buildErrorResponse(
        int code,
        const std::map<int, std::string>& error_pages)
        {
    Response r;
    r.setStatus(code);

    std::map<int, std::string>::const_iterator it = error_pages.find(code);
    if (it != error_pages.end())
    {
        std::ifstream f(it->second.c_str(), std::ios::binary);
        if (f.is_open())
        {
            std::istreambuf_iterator<char> begin(f), end;
            r.body.assign(begin, end);
            r.setHeader("Content-Type", MimeTypes::fromPath(it->second));
            return r;
        }
    }
    r.setBodyFromString(ErrorPages::defaultBody(code));
    r.setHeader("Content-Type", "text/html");
    return r;
}
