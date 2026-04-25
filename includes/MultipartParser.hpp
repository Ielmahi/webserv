// =============================================================================
//  includes/MultipartParser.hpp
//  OWNER: [ilelmahi]  -- decodes "multipart/form-data" bodies (file uploads)
//
//  Stateless utility. Given a complete body and the boundary string,
//  returns the list of parts. [oachbani]'s upload handler then writes
//  parts where filename != "" to disk.
// =============================================================================

#ifndef MULTIPART_PARSER_HPP
#define MULTIPART_PARSER_HPP

#include "Common.hpp"

struct MultipartPart {
    std::map<std::string, std::string>   headers;
    std::string                          name;            // form field name
    std::string                          filename;        // "" if not a file
    std::string                          content_type;
    std::vector<char>                    body;
};

class MultipartParser {
public:
    // [ilelmahi]: parse `body` into `out`. false on malformed input.
    static bool parse(const std::vector<char>& body,
                      const std::string& boundary,
                      std::vector<MultipartPart>& out);

    // [ilelmahi]: extract boundary="..." from a Content-Type header value
    //             returns "" if not found.
    static std::string extractBoundary(const std::string& content_type_hdr);
};

#endif // MULTIPART_PARSER_HPP
