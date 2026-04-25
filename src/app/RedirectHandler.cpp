// =============================================================================
//  src/app/RedirectHandler.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"

Response handleRedirect(const std::string& target) {
    // TODO [oachbani]:
    //   Response r;
    //   r.setStatus(301);                     // or 302 if config says so
    //   r.setHeader("Location", target);
    //   r.setBodyFromString("");              // empty body is fine
    //   return r;
    (void)target;
    return Response();
}
