// =============================================================================
//  src/app/RedirectHandler.cpp
//  OWNER: [oachbani]
//  PURPOSE: emit 301/302/307/308 based on LocationConfig::redirect.  STUB.
// =============================================================================

#include "Handlers.hpp"
#include "ErrorPages.hpp"

#include <sstream>

Response Handlers::handleRedirect(const LocationConfig& loc) {
	// TODO [oachbani]:
	//   Parse loc.redirect as "<code> <url>".
	//     e.g. "301 https://example.com/new" -> code=301, url="https://..."
	//   If parse fails, return 500.
	//   Build a Response with that status, Location: url, and a tiny HTML
	//   body pointing the user to the target (some browsers show it on
	//   slow networks).
	Response r;
	r.setStatus(500);
	r.setHeader("Content-Type", "text/plain");
	std::ostringstream ss;
	ss << "RedirectHandler not yet implemented\n"
	   << "  configured: " << loc.redirect << "\n";
	r.setBodyFromString(ss.str());
	return r;
}
