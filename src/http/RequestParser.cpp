// =============================================================================
//  src/http/RequestParser.cpp
//  OWNER: [ilelmahi]
//
//  Stateful HTTP request parser. Fed bytes by [ostouayr]'s read loop.
// =============================================================================

#include "RequestParser.hpp"
#include <cctype>
#include <cstdlib>

RequestParser::RequestParser()
    : _state(ST_REQUEST_LINE), _req(), _error_reason(),
      _bytes_expected(0), _buffer(), _chunked() {}

RequestParser::~RequestParser() {}

ParseResult RequestParser::feedBytes(const char* buf, std::size_t n)
{
    if (_state == ST_ERROR)    return PARSE_ERROR;
    if (_state == ST_DONE)     return PARSE_COMPLETE;

    if (n > 0)
        _buffer.append(buf, n);

    bool progress = true;
    while (progress)
    {
        progress = false;
        if (_state == ST_REQUEST_LINE)
        {
            std::size_t pos = _buffer.find("\r\n");
            if (pos == std::string::npos)
                break;
            std::string line = _buffer.substr(0, pos);
            _buffer.erase(0, pos + 2);
            if (!parseRequestLine(line))
            {
                _state = ST_ERROR;
                return PARSE_ERROR;
            }
            _state = ST_HEADERS;
            progress = true;
        }
        else if (_state == ST_HEADERS)
        {
            std::size_t pos = _buffer.find("\r\n");
            if (pos == std::string::npos)
                break;
            std::string line = _buffer.substr(0, pos);
            _buffer.erase(0, pos + 2);

            if (line.empty())
            {
                std::string te = _req.getHeader("Transfer-Encoding");
                std::string cl = _req.getHeader("Content-Length");
                bool is_chunked = false;
                if (!te.empty())
                {
                    std::string te_lower = te;
                    for (std::string::size_type i = 0; i < te_lower.size(); ++i)
                        te_lower[i] = static_cast<char>(
                            std::tolower(static_cast<unsigned char>(te_lower[i])));
                    is_chunked = (te_lower == "chunked");
                }
                if (is_chunked)
                {
                    _state = ST_BODY_CHUNKED;
                    progress = true;
                }
                else if (!cl.empty())
                {
                    // Content-Length must be all digits. std::atol() would
                    // silently turn "J" into 0 (treated as no body), so we
                    // reject any non-digit char up front per RFC 7230.
                    for (std::string::size_type i = 0; i < cl.size(); ++i)
                    {
                        if (!std::isdigit(static_cast<unsigned char>(cl[i])))
                        {
                            fail("400 Bad Request: invalid Content-Length");
                            return PARSE_ERROR;
                        }
                    }
                    long val = std::atol(cl.c_str());
                    if (val < 0)
                    {
                        fail("400 Bad Request: negative Content-Length");
                        return PARSE_ERROR;
                    }
                    if (val == 0)
                    {
                        _state = ST_DONE;
                        return PARSE_COMPLETE;
                    }
                    _bytes_expected = static_cast<std::size_t>(val);
                    _state = ST_BODY_CONTENT_LENGTH;
                    progress = true;
                }
                else
                {
                    _state = ST_DONE;
                    return PARSE_COMPLETE;
                }
            }
            else
            {
                if (!parseHeaderLine(line))
                {
                    _state = ST_ERROR;
                    return PARSE_ERROR;
                }
                progress = true;
            }
        }
        else if (_state == ST_BODY_CONTENT_LENGTH)
        {
            if (_buffer.empty())
                break;
            std::size_t avail = _buffer.size();
            std::size_t take = (avail < _bytes_expected) ? avail : _bytes_expected;
            _req.body.insert(_req.body.end(),
                             _buffer.begin(),
                             _buffer.begin() + take);
            _buffer.erase(0, take);
            _bytes_expected -= take;
            if (_bytes_expected == 0)
            {
                _state = ST_DONE;
                return PARSE_COMPLETE;
            }
            progress = true;
        }
        else if (_state == ST_BODY_CHUNKED)
        {
            if (_buffer.empty())
                break;
            ChunkedDecoder::Status s = _chunked.feed(
                _buffer.data(), _buffer.size(), _req.body);
            _buffer.clear();
            if (s == ChunkedDecoder::CHUNK_DONE)
            {
                _state = ST_DONE;
                return PARSE_COMPLETE;
            }
            if (s == ChunkedDecoder::CHUNK_ERROR)
            {
                fail("400 Bad Request: malformed chunked encoding");
                return PARSE_ERROR;
            }
            progress = true;
        }
    }

    return PARSE_INCOMPLETE;
}

const Request&     RequestParser::getRequest()  const { return _req; }
const std::string& RequestParser::errorReason() const { return _error_reason; }

void RequestParser::reset()
{
    _state = ST_REQUEST_LINE;
    _req.reset();
    _error_reason.clear();
    _bytes_expected = 0;
    _buffer.clear();
    _chunked.reset();
}

bool RequestParser::parseRequestLine(const std::string& line)
{
    std::size_t sp1 = line.find(' ');
    if (sp1 == std::string::npos)
    {
        _error_reason = "400 Bad Request: missing space in request line";
        return false;
    }
    std::size_t sp2 = line.find(' ', sp1 + 1);
    if (sp2 == std::string::npos)
    {
        _error_reason = "400 Bad Request: missing second space in request line";
        return false;
    }
    if (line.find(' ', sp2 + 1) != std::string::npos)
    {
        _error_reason = "400 Bad Request: extra spaces in request line";
        return false;
    }

    std::string method  = line.substr(0, sp1);
    std::string uri     = line.substr(sp1 + 1, sp2 - sp1 - 1);
    std::string version = line.substr(sp2 + 1);

    if (method.empty() || uri.empty() || version.empty())
    {
        _error_reason = "400 Bad Request: empty token in request line";
        return false;
    }

    if (method == "GET")          _req.method = METHOD_GET;
    else if (method == "POST")    _req.method = METHOD_POST;
    else if (method == "DELETE")  _req.method = METHOD_DELETE;
    else
    {
        _req.method     = METHOD_UNKNOWN;
        _req.method_str = method;
        _error_reason   = "501 Not Implemented: method " + method;
        return false;
    }
    _req.method_str = method;

    if (uri[0] != '/')
    {
        _error_reason = "400 Bad Request: URI must start with '/'";
        return false;
    }

    if (version != "HTTP/1.0" && version != "HTTP/1.1")
    {
        _error_reason = "505 HTTP Version Not Supported: " + version;
        return false;
    }

    _req.uri     = uri;
    _req.version = version;

    std::size_t qpos = uri.find('?');
    if (qpos == std::string::npos)
    {
        _req.path  = uri;
        _req.query = "";
    }
    else
    {
        _req.path  = uri.substr(0, qpos);
        _req.query = uri.substr(qpos + 1);
    }

    return true;
}

bool RequestParser::parseHeaderLine(const std::string& line)
{
    std::size_t colon = line.find(':');
    if (colon == std::string::npos)
    {
        _error_reason = "400 Bad Request: header line missing colon";
        return false;
    }
    if (colon == 0)
    {
        _error_reason = "400 Bad Request: empty header name";
        return false;
    }
    char prev = line[colon - 1];
    if (prev == ' ' || prev == '\t')
    {
        _error_reason = "400 Bad Request: whitespace before ':' in header";
        return false;
    }

    std::string key   = line.substr(0, colon);
    std::string value = line.substr(colon + 1);

    std::size_t v_start = value.find_first_not_of(" \t");
    if (v_start == std::string::npos)
        value.clear();
    else
    {
        std::size_t v_end = value.find_last_not_of(" \t");
        value = value.substr(v_start, v_end - v_start + 1);
    }

    for (std::string::size_type i = 0; i < key.size(); ++i)
        key[i] = static_cast<char>(
            std::tolower(static_cast<unsigned char>(key[i])));

    _req.headers[key] = value;
    return true;
}

void RequestParser::fail(const std::string& reason)
{
    _state = ST_ERROR;
    _error_reason = reason;
}
