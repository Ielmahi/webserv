// =============================================================================
//  src/config/ConfigParser.cpp
//  OWNER: [ostouayr]
//
//  Reads an NGINX-style .conf file and produces a Config.
// =============================================================================

#include "Config.hpp"
#include <stdexcept>

Config ConfigParser::parseFromFile(const std::string& path) {
    // TODO [ostouayr]: full parser. Recommended steps:
    //   1. Open `path` with std::ifstream. Throw on failure.
    //   2. Read entire file to a string. Strip "# ..." comments.
    //   3. Tokenize into (token, line_no) pairs (split on whitespace,
    //      treat '{' '}' ';' as separate tokens).
    //   4. Recursive-descent:
    //        parseFile()  -> repeats parseServerBlock()
    //        parseServerBlock()  expects "server" "{" ... "}"
    //          inside: directives like "listen 127.0.0.1:8080;"
    //                  "server_name foo.com bar.com;"
    //                  "client_max_body_size 1m;"
    //                  "error_page 404 /404.html;"
    //                  parseLocationBlock() on "location <path> {"
    //        parseLocationBlock()  fills a LocationConfig
    //          directives: "root ...;", "index ...;", "autoindex on|off;"
    //                       "methods GET POST DELETE;", "return 301 ...;"
    //                       "upload_path ...;", "cgi .php /usr/bin/php-cgi;"
    //   5. Validate: every server has at least listen, every location.path
    //      starts with "/", port in [1,65535], etc.
    //   6. Throw std::runtime_error("config: <line N>: <msg>") on any error.
    (void)path;
    throw std::runtime_error("ConfigParser::parseFromFile: not implemented");
}
