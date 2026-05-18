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
    std::ifstream inputfile(path.c_str());
    if (!inputfile.is_open())
        throw std::runtime_error("Config Parser::parseFromfile: file is not open");
    std::string newContent = removeComments(inputfile);
    std::vector<std::string> contentSplit = tokenizeContent(newContent);
    size_t i = 0;
    Config cfg;

    while (i < contentSplit.size())
    {
        ServerConfig serverConfig;

        expect(contentSplit[i], "server");
        i++;

        expect(contentSplit[i], "{");
        i++;

        while (i < contentSplit.size() && contentSplit[i] != "}")
        {
            if (i + 2 >= contentSplit.size())
                throw std::runtime_error("config: incomplete directive");

            if (contentSplit[i] == "listen")
            {
                if (!is_number(contentSplit[i + 1].c_str()))
                     throw std::runtime_error("config: invalid port");
                serverConfig.port = atoi(contentSplit[i + 1].c_str());
                expect(contentSplit[i + 2], ";");
                i += 3;
            }
            else if (contentSplit[i] == "root")
            {
                serverConfig.locationcfg.root = contentSplit[i + 1];
                expect(contentSplit[i + 2], ";");
                i += 3;
            }
            else if (contentSplit[i] == "index")
            {
                serverConfig.locationcfg.index = contentSplit[i + 1];
                expect(contentSplit[i + 2], ";");
                i += 3;
            }
            else if (contentSplit[i] == "client_max_body_size")
            {
                if (!is_number(contentSplit[i + 1].c_str()))
                    throw std::runtime_error("config: client max body size must be a number");
                serverConfig.client_max_body_size = atoi(contentSplit[i + 1].c_str());
                expect(contentSplit[i + 2], ";");
                i += 3;
            }
            else if (contentSplit[i] == "error_page")
            {
                if (!is_number(contentSplit[i + 1].c_str()))
                    throw std::runtime_error("config: statuc code should be number");
                int number = atoi(contentSplit[i + 1].c_str());
                if (number < 400 || number > 599)
                    throw std::runtime_error("config: invalid status code");
                serverConfig.error_pages[number] = contentSplit[i + 2];
                expect(contentSplit[i + 3], ";");
                i += 4;
            }
            else
                throw std::runtime_error("config: unknown directive");
        }

        if (i == contentSplit.size())
            throw std::runtime_error("config: missing }");

        expect(contentSplit[i], "}");
        if (serverConfig.port <=  0 || serverConfig.port > 65535)
            throw std::runtime_error("config: invalid port");
        i++;

        cfg.servers.push_back(serverConfig);
    }

    return cfg;
}

bool ConfigParser::is_number(std::string string)
{
    for (int i = 0; string[i]; i++)
        if (!isdigit(string[i]))
            return (false);
    return (true);
}

bool ConfigParser::expect(std::string content, std::string expected)
{
    if (content != expected)
        throw std::runtime_error("config: missing " + expected);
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
