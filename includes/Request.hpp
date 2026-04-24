// =============================================================================
//  includes/Request.hpp
//  OWNER: [ilelmahi]   (produced by ilelmahi, consumed by oachbani)
//  PURPOSE: parsed HTTP request.  Populated incrementally by RequestParser as
//           bytes arrive on the client socket.  Fully valid only when the
//           parser returns PR_COMPLETE.
// =============================================================================

#ifndef REQUEST_HPP
#define REQUEST_HPP

#include "Common.hpp"

struct Request {
	// --- request line -------------------------------------------------------
	std::string                         method_str;    // raw verb: "GET"
	HttpMethod                          method;        // enum for fast dispatch
	std::string                         uri;           // raw URI as received
	std::string                         path;          // URI without query, %-decoded
	std::string                         query;         // everything after '?'
	std::string                         version;       // "HTTP/1.1"

	// --- headers ------------------------------------------------------------
	// Keys are stored LOWERCASE to make lookup case-insensitive.
	std::map<std::string, std::string>  headers;

	// --- body ---------------------------------------------------------------
	// Already un-chunked if Transfer-Encoding: chunked was used.
	std::vector<char>                   body;

	Request();

	// Case-insensitive header lookup.  Returns "" if not present.
	std::string getHeader(const std::string& name) const;

	// True if method + headers imply a body is expected (POST with Content-Length
	// or Transfer-Encoding: chunked).
	bool hasBody() const;
};

#endif // REQUEST_HPP
