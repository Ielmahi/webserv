// =============================================================================
//  src/http/ErrorPages.cpp
//  OWNER: [ilelmahi]
//  PURPOSE: canonical status messages + default error HTML.  Fully working
//           (covers every status code webserv emits).
// =============================================================================

#include "ErrorPages.hpp"

#include <sstream>

std::string ErrorPages::messageFor(int code) {
	switch (code) {
	// 1xx
	case 100: return "Continue";
	// 2xx
	case 200: return "OK";
	case 201: return "Created";
	case 204: return "No Content";
	case 206: return "Partial Content";
	// 3xx
	case 301: return "Moved Permanently";
	case 302: return "Found";
	case 303: return "See Other";
	case 304: return "Not Modified";
	case 307: return "Temporary Redirect";
	case 308: return "Permanent Redirect";
	// 4xx
	case 400: return "Bad Request";
	case 401: return "Unauthorized";
	case 403: return "Forbidden";
	case 404: return "Not Found";
	case 405: return "Method Not Allowed";
	case 408: return "Request Timeout";
	case 411: return "Length Required";
	case 413: return "Payload Too Large";
	case 414: return "URI Too Long";
	case 415: return "Unsupported Media Type";
	case 431: return "Request Header Fields Too Large";
	// 5xx
	case 500: return "Internal Server Error";
	case 501: return "Not Implemented";
	case 502: return "Bad Gateway";
	case 503: return "Service Unavailable";
	case 504: return "Gateway Timeout";
	case 505: return "HTTP Version Not Supported";
	}
	return "Unknown";
}

std::string ErrorPages::defaultBody(int code) {
	const std::string msg = messageFor(code);
	std::ostringstream ss;
	ss << "<!DOCTYPE html>\n"
	   << "<html><head><meta charset=\"utf-8\">"
	   << "<title>" << code << " " << msg << "</title>"
	   << "<style>body{font-family:system-ui,sans-serif;margin:3em auto;"
	   <<   "max-width:40em;padding:0 1em;color:#222}"
	   <<   "h1{font-size:1.5em}hr{border:0;border-top:1px solid #ccc;margin:1em 0}"
	   <<   ".foot{color:#777;font-size:.9em}</style></head><body>"
	   << "<h1>" << code << " &mdash; " << msg << "</h1>"
	   << "<hr><p class=\"foot\">webserv/0.1</p></body></html>\n";
	return ss.str();
}
