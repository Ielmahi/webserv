// =============================================================================
//  includes/ErrorPages.hpp
//  OWNER: [ilelmahi]  -- status code text + default error page bodies
// =============================================================================

#ifndef ERROR_PAGES_HPP
#define ERROR_PAGES_HPP

#include "Common.hpp"

class ErrorPages {
public:
    // [ilelmahi]: "OK", "Not Found", "Internal Server Error", ...
    //             fallback "Unknown" if code is unrecognized.
    static std::string messageFor(int code);

    // [ilelmahi]: simple HTML body shown when no custom error page exists
    static std::string defaultBody(int code);
};

#endif // ERROR_PAGES_HPP
