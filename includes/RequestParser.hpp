#ifndef REQUEST_PARSER_HPP
#define REQUEST_PARSER_HPP

#include "Common.hpp"
#include "Request.hpp"
#include "ChunkedDecoder.hpp"

class RequestParser {
public:
    RequestParser();
    ~RequestParser();

    ParseResult feedBytes(const char* buf, std::size_t n);

    const Request&        getRequest()   const;
    const std::string&    errorReason()  const;

    void reset();

private:
    enum State {
        ST_REQUEST_LINE,
        ST_HEADERS,
        ST_BODY_CONTENT_LENGTH,
        ST_BODY_CHUNKED,
        ST_DONE,
        ST_ERROR
    };

    State           _state;
    Request         _req;
    std::string     _error_reason;
    std::size_t     _bytes_expected;
    std::string     _buffer;
    ChunkedDecoder  _chunked;

    bool parseRequestLine(const std::string& line);

    bool parseHeaderLine(const std::string& line);

    void fail(const std::string& reason);

    RequestParser(const RequestParser&);
    RequestParser& operator=(const RequestParser&);
};

#endif
