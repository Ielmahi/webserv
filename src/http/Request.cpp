// =============================================================================
//  src/http/Request.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "Request.hpp"

Request::Request()
    : method_str(), method(METHOD_UNKNOWN), uri(), path(), query(),
      version(), headers(), body() {}

void Request::reset() {
    // TODO [ilelmahi]: clear every field. Use containers' .clear() and
    //                  reset method enum to METHOD_UNKNOWN.
}

std::string Request::getHeader(const std::string& name) const {
    // TODO [ilelmahi]: lowercase `name`, look up in `headers`. "" if absent.
    (void)name;
    return "";
}

bool Request::hasBody() const {
    // TODO [ilelmahi]:
    //   - if Transfer-Encoding header equals "chunked" -> true
    //   - else if Content-Length present and > 0       -> true
    //   - else                                         -> false
    return false;
}
