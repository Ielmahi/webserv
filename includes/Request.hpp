#ifndef REQUEST_HPP
#define REQUEST_HPP

#include "Common.hpp"

struct Request {
    std::string                          method_str;
    HttpMethod                           method;
    std::string                          uri;
    std::string                          path;
    std::string                          query;
    std::string                          version;
    std::map<std::string, std::string>   headers;
    std::vector<char>                    body;

    Request();

    void reset();

    std::string getHeader(const std::string& name) const;

    bool hasBody() const;

    std::map<std::string, std::string> getCookies() const;
};

#endif
