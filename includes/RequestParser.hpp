// =============================================================================
//  includes/RequestParser.hpp
//  OWNER: [ilelmahi]
//  PURPOSE: incremental HTTP/1.1 request parser.  Driven by Connection::onPollIn
//           via feedBytes().  Fills Request& incrementally; returns
//           PR_INCOMPLETE until the full request (headers + body) is known,
//           then PR_COMPLETE.  PR_ERROR means respond 400 and close.
// =============================================================================

#ifndef REQUEST_PARSER_HPP
#define REQUEST_PARSER_HPP

#include "Common.hpp"
#include "Request.hpp"

class RequestParser {
public:
	RequestParser();
	~RequestParser();

	// Consume `buf[0..n)`.  Appends progress to `out`.  Returns:
	//   PR_INCOMPLETE  -> keep feeding more bytes
	//   PR_COMPLETE    -> `out` is fully valid, hand it to the Router
	//   PR_ERROR       -> malformed; Connection should send 400 and close
	//
	// [ilelmahi] TODO: implement the full state machine described in _state.
	ParseResult feedBytes(const char* buf, std::size_t n, Request& out);

	// Call when a connection is reused (keep-alive) before the next request.
	void reset();

	// Exposed so Connection/Router can decide on the error response code
	// (400 vs 413 vs 501 ...).
	int httpErrorCode() const { return _http_error; }

private:
	// --- state machine ---
	// [ilelmahi] TODO: advance through these in feedBytes().
	enum State {
		ST_REQUEST_LINE = 0, // have not yet parsed "METHOD URI HTTP/x.y\r\n"
		ST_HEADERS,          // parsing header lines until the terminating \r\n
		ST_BODY_CONTENT_LENGTH, // fixed-length body based on Content-Length
		ST_BODY_CHUNKED,     // chunked body, delegate to ChunkedDecoder
		ST_DONE,             // PR_COMPLETE already returned; reset() to reuse
		ST_ERROR             // PR_ERROR; inspect httpErrorCode()
	};

	State         _state;
	std::string   _buffer;          // accumulator for line-based parsing
	std::size_t   _content_length;  // valid only in ST_BODY_CONTENT_LENGTH
	std::size_t   _body_read;
	int           _http_error;      // set when transitioning to ST_ERROR

	// Internal helpers (implement in .cpp; keep private so the state machine
	// remains the only public contract).
	ParseResult parseRequestLine(Request& out);
	ParseResult parseHeaders(Request& out);
	ParseResult parseBodyContentLength(const char* buf, std::size_t n, Request& out);
	ParseResult parseBodyChunked(const char* buf, std::size_t n, Request& out);

	RequestParser(const RequestParser&);
	RequestParser& operator=(const RequestParser&);
};

#endif // REQUEST_PARSER_HPP
