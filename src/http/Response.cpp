// =============================================================================
//  src/http/Response.cpp
//  OWNER: [ilelmahi]
//  PURPOSE: Response struct helpers.  Serialization lives in
//           ResponseSerializer.cpp.
// =============================================================================

#include "Response.hpp"
#include "ErrorPages.hpp"

Response::Response()
	: status_code(200)
	, status_message("OK")
	, headers()
	, body()
{}

void Response::setStatus(int code) {
	status_code    = code;
	status_message = ErrorPages::messageFor(code);
}

void Response::setHeader(const std::string& name, const std::string& value) {
	headers[name] = value;
}

void Response::setBodyFromString(const std::string& s) {
	body.assign(s.begin(), s.end());
}
