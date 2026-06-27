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

// "Cookie: name=val; other=val2"  ->  { name: val, other: val2 }
std::map<std::string, std::string> Request::getCookies() const
{
    std::map<std::string, std::string> out;
    std::string h = getHeader("Cookie");
    if (h.empty())
        return out;

    std::string::size_type pos = 0;
    while (pos < h.size())
    {
        std::string::size_type semi = h.find(';', pos);
        std::string pair = (semi == std::string::npos)
                         ? h.substr(pos)
                         : h.substr(pos, semi - pos);

        // trim surrounding spaces/tabs
        std::string::size_type a = pair.find_first_not_of(" \t");
        std::string::size_type b = pair.find_last_not_of(" \t");
        if (a != std::string::npos)
        {
            pair = pair.substr(a, b - a + 1);
            std::string::size_type eq = pair.find('=');
            if (eq != std::string::npos && eq > 0)
            {
                std::string key = pair.substr(0, eq);
                std::string val = pair.substr(eq + 1);
                out[key] = val;
            }
        }

        if (semi == std::string::npos)
            break;
        pos = semi + 1;
    }
    return out;
}
