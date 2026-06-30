#ifndef CONFIG_HPP
#define CONFIG_HPP
#include "Common.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdlib.h>

struct LocationConfig {
    std::string                          path;
    std::string                          root;
    std::vector<std::string>             methods;
    std::string                          index;
    bool                                 autoindex;
    std::string                          redirect;
    int                                  redirect_code;
    std::string                          upload_path;
    std::map<std::string, std::string>   cgi;
    LocationConfig();
    bool allowsMethod(const std::string& m) const;
};

struct ServerConfig {
    std::string                          host;
    int                                  port;
    std::string                          root;
    std::string                          intdex;
    bool                                 autoindex;
    std::vector<std::string>             server_names;
    std::size_t                          client_max_body_size;
    std::map<int, std::string>           error_pages;
    std::vector<LocationConfig>          locations;
    ServerConfig();
    const LocationConfig* matchLocation(const std::string& uri) const;
};

struct Config {
    std::vector<ServerConfig> servers;
    Config();
};

class ConfigParser {
public:
    static Config parseFromFile(const std::string& path);
    static std::string  removeComments(std::ifstream& inputfile);
    static std::vector<std::string> tokenizeContent(std::string newContent);
    static bool expect(std::string content, std::string expected);
    static bool is_number(std::string string);
};

#endif
