// =============================================================================
//  src/http/ChunkedDecoder.cpp
//  OWNER: [ilelmahi]
//  PURPOSE: Transfer-Encoding: chunked decoder.  STUB.
//
//  The wire format:
//      chunk       = chunk-size CRLF chunk-data CRLF
//      chunk-size  = 1*HEXDIG      (may carry ";extension" we can ignore)
//      last-chunk  = "0" CRLF
//      trailer     = *(header CRLF)
//      chunked-body= *chunk last-chunk trailer CRLF
// =============================================================================

#include "ChunkedDecoder.hpp"

ChunkedDecoder::ChunkedDecoder()
	: _state(CH_SIZE)
	, _line_buf()
	, _chunk_size(0)
	, _chunk_read(0)
{}

void ChunkedDecoder::reset() {
	_state = CH_SIZE;
	_line_buf.clear();
	_chunk_size = 0;
	_chunk_read = 0;
}

ParseResult ChunkedDecoder::feed(const char* buf, std::size_t n,
                                 std::vector<char>& out) {
	(void)buf;
	(void)n;
	(void)out;
	// TODO [ilelmahi]:
	//   while there are bytes left in buf:
	//     CH_SIZE: accumulate chars into _line_buf until \r\n; parse hex.
	//              If 0 -> CH_DONE (consume possible trailer then final \r\n).
	//              Else _chunk_size = hex, _chunk_read = 0, state = CH_DATA.
	//     CH_DATA: copy min(remaining, _chunk_size - _chunk_read) into `out`.
	//              When _chunk_read == _chunk_size -> state = CH_CRLF.
	//     CH_CRLF: expect \r\n exactly; consume it; state = CH_SIZE.
	//     CH_DONE: return PR_COMPLETE.
	//     Any deviation -> state = CH_ERROR and return PR_ERROR.
	return PR_INCOMPLETE;
}
