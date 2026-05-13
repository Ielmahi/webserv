// =============================================================================
//  includes/RequestParser.hpp
//  OWNER: [ilelmahi]  -- byte stream  ->  Request struct
//
//  Stateful, one instance per Connection. Allocated by [ostouayr] in
//  Connection's constructor. Fed bytes by [ostouayr]'s read loop.
//
//  Returns COMPLETE when the full request (line + headers + body) is
//  parsed. After COMPLETE, [oachbani]'s Router consumes getRequest().
// =============================================================================

#ifndef REQUEST_PARSER_HPP
#define REQUEST_PARSER_HPP

#include "Common.hpp"
#include "Request.hpp"
#include "ChunkedDecoder.hpp"

class RequestParser {
public:
    RequestParser();
    ~RequestParser();

    // [ilelmahi]: feed bytes, advance state machine.
    //   PARSE_INCOMPLETE -> need more bytes
    //   PARSE_COMPLETE   -> full request available via getRequest()
    //   PARSE_ERROR      -> malformed; check errorReason() and 400/etc.
    ParseResult feedBytes(const char* buf, std::size_t n);

    const Request&        getRequest()   const;
    const std::string&    errorReason()  const;

    // [ilelmahi]: prepare for the next request on a kept-alive conn
    void reset();

private:
    enum State {
        ST_REQUEST_LINE,           // waiting for "METHOD URI HTTP/x.y\r\n"
        ST_HEADERS,                // accumulating headers until \r\n\r\n
        ST_BODY_CONTENT_LENGTH,    // reading exactly Content-Length bytes
        ST_BODY_CHUNKED,           // delegating to ChunkedDecoder
        ST_DONE,
        ST_ERROR
    };

    State           _state;
    Request         _req;
    std::string     _error_reason;
    std::size_t     _bytes_expected;     // remaining body bytes to read
    std::string     _buffer;             // accumulator for line-oriented states
    ChunkedDecoder  _chunked;            // used in ST_BODY_CHUNKED

    // [ilelmahi]: parse the request line; returns false on malformed
    bool parseRequestLine(const std::string& line);

    // [ilelmahi]: parse one header line "Key: value"; returns false on bad
    bool parseHeaderLine(const std::string& line);

    // [ilelmahi]: transition to ST_ERROR with `reason`
    void fail(const std::string& reason);

    RequestParser(const RequestParser&);
    RequestParser& operator=(const RequestParser&);
};

#endif // REQUEST_PARSER_HPP
