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
                serverConfig.root = contentSplit[i + 1];
                expect(contentSplit[i + 2], ";");
                i += 3;
            }
            else if (contentSplit[i] == "index")
            {
                serverConfig.intdex = contentSplit[i + 1];
                expect(contentSplit[i + 2], ";");
                i += 3;
            }
            else if (contentSplit[i] == "client_max_body_size")
            {
                if (!is_number(contentSplit[i + 1].c_str()))
                    throw std::runtime_error("config: client max body size must be a number");
                serverConfig.client_max_body_size = atoi(contentSplit[i + 1].c_str());
                std::cout << "client_max_body_size: " << serverConfig.client_max_body_size << std::endl;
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
            else if (contentSplit[i] == "location")
            {
                LocationConfig location;
                location.path = contentSplit[i + 1];
                if (location.path.empty() || location.path[0] != '/')
                    throw std::runtime_error("config: location path must start with /");
                expect(contentSplit[i + 2], "{");
                i += 3;
                while (i < contentSplit.size() &&  contentSplit[i] != "}")
                {
                    if (contentSplit[i] == "root")
                    {
                        location.root = contentSplit[i + 1];
                        expect(contentSplit[i + 2], ";");
                        i += 3;
                    }
                    else if (contentSplit[i] == "index")
                    {
                        location.index = contentSplit[i + 1];
                        expect(contentSplit[i + 2], ";");
                        i += 3;
                    }
                    else if (contentSplit[i] == "methods")
                    {
                        i++;
                        if (i >= contentSplit.size() || contentSplit[i] == ";")
                            throw std::runtime_error("config: methods cannot be empty");

                        while (i < contentSplit.size() && contentSplit[i] != ";")
                        {
                            if (contentSplit[i] != "GET"
                                && contentSplit[i] != "POST"
                                && contentSplit[i] != "DELETE")
                                throw std::runtime_error("config: invalid method");

                            location.methods.push_back(contentSplit[i]);
                            i++;
                        }
                        if (i == contentSplit.size())
                            throw std::runtime_error("config: missing ; after methods");

                        expect(contentSplit[i], ";");
                        i++;
                    }
                    else if (contentSplit[i] == "autoindex")
                    {
                        i++;
                        if (contentSplit[i] == "on")
                        location.autoindex = true;
                        else if (contentSplit[i] == "off")
                        location.autoindex = false;
                        else
                        throw std::runtime_error("config: unknown directive");
                        expect(contentSplit[i + 1], ";");
                        i += 2;
                    }
                    else if (contentSplit[i] == "cgi")
                    {
                        i++;
                        if (i >= contentSplit.size() || contentSplit[i] == ";")
                            throw std::runtime_error("config: cgi cannot be empty");
                        if (contentSplit[i][0] != '.')
                            throw std::runtime_error("config: cgi extension must start with .");
                        if (i + 1 >= contentSplit.size() || contentSplit[i + 1] == ";")
                            throw std::runtime_error("config: cgi icomplete");
                        location.cgi[contentSplit[i]] = contentSplit[i + 1];
                        i += 2;
                        expect(contentSplit[i], ";");
                        i++;
                    }
                    else if (contentSplit[i] == "upload_path")
                    {
                        i++;
                        if (i >= contentSplit.size() || contentSplit[i] == ";")
                            throw std::runtime_error("config: upload_path cannot be empty");
                        location.upload_path = contentSplit[i];
                        i++;
                        expect(contentSplit[i], ";");
                        i++;
                    }
                    else if (contentSplit[i] == "return")
                    {
                        i++;
                        if (i >= contentSplit.size() || contentSplit[i] == ";")
                            throw std::runtime_error("config: upload_path cannot be empty");
                        if (!is_number(contentSplit[i]))
                            throw std::runtime_error("config: redirect status code must be a number");
                        location.redirect_code = atoi(contentSplit[i].c_str());
                        i++;
                        location.redirect = contentSplit[i];
                        i++;
                        expect(contentSplit[i], ";");
                        i++;

                    }
                    else
                        throw std::runtime_error("config: unknown directive");
                }
                        if (i == contentSplit.size())
                            throw std::runtime_error("config: missing }");
                        expect(contentSplit[i], "}");
                        i++;
                        serverConfig.locations.push_back(location);
                    }
            else if (contentSplit[i] == "autoindex")
            {
                if (contentSplit[i + 1] == "on")
                    serverConfig.autoindex = true;
                else if (contentSplit[i + 1] == "off")
                    serverConfig.autoindex = false;
                else
                    throw std::runtime_error("config: unknown directive");
                expect(contentSplit[i + 2], ";");
                i += 3;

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
