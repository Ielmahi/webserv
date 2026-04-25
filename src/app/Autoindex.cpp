// =============================================================================
//  src/app/Autoindex.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"

Response handleAutoindex(const std::string& fs_path,
                         const std::string& uri,
                         const LocationConfig& loc) {
    // TODO [oachbani]:
    //   1. opendir(fs_path); on failure -> 403 or 500.
    //   2. readdir loop, skipping "." and ".."; collect names.
    //   3. sort alphabetically (optional but nicer).
    //   4. build HTML:
    //        <html><body><h1>Index of <uri></h1><ul>
    //        for each name: <li><a href="<uri>/<name>"><name></a></li>
    //        </ul></body></html>
    //      remember to close tags. URL-escape names to be safe.
    //   5. closedir.
    //   6. Response 200, Content-Type: text/html, body = generated HTML.
    (void)fs_path; (void)uri; (void)loc;
    return Response();
}
