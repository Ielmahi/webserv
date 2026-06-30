#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "Common.hpp"

struct Response {
    int                                  status_code;
    std::string                          status_message;
    std::map<std::string, std::string>   headers;

    std::vector<std::string>             set_cookies;
    std::vector<char>                    body;

    Response();

    void reset();

    void setStatus(int code);

    void setHeader(const std::string& k, const std::string& v);

    void addSetCookie(const std::string& cookie);

    void setBodyFromString(const std::string& s);
};

class ResponseSerializer {
public:

    static std::vector<char> serialize(const Response& r);

    static Response buildErrorResponse(int code,
                                       const std::map<int, std::string>& error_pages);
};

#endif
