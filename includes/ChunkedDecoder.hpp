#ifndef CHUNKED_DECODER_HPP
#define CHUNKED_DECODER_HPP

#include "Common.hpp"

class ChunkedDecoder {
public:
    enum Status {
        CHUNK_NEED_MORE,
        CHUNK_DONE,
        CHUNK_ERROR
    };

    ChunkedDecoder();

    Status feed(const char* buf, std::size_t n, std::vector<char>& out);

    void reset();

private:
    enum State {
        ST_SIZE_LINE,
        ST_CHUNK_DATA,
        ST_CHUNK_CRLF,
        ST_TRAILER,
        ST_DONE,
        ST_ERROR
    };

    State         _state;
    std::string   _size_line;
    std::size_t   _remaining;
};

#endif
