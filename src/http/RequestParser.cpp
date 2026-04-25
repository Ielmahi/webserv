// =============================================================================
//  src/http/RequestParser.cpp
//  OWNER: [ilelmahi]
//
//  Stateful HTTP request parser. Fed bytes by [ostouayr]'s read loop.
// =============================================================================

#include "RequestParser.hpp"

RequestParser::RequestParser()
    : _state(ST_REQUEST_LINE), _req(), _error_reason(), _bytes_expected(0) {}

RequestParser::~RequestParser() {}

ParseResult RequestParser::feedBytes(const char* buf, std::size_t n) {
    // TODO [ilelmahi]: the heart of the HTTP parser. State machine:
    //
    //   ST_REQUEST_LINE:
    //     accumulate bytes into a line buffer; when "\r\n" seen,
    //     call parseRequestLine(line). On success move to ST_HEADERS.
    //
    //   ST_HEADERS:
    //     for each "\r\n"-terminated line: if line is empty, headers done.
    //       - if Transfer-Encoding: chunked   -> ST_BODY_CHUNKED
    //       - else if Content-Length > 0      -> ST_BODY_CONTENT_LENGTH,
    //                                            _bytes_expected = CL
    //       - else                            -> ST_DONE (return COMPLETE)
    //     Otherwise call parseHeaderLine(line).
    //
    //   ST_BODY_CONTENT_LENGTH:
    //     append min(n, _bytes_expected) bytes to _req.body.
    //     decrement _bytes_expected. when 0 -> ST_DONE.
    //
    //   ST_BODY_CHUNKED:
    //     delegate to a ChunkedDecoder member; on CHUNK_DONE -> ST_DONE.
    //
    //   On any malformed input: call fail(reason); return PARSE_ERROR.
    //
    // Important: bytes may arrive in arbitrary chunks. The parser must
    // tolerate: a header line split across two recv()s, an empty recv,
    // body bytes arriving with the headers in the same buffer, etc.
    (void)buf; (void)n;
    return PARSE_INCOMPLETE;
}

const Request&     RequestParser::getRequest()  const { return _req; }
const std::string& RequestParser::errorReason() const { return _error_reason; }

void RequestParser::reset() {
    // TODO [ilelmahi]:
    //   _state = ST_REQUEST_LINE;
    //   _req.reset();
    //   _error_reason.clear();
    //   _bytes_expected = 0;
}

bool RequestParser::parseRequestLine(const std::string& line) {
    // TODO [ilelmahi]:
    //   split into 3 tokens by space: method, uri, version.
    //   - method must be one of GET POST DELETE (else 501 Not Implemented).
    //   - uri must start with '/'.
    //   - version must be "HTTP/1.0" or "HTTP/1.1".
    //   split uri into _req.path and _req.query at the first '?'.
    //   set _req.method enum from method string.
    (void)line;
    return false;
}

bool RequestParser::parseHeaderLine(const std::string& line) {
    // TODO [ilelmahi]:
    //   find first ':', split into key/value.
    //   trim leading/trailing whitespace from value.
    //   lowercase key, then _req.headers[key] = value.
    //   reject lines with no colon or with whitespace before colon (RFC 7230).
    (void)line;
    return false;
}

void RequestParser::fail(const std::string& reason) {
    _state = ST_ERROR;
    _error_reason = reason;
}
