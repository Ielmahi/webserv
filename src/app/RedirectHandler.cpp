// =============================================================================
//  src/app/RedirectHandler.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"

Response handleRedirect(const std::string& target) {
      Response r;
      r.setStatus(301);
      r.setHeader("Location", target);
      r.setBodyFromString("");
      return r;
}
