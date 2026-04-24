// =============================================================================
//  src/http/Request.cpp
//  OWNER: [ilelmahi]
//  PURPOSE: Request struct helpers.  Parsing lives in RequestParser.cpp.
// =============================================================================

#include "Request.hpp"

#include <cctype>

Request::Request()
	: method_str()
	, method(METHOD_UNKNOWN)
	, uri()
	, path()
	, query()
	, version()
	, headers()
	, body()
{}

// Lowercase `s` in-place into `out`.  Small helper for case-insensitive
// header lookup.
static std::string toLower(const std::string& s) {
	std::string out(s.size(), '\0');
	for (std::size_t i = 0; i < s.size(); ++i) {
		out[i] = static_cast<char>(std::tolower(
			static_cast<unsigned char>(s[i])));
	}
	return out;
}

std::string Request::getHeader(const std::string& name) const {
	std::map<std::string, std::string>::const_iterator it =
		headers.find(toLower(name));
	if (it == headers.end()) return "";
	return it->second;
}

bool Request::hasBody() const {
	// A body is announced by EITHER a Content-Length header OR
	// Transfer-Encoding: chunked.
	if (!getHeader("content-length").empty()) return true;
	const std::string te = getHeader("transfer-encoding");
	if (!te.empty() && te.find("chunked") != std::string::npos) return true;
	return false;
}
