// =============================================================================
//  src/http/Response.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "Response.hpp"
#include "ErrorPages.hpp"

Response::Response()
    : status_code(200), status_message("OK"), headers(), body() {}

void Response::reset() {
    status_code = 200;
    status_message = "OK";
    headers.clear();
    body.clear();
}

void Response::setStatus(int code) {
    status_code = code;
    status_message = ErrorPages::messageFor(code);
}

void Response::setHeader(const std::string& k, const std::string& v) {
    headers[k] = v;
}

void Response::setBodyFromString(const std::string& s) {
    body.assign(s.begin(), s.end());
}
