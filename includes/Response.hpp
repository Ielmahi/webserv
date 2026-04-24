// =============================================================================
//  includes/Response.hpp
//  OWNER: [ilelmahi]   (produced by oachbani's handlers, serialized by ilelmahi)
//  PURPOSE: structured HTTP response.  Handlers in src/app and src/cgi fill one
//           of these, then ResponseSerializer turns it into wire bytes.
// =============================================================================

#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "Common.hpp"

struct Response {
	int                                 status_code;    // 200, 301, 404 ...
	std::string                         status_message; // "OK", "Not Found" ...
	std::map<std::string, std::string>  headers;        // canonical-cased keys ("Content-Type")
	std::vector<char>                   body;

	Response();

	// Sets status_code and a default status_message via ErrorPages::messageFor().
	// Handlers can override status_message by writing to the field directly.
	void setStatus(int code);

	void setHeader(const std::string& name, const std::string& value);

	// Convenience for textual responses.  Does NOT set Content-Type; call
	// setHeader("Content-Type", ...) explicitly.
	void setBodyFromString(const std::string& s);
};

// -------------------------------------------------------------------
// Serializer.  Stateless; produces the wire-format bytes for a Response.
// -------------------------------------------------------------------
class ResponseSerializer {
public:
	// Adds Content-Length automatically from body.size() if absent.
	// Does NOT add Date, Server, Connection — leave that to the caller if
	// needed.
	static std::vector<char> serialize(const Response& r);

	// Shortcut: build a ready-to-send Response for an HTTP error code.  Uses
	// `error_pages[code]` if the file is readable, otherwise the built-in
	// default HTML from ErrorPages::defaultBody().
	static Response buildErrorResponse(int code,
	                                   const std::map<int, std::string>& error_pages);
};

#endif // RESPONSE_HPP
