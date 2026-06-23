// =============================================================================
//  src/http/MimeTypes.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "MimeTypes.hpp"
#include <cctype>

std::string MimeTypes::fromPath(const std::string& path)
{
    static const std::string DEFAULT_TYPE = "application/octet-stream";

    std::string::size_type dot = path.find_last_of('.');
    if (dot == std::string::npos || dot + 1 >= path.size())
        return DEFAULT_TYPE;
    std::string::size_type slash = path.find_last_of('/');
    if (slash != std::string::npos && dot < slash)
        return DEFAULT_TYPE;
    std::string ext = path.substr(dot + 1);
    for (std::string::size_type i = 0; i < ext.size(); ++i)
        ext[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(ext[i])));

    static std::map<std::string, std::string> table;
    if (table.empty())
    {
        table["html"] = "text/html";
        table["htm"]  = "text/html";
        table["css"]  = "text/css";
        table["js"]   = "application/javascript";
        table["json"] = "application/json";
        table["png"]  = "image/png";
        table["jpg"]  = "image/jpeg";
        table["jpeg"] = "image/jpeg";
        table["gif"]  = "image/gif";
        table["svg"]  = "image/svg+xml";
        table["ico"]  = "image/x-icon";
        table["txt"]  = "text/plain";
        table["pdf"]  = "application/pdf";
        table["mp4"]  = "video/mp4";
        table["webm"] = "video/webm";
        table["mov"]  = "video/quicktime";
        table["avi"]  = "video/x-msvideo";
        table["mp3"]  = "audio/mpeg";
        table["wav"]  = "audio/wav";
    }

    std::map<std::string, std::string>::const_iterator it = table.find(ext);
    if (it == table.end())
        return DEFAULT_TYPE;
    return it->second;
}
