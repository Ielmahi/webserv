// =============================================================================
//  src/app/RedirectHandler.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"

Response handleRedirect(const std::string& target, int status_code) {
      Response r;
      r.setStatus(status_code);
      r.setHeader("Location", target);
      r.setBodyFromString("");
      return r;
}
