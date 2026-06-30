#ifndef MULTIPART_PARSER_HPP
#define MULTIPART_PARSER_HPP

#include "Common.hpp"

struct MultipartPart {
    std::map<std::string, std::string>   headers;
    std::string                          name;
    std::string                          filename;
    std::string                          content_type;
    std::vector<char>                    body;
};

class MultipartParser {
public:

    static bool parse(const std::vector<char>& body,
                      const std::string& boundary,
                      std::vector<MultipartPart>& out);

    static std::string extractBoundary(const std::string& content_type_hdr);
};

#endif
