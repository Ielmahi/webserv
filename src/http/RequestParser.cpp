// =============================================================================
//  src/http/RequestParser.cpp
//  OWNER: [ilelmahi]
//  PURPOSE: incremental HTTP/1.1 request parser.  STUB: skeleton with the
//           state machine wired up.  Real parsing is ilelmahi's job.
//
//  BIG TODO [ilelmahi]:
//     (a) ST_REQUEST_LINE:
//           - accumulate bytes until first \r\n
//           - split into METHOD SP URI SP VERSION
//           - fill out.method_str, out.method (map to enum), out.uri
//           - split URI on '?' -> out.path + out.query
//           - %-decode out.path (e.g. "%20" -> " ")
//           - reject garbage with _http_error=400
//     (b) ST_HEADERS:
//           - accumulate until empty CRLF line (\r\n\r\n)
//           - for each header line "Name: value", lowercase Name, trim
//             whitespace around value, insert into out.headers
//           - reject invalid header syntax with _http_error=400
//           - reject header blocks larger than some limit (e.g. 8 KiB)
//             with _http_error=431
//           - Decide body mode:
//               * no body expected (GET/DELETE typically) -> ST_DONE
//               * Content-Length present -> ST_BODY_CONTENT_LENGTH
//               * Transfer-Encoding: chunked -> ST_BODY_CHUNKED
//               * both present -> 400 (RFC says reject)
//     (c) ST_BODY_CONTENT_LENGTH:
//           - copy bytes into out.body until _body_read == _content_length
//           - enforce client_max_body_size (413 if exceeded). The server
//             config is not visible here — store the cap on the parser
//             via a setter called from Connection::onPollIn, or check
//             the cap in the caller after PR_COMPLETE.
//     (d) ST_BODY_CHUNKED:
//           - delegate to ChunkedDecoder; when it reports CH_DONE, set DONE
// =============================================================================

#include "RequestParser.hpp"

RequestParser::RequestParser()
	: _state(ST_REQUEST_LINE)
	, _buffer()
	, _content_length(0)
	, _body_read(0)
	, _http_error(0)
{}

RequestParser::~RequestParser() {}

void RequestParser::reset() {
	_state          = ST_REQUEST_LINE;
	_buffer.clear();
	_content_length = 0;
	_body_read      = 0;
	_http_error     = 0;
}

ParseResult RequestParser::feedBytes(const char* buf, std::size_t n, Request& out) {
	(void)buf;
	(void)n;
	(void)out;
	// TODO [ilelmahi]: drive the state machine described at the top of the
	// file.  Loop until we either need more bytes (return PR_INCOMPLETE),
	// reach ST_DONE (return PR_COMPLETE), or error out (return PR_ERROR).
	return PR_INCOMPLETE;
}

// ---- internal helpers (stub) ----------------------------------------------

ParseResult RequestParser::parseRequestLine(Request& out) {
	(void)out;
	// TODO [ilelmahi]: see step (a) in the file header.
	return PR_INCOMPLETE;
}

ParseResult RequestParser::parseHeaders(Request& out) {
	(void)out;
	// TODO [ilelmahi]: see step (b) in the file header.
	return PR_INCOMPLETE;
}

ParseResult RequestParser::parseBodyContentLength(const char* buf,
                                                  std::size_t n,
                                                  Request& out) {
	(void)buf;
	(void)n;
	(void)out;
	// TODO [ilelmahi]: see step (c) in the file header.
	return PR_INCOMPLETE;
}

ParseResult RequestParser::parseBodyChunked(const char* buf,
                                            std::size_t n,
                                            Request& out) {
	(void)buf;
	(void)n;
	(void)out;
	// TODO [ilelmahi]: see step (d) in the file header.
	return PR_INCOMPLETE;
}
