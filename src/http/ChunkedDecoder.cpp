// =============================================================================
//  src/http/ChunkedDecoder.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "ChunkedDecoder.hpp"

ChunkedDecoder::ChunkedDecoder()
    : _state(ST_SIZE_LINE), _size_line(), _remaining(0) {}

ChunkedDecoder::Status ChunkedDecoder::feed(const char* buf, std::size_t n,
                                            std::vector<char>& out) {
    std::size_t i = 0;
    while (i < n)
    {
        if (_state == ST_DONE)  return CHUNK_DONE;
        if (_state == ST_ERROR) return CHUNK_ERROR;

        if (_state == ST_SIZE_LINE)
        {
            _size_line.push_back(buf[i++]);
            std::size_t L = _size_line.size();
            if (L >= 2 && _size_line[L - 2] == '\r' && _size_line[L - 1] == '\n')
            {
                std::string size_str(_size_line, 0, L - 2);
                _size_line.clear();

                std::size_t semi = size_str.find(';');
                if (semi != std::string::npos)
                    size_str.erase(semi);
                while (!size_str.empty())
                {
                    char c = size_str[size_str.size() - 1];
                    if (c != ' ' && c != '\t') break;
                    size_str.erase(size_str.size() - 1);
                }

                if (size_str.empty())
                {
                    _state = ST_ERROR;
                    return CHUNK_ERROR;
                }

                std::size_t size = 0;
                for (std::size_t k = 0; k < size_str.size(); ++k)
                {
                    char ch = size_str[k];
                    int d;
                    if      (ch >= '0' && ch <= '9') d = ch - '0';
                    else if (ch >= 'a' && ch <= 'f') d = ch - 'a' + 10;
                    else if (ch >= 'A' && ch <= 'F') d = ch - 'A' + 10;
                    else {
                        _state = ST_ERROR;
                        return CHUNK_ERROR;
                    }
                    if (size > ((std::size_t)-1 - (std::size_t)d) / 16)
                    {
                        _state = ST_ERROR;
                        return CHUNK_ERROR;
                    }
                    size = size * 16 + static_cast<std::size_t>(d);
                }

                if (size == 0)
                    _state = ST_TRAILER;
                else
                {
                    _remaining = size;
                    _state = ST_CHUNK_DATA;
                }
            }
        }
        else if (_state == ST_CHUNK_DATA)
        {
            std::size_t avail = n - i;
            std::size_t take  = (avail < _remaining) ? avail : _remaining;
            out.insert(out.end(), buf + i, buf + i + take);
            i += take;
            _remaining -= take;
            if (_remaining == 0)
                _state = ST_CHUNK_CRLF;
        }
        else if (_state == ST_CHUNK_CRLF)
        {
            char c = buf[i++];
            _size_line.push_back(c);
            std::size_t L = _size_line.size();
            if (L == 1 && c != '\r')
            {
                _state = ST_ERROR;
                return CHUNK_ERROR;
            }
            if (L == 2)
            {
                if (c != '\n')
                {
                    _state = ST_ERROR;
                    return CHUNK_ERROR;
                }
                _size_line.clear();
                _state = ST_SIZE_LINE;
            }
        }
        else if (_state == ST_TRAILER)
        {
            _size_line.push_back(buf[i++]);
            std::size_t L = _size_line.size();
            if (L >= 2 && _size_line[L - 2] == '\r' && _size_line[L - 1] == '\n')
            {
                if (L == 2)
                {
                    _size_line.clear();
                    _state = ST_DONE;
                    return CHUNK_DONE;
                }
                _size_line.clear();
            }
        }
    }
    if (_state == ST_DONE)  return CHUNK_DONE;
    return CHUNK_NEED_MORE;
}

void ChunkedDecoder::reset()
{
    _state = ST_SIZE_LINE;
    _size_line.clear();
    _remaining = 0;
}
