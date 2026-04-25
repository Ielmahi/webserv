// =============================================================================
//  src/http/Response.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "Response.hpp"
#include "ErrorPages.hpp"

Response::Response()
    : status_code(200), status_message("OK"), headers(), body() {}

void Response::reset() {
    // TODO [ilelmahi]: status_code = 200; status_message = "OK";
    //                  headers.clear(); body.clear();
}

void Response::setStatus(int code) {
    // TODO [ilelmahi]:
    //   status_code = code;
    //   status_message = ErrorPages::messageFor(code);
    (void)code;
}

void Response::setHeader(const std::string& k, const std::string& v) {
    // TODO [ilelmahi]: headers[k] = v;   (overwrite semantics)
    (void)k; (void)v;
}

void Response::setBodyFromString(const std::string& s) {
    // TODO [ilelmahi]:
    //   body.assign(s.begin(), s.end());
    (void)s;
}
