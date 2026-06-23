// =============================================================================
//  includes/Config.hpp
//  OWNER: [ostouayr]  -- defines, parses, and exposes server configuration
//
//  Read by every module. NEVER mutated after ConfigParser::parseFromFile().
//  - LocationConfig: per-route rules (root, methods, autoindex, cgi, ...)
//  - ServerConfig:   per-listen-block (host:port, error_pages, locations)
//  - Config:         a list of ServerConfigs (one per server { } block)
//  - ConfigParser:   reads the .conf file, returns a fully populated Config
// =============================================================================
#ifndef CONFIG_HPP
#define CONFIG_HPP
#include "Common.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdlib.h>
// -----------------------------------------------------------------------------
// LocationConfig  --  one "location <path> { ... }" block
// -----------------------------------------------------------------------------
struct LocationConfig {
    std::string                          path;            // e.g. "/uploads"
    std::string                          root;            // e.g. "/var/www"
    std::vector<std::string>             methods;         // ["GET","POST",...]
    std::string                          index;           // default file
    bool                                 autoindex;       // dir listing on/off
    std::string                          redirect;        // "" or target URL
    int                                  redirect_code;   // 301/302/... for return
    std::string                          upload_path;     // where uploads land
    std::map<std::string, std::string>   cgi;             // ".php" -> "/usr/bin/php-cgi"
    LocationConfig();
    // [ostouayr]: return true if `m` is in `methods`
    bool allowsMethod(const std::string& m) const;
};
// -----------------------------------------------------------------------------
// ServerConfig  --  one "server { ... }" block
// -----------------------------------------------------------------------------
struct ServerConfig {
    std::string                          host;             // "127.0.0.1"
    int                                  port;             // 8080
    std::string                          root;
    std::string                          intdex;
    bool                                 autoindex;
    std::vector<std::string>             server_names;     // host header match
    std::size_t                          client_max_body_size;
    std::map<int, std::string>           error_pages;      // 404 -> "/404.html"
    std::vector<LocationConfig>          locations;
    ServerConfig();
    // [ostouayr]: longest-prefix match against location.path; NULL if none
    const LocationConfig* matchLocation(const std::string& uri) const;
};
// -----------------------------------------------------------------------------
// Config  --  the whole parsed file
// -----------------------------------------------------------------------------
struct Config {
    std::vector<ServerConfig> servers;
    Config();
};
// -----------------------------------------------------------------------------
// ConfigParser  --  parses a config file into a Config
// -----------------------------------------------------------------------------
class ConfigParser {
public:
    // [ostouayr]: throws std::runtime_error on any parse/validation failure
    static Config parseFromFile(const std::string& path);
    static std::string  removeComments(std::ifstream& inputfile);
    static std::vector<std::string> tokenizeContent(std::string newContent);
    static bool expect(std::string content, std::string expected);
    static bool is_number(std::string string);
};

#endif // CONFIG_HPP
