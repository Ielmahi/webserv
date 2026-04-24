// =============================================================================
//  includes/ChunkedDecoder.hpp
//  OWNER: [ilelmahi]
//  PURPOSE: Transfer-Encoding: chunked decoder.  Feeds bytes in, appends
//           decoded bytes to Request::body.  Used by RequestParser when the
//           request has Transfer-Encoding: chunked.
//
//           IMPORTANT: the subject says CGI must receive an un-chunked body,
//           with EOF at the end.  Chunked decoding therefore also runs before
//           writing to the CGI's stdin pipe.
// =============================================================================

#ifndef CHUNKED_DECODER_HPP
#define CHUNKED_DECODER_HPP

#include "Common.hpp"

class ChunkedDecoder {
public:
	ChunkedDecoder();

	// Consume `buf[0..n)`.  Appends any fully-decoded payload bytes to `out`.
	// Returns:
	//   PR_INCOMPLETE -> need more bytes
	//   PR_COMPLETE   -> saw the 0-length terminator; decoding finished
	//   PR_ERROR      -> malformed chunk header or size
	//
	// [ilelmahi] TODO: implement chunk-size line parsing (hex), payload copy,
	// \r\n between chunks, final 0\r\n\r\n.
	ParseResult feed(const char* buf, std::size_t n, std::vector<char>& out);

	void reset();

private:
	enum State {
		CH_SIZE = 0,  // reading chunk-size line
		CH_DATA,      // copying chunk_size bytes into `out`
		CH_CRLF,      // consuming the \r\n that follows each chunk's data
		CH_DONE,      // final 0-chunk seen
		CH_ERROR
	};

	State         _state;
	std::string   _line_buf;
	std::size_t   _chunk_size;
	std::size_t   _chunk_read;
};

#endif // CHUNKED_DECODER_HPP
