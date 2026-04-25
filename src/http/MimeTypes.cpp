// =============================================================================
//  src/http/MimeTypes.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "MimeTypes.hpp"

std::string MimeTypes::fromPath(const std::string& path) {
    // TODO [ilelmahi]:
    //   1. find last '.' in path; if none -> "application/octet-stream"
    //   2. lowercase the extension
    //   3. static map (filled once) of common types:
    //        html htm  -> text/html
    //        css       -> text/css
    //        js        -> application/javascript
    //        json      -> application/json
    //        png       -> image/png
    //        jpg jpeg  -> image/jpeg
    //        gif       -> image/gif
    //        svg       -> image/svg+xml
    //        ico       -> image/x-icon
    //        txt       -> text/plain
    //        pdf       -> application/pdf
    //   4. fallback "application/octet-stream"
    (void)path;
    return "application/octet-stream";
}
