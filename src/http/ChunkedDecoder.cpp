// =============================================================================
//  src/http/ChunkedDecoder.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "ChunkedDecoder.hpp"

ChunkedDecoder::ChunkedDecoder()
    : _state(ST_SIZE_LINE), _size_line(), _remaining(0) {}

ChunkedDecoder::Status ChunkedDecoder::feed(const char* buf, std::size_t n,
                                            std::vector<char>& out) {
    // TODO [ilelmahi]: state machine
    //
    //   ST_SIZE_LINE:
    //     read bytes into _size_line until "\r\n".
    //     parse hex up to ';' (chunk extensions ignored).
    //     if size == 0: move to ST_TRAILER.
    //     else:        _remaining = size; move to ST_CHUNK_DATA.
    //
    //   ST_CHUNK_DATA:
    //     append min(available, _remaining) bytes to `out`.
    //     when _remaining hits 0: move to ST_CHUNK_CRLF.
    //
    //   ST_CHUNK_CRLF:
    //     expect exactly "\r\n"; back to ST_SIZE_LINE.
    //
    //   ST_TRAILER:
    //     read trailer headers (we ignore them) until empty line "\r\n".
    //     then ST_DONE -> return CHUNK_DONE.
    //
    //   On any malformed input -> ST_ERROR -> CHUNK_ERROR.
    //
    //   Note: input bytes may straddle state boundaries, so process in
    //   a loop that consumes whatever is available at each step.
    (void)buf; (void)n; (void)out;
    return CHUNK_NEED_MORE;
}

void ChunkedDecoder::reset() {
    _state = ST_SIZE_LINE;
    _size_line.clear();
    _remaining = 0;
}
