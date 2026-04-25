// =============================================================================
//  includes/ChunkedDecoder.hpp
//  OWNER: [ilelmahi]  -- decodes "Transfer-Encoding: chunked" bodies
//
//  Used by RequestParser when the request has chunked encoding.
//  Subject IV.3: "for chunked requests, your server needs to un-chunk
//  them, the CGI will expect EOF as the end of the body".
// =============================================================================

#ifndef CHUNKED_DECODER_HPP
#define CHUNKED_DECODER_HPP

#include "Common.hpp"

class ChunkedDecoder {
public:
    enum Status {
        CHUNK_NEED_MORE,    // call again with more bytes
        CHUNK_DONE,         // terminator chunk reached
        CHUNK_ERROR         // malformed
    };

    ChunkedDecoder();

    // [ilelmahi]: feed n bytes; append decoded payload to `out`
    Status feed(const char* buf, std::size_t n, std::vector<char>& out);

    void reset();

private:
    enum State {
        ST_SIZE_LINE,       // reading "<hex>\r\n"
        ST_CHUNK_DATA,      // reading exactly _remaining bytes
        ST_CHUNK_CRLF,      // expecting trailing "\r\n"
        ST_TRAILER,         // optional trailer headers
        ST_DONE,
        ST_ERROR
    };

    State         _state;
    std::string   _size_line;        // accumulator for hex size
    std::size_t   _remaining;        // bytes left in current chunk
};

#endif // CHUNKED_DECODER_HPP
