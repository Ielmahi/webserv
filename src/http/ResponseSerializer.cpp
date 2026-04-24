// =============================================================================
//  src/http/ResponseSerializer.cpp
//  OWNER: [ilelmahi]
//  PURPOSE: turn a Response into HTTP/1.1 wire bytes.  Fully working.
// =============================================================================

#include "Response.hpp"
#include "ErrorPages.hpp"

#include <sstream>
#include <fstream>

// Auto-adds Content-Length if the caller didn't set one.  Preserves the
// caller's casing for header names.
std::vector<char> ResponseSerializer::serialize(const Response& r) {
	std::ostringstream head;

	head << "HTTP/1.1 " << r.status_code << " " << r.status_message << "\r\n";

	// Copy headers, and synthesize Content-Length if missing.  Header names
	// are compared case-insensitively — but we only need to avoid duplicates
	// for the one we add.
	bool has_content_length = false;
	for (std::map<std::string, std::string>::const_iterator it = r.headers.begin();
	     it != r.headers.end(); ++it) {
		std::string lower = it->first;
		for (std::size_t i = 0; i < lower.size(); ++i) {
			if (lower[i] >= 'A' && lower[i] <= 'Z') lower[i] += 32;
		}
		if (lower == "content-length") has_content_length = true;
		head << it->first << ": " << it->second << "\r\n";
	}
	if (!has_content_length) {
		head << "Content-Length: " << r.body.size() << "\r\n";
	}
	head << "\r\n";

	const std::string hs = head.str();
	std::vector<char> out;
	out.reserve(hs.size() + r.body.size());
	out.insert(out.end(), hs.begin(), hs.end());
	out.insert(out.end(), r.body.begin(), r.body.end());
	return out;
}

// Build a full error response.  Uses the configured custom error page if
// the file opens OK; otherwise falls back to the built-in HTML template.
Response ResponseSerializer::buildErrorResponse(
	int code,
	const std::map<int, std::string>& error_pages)
{
	Response r;
	r.setStatus(code);
	r.setHeader("Content-Type", "text/html; charset=utf-8");
	r.setHeader("Connection",   "close");

	// Custom page?
	std::map<int, std::string>::const_iterator it = error_pages.find(code);
	if (it != error_pages.end()) {
		// Leading slash on the configured path is treated as project-relative.
		std::string p = it->second;
		if (!p.empty() && p[0] == '/') p = "." + p;
		std::ifstream in(p.c_str(), std::ios::binary);
		if (in.good()) {
			std::ostringstream ss;
			ss << in.rdbuf();
			const std::string s = ss.str();
			r.body.assign(s.begin(), s.end());
			return r;
		}
	}
	// Fallback.
	r.setBodyFromString(ErrorPages::defaultBody(code));
	return r;
}
