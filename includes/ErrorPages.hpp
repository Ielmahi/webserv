// =============================================================================
//  includes/ErrorPages.hpp
//  OWNER: [ilelmahi]
//  PURPOSE: default HTTP status messages + default error body HTML.  Used
//           whenever the config's error_pages map does not have a custom
//           file for a given status code.
// =============================================================================

#ifndef ERROR_PAGES_HPP
#define ERROR_PAGES_HPP

#include "Common.hpp"

class ErrorPages {
public:
	// Canonical reason-phrase for `code`.  "OK", "Not Found", "Internal
	// Server Error", etc.  Returns "Unknown" for codes we don't know.
	static std::string messageFor(int code);

	// Minimal self-contained HTML explaining the status.  Used when no custom
	// error page is configured or the configured one is unreadable.
	static std::string defaultBody(int code);
};

#endif // ERROR_PAGES_HPP
