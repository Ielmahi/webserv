// =============================================================================
//  src/config/ConfigParser.cpp
//  OWNER: [ostouayr]
//
//  Reads an NGINX-style .conf file and produces a Config.
// =============================================================================

#include "Config.hpp"
#include <stdexcept>

Config ConfigParser::parseFromFile(const std::string& path)
{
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
    ConfigParser obj;
    ServerConfig serverConfig;
    std::ifstream inputfile(path.c_str());
    if (!inputfile.is_open())
        throw std::runtime_error("Config Parser::parseFromfile: file is not open");
    std::string newContent = obj.removeComments(inputfile);
    std::vector<std::string> contentSplit = obj.tokenizeContent(newContent);
    size_t i = 0;
    obj.expect(contentSplit[i], "server");
    i++;
    obj.expect(contentSplit[i], "{");
    i++;
    while (i < contentSplit.size() && contentSplit[i] != "}")
    {
        if (i + 2 >= contentSplit.size())
            throw std::runtime_error("Config: incomplete directive");
        if (contentSplit[i] ==  "listen")
        {
            serverConfig.port = atoi(contentSplit[i + 1].c_str());
            if (obj.expect(contentSplit[i + 2], ";"))
                i += 3;
        }
        else if (contentSplit[i] == "root")
        {
            serverConfig.root= contentSplit[i + 1];
            if (obj.expect(contentSplit[i + 2], ";"))
            i += 3;
        }
        else
            throw std::runtime_error("Config: incomplete directive");
    }
    if (i == contentSplit.size())
            throw std::runtime_error("Config: incomplete directive");
        Config cfg;
    cfg.servers.push_back(serverConfig);
    return cfg;
}

bool ConfigParser::expect(std::string content, std::string expected)
{
    if (content != expected)
        throw std::runtime_error("error");
    return (true);
}

std::vector<std::string> ConfigParser::tokenizeContent(std::string newContent)
{
    std::vector<std::string> contentSplit;

    std::string currentWord;
    for (size_t i = 0; i < newContent.size(); i++)
    {
        if (newContent[i] == ' ' || newContent[i] == '\t' || newContent[i] == '\n')
        {
            if (!currentWord.empty())
                contentSplit.push_back(currentWord);
            currentWord.erase();
        }
        else if (newContent[i] == ';' || newContent[i] == '}' || newContent[i] == '{')
        {
            if (!currentWord.empty())
                contentSplit.push_back(currentWord);
            currentWord.erase();
            currentWord += newContent[i];
            contentSplit.push_back(currentWord);
            currentWord.erase();
        }
        else
        {
            currentWord += newContent[i];
        }
    }
    return (contentSplit);
}


std::string ConfigParser::removeComments(std::ifstream& inputfile)
{
    std::string newContent;
    std::string line;
    while(getline(inputfile, line))
    {
        int index = line.find('#');
        if (line.empty() || !index)
            continue;
        newContent += line.substr(0, index);
        newContent += '\n';
    }
    return (newContent);
}
