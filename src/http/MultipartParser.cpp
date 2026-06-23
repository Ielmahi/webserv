// =============================================================================
//  src/http/MultipartParser.cpp
//  OWNER: [ilelmahi]
// =============================================================================

#include "MultipartParser.hpp"
#include <cctype>
#include <cstring>

static const char* findBytes(const char* hay, std::size_t hay_len,
                             const char* needle, std::size_t needle_len)
{
    if (needle_len == 0 || needle_len > hay_len)
        return 0;
    const char* end = hay + hay_len - needle_len + 1;
    for (const char* p = hay; p < end; ++p)
    {
        if (std::memcmp(p, needle, needle_len) == 0)
            return p;
    }
    return 0;
}

static std::string toLower(const std::string& s)
{
    std::string out;
    out.reserve(s.size());
    for (std::size_t i = 0; i < s.size(); ++i)
        out.push_back(static_cast<char>(
            std::tolower(static_cast<unsigned char>(s[i]))));
    return out;
}

static std::string trim(const std::string& s)
{
    std::size_t a = s.find_first_not_of(" \t");
    if (a == std::string::npos) return "";
    std::size_t b = s.find_last_not_of(" \t");
    return s.substr(a, b - a + 1);
}

// Extract `key="value"` or `key=value` from a parameter string, where the key
// must be a standalone token (preceded by start/';'/whitespace) so that
// looking up "name" does not accidentally match inside "filename".
static std::string extractParam(const std::string& s, const std::string& key)
{
    std::string needle = key + "=";
    std::size_t pos = 0;
    while (pos < s.size())
    {
        std::size_t found = s.find(needle, pos);
        if (found == std::string::npos) return "";
        bool standalone = (found == 0)
                       || s[found - 1] == ';'
                       || s[found - 1] == ' '
                       || s[found - 1] == '\t';
        if (!standalone) { pos = found + 1; continue; }

        std::size_t v = found + needle.size();
        if (v >= s.size()) return "";

        if (s[v] == '"')
        {
            std::size_t e = s.find('"', v + 1);
            if (e == std::string::npos) return "";
            return s.substr(v + 1, e - v - 1);
        }
        std::size_t e = s.find_first_of("; \t", v);
        if (e == std::string::npos) e = s.size();
        return s.substr(v, e - v);
    }
    return "";
}

// Parse a block of header lines [begin, end) into part.headers (keys lowercased,
// values trimmed). Then extract name/filename/content_type into the part.
static void parseHeaders(const char* begin, const char* end, MultipartPart& part)
{
    const char* p = begin;
    while (p < end)
    {
        const char* line_end = findBytes(p, end - p, "\r\n", 2);
        if (line_end == 0) line_end = end;

        std::string line(p, line_end - p);
        std::size_t colon = line.find(':');
        if (colon != std::string::npos && colon > 0)
        {
            std::string key = toLower(line.substr(0, colon));
            std::string val = trim(line.substr(colon + 1));
            part.headers[key] = val;
        }

        if (line_end == end) break;
        p = line_end + 2;
    }

    std::map<std::string, std::string>::const_iterator it;
    it = part.headers.find("content-disposition");
    if (it != part.headers.end())
    {
        part.name     = extractParam(it->second, "name");
        part.filename = extractParam(it->second, "filename");
    }
    it = part.headers.find("content-type");
    if (it != part.headers.end())
        part.content_type = it->second;
}

bool MultipartParser::parse(const std::vector<char>& body,
                            const std::string& boundary,
                            std::vector<MultipartPart>& out)
{
    if (boundary.empty() || body.empty())
        return false;

    std::string db = "--" + boundary;
    const char* data = &body[0];
    std::size_t data_len = body.size();

    const char* p = findBytes(data, data_len, db.data(), db.size());
    if (p == 0) return false;
    p += db.size();

    while (true)
    {
        std::size_t rem = data_len - (p - data);

        if (rem >= 2 && p[0] == '-' && p[1] == '-')
            return true;

        while (rem > 0 && (p[0] == ' ' || p[0] == '\t')) { ++p; --rem; }
        if (rem < 2 || p[0] != '\r' || p[1] != '\n')
            return false;
        p += 2;
        rem -= 2;

        const char* hdrs_end = findBytes(p, rem, "\r\n\r\n", 4);
        if (hdrs_end == 0) return false;

        MultipartPart part;
        parseHeaders(p, hdrs_end, part);

        const char* body_start = hdrs_end + 4;
        rem = data_len - (body_start - data);

        std::string sep = "\r\n" + db;
        const char* sep_pos = findBytes(body_start, rem, sep.data(), sep.size());
        if (sep_pos == 0) return false;

        part.body.assign(body_start, sep_pos);
        out.push_back(part);

        p = sep_pos + sep.size();
    }
}

std::string MultipartParser::extractBoundary(const std::string& content_type_hdr)
{
    std::string lower = toLower(content_type_hdr);
    std::size_t pos = lower.find("boundary=");
    if (pos == std::string::npos) return "";
    pos += 9;
    if (pos >= content_type_hdr.size()) return "";

    if (content_type_hdr[pos] == '"')
    {
        std::size_t e = content_type_hdr.find('"', pos + 1);
        if (e == std::string::npos) return "";
        return content_type_hdr.substr(pos + 1, e - pos - 1);
    }
    std::size_t e = content_type_hdr.find(';', pos);
    if (e == std::string::npos) e = content_type_hdr.size();
    return content_type_hdr.substr(pos, e - pos);
}
