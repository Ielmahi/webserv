// =============================================================================
//  src/http/Request.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "Request.hpp"
#include <cctype>
#include <cstdlib>

static std::string toLower(const std::string& s)
{
    std::string out = s;
    for (std::string::size_type i = 0; i < out.size(); ++i)
        out[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(out[i])));
    return out;
}

Request::Request()
    : method_str(), method(METHOD_UNKNOWN), uri(), path(), query(),
      version(), headers(), body() {}

void Request::reset()
{
    method_str.clear();
    method = METHOD_UNKNOWN;
    uri.clear();
    path.clear();
    query.clear();
    version.clear();
    headers.clear();
    body.clear();
}

std::string Request::getHeader(const std::string& name) const
{
    std::string key = toLower(name);
    std::map<std::string, std::string>::const_iterator it = headers.find(key);
    if (it == headers.end())
        return "";
    return it->second;
}

bool Request::hasBody() const
{
    std::string te = getHeader("Transfer-Encoding");
    if (!te.empty() && toLower(te) == "chunked")
        return true;

    std::string cl = getHeader("Content-Length");
    if (cl.empty())
        return false;
    return std::atoi(cl.c_str()) > 0;
}
