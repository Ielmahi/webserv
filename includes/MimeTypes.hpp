// =============================================================================
//  includes/MimeTypes.hpp
//  OWNER: [ilelmahi]  -- file extension -> Content-Type lookup
// =============================================================================

#ifndef MIME_TYPES_HPP
#define MIME_TYPES_HPP

#include "Common.hpp"

class MimeTypes {
public:
    // [ilelmahi]: returns "text/html", "image/png", etc.
    //             fallback "application/octet-stream" if extension unknown.
    static std::string fromPath(const std::string& path);
};

#endif // MIME_TYPES_HPP
