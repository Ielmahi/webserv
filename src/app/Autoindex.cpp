// =============================================================================
//  src/app/Autoindex.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"
#include <dirent.h>
#include <algorithm>
#include <sys/stat.h>

Response handleAutoindex(const std::string& fs_path,
                         const std::string& uri,
                         const LocationConfig& loc) 
{
    (void) loc;
    Response res;

    DIR* dir = opendir(fs_path.c_str());
    if (dir == NULL)
    {
        res.setStatus(403);
        return res;
    }
    std :: vector <std :: string> FilesName;
    struct dirent* entry;
    while((entry = readdir(dir)) != NULL)
    {
        std :: string name = entry->d_name;
        if (name == "." || name == "..")
            continue;
        FilesName.push_back(name);
    }
    closedir(dir);
    std :: sort(FilesName.begin(), FilesName.end());

    std::string html = "<html><head><title>Index of " + uri + "</title></head><body>";
    html += "<h1>Index of " + uri + "</h1><hr><ul>";

    std::string base_uri = uri;
    if (!base_uri.empty() && base_uri[base_uri.length() - 1] != '/')
        base_uri += "/";

    for (size_t i = 0; i < FilesName.size(); ++i) {
        html += "<li><a href=\"" + base_uri + FilesName[i] + "\">" + FilesName[i] + "</a></li>";
    }
    html += "</ul><hr></body></html>";

    res.setStatus(200);
    res.setHeader("Content-Type", "text/html");
    res.setBodyFromString(html);
    return res;
}
