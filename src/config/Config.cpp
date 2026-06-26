#include "Config.hpp"

LocationConfig::LocationConfig()
    : path(), root(), methods(), index(), autoindex(false),
      redirect(), redirect_code(302), upload_path(), cgi()
{

}

bool LocationConfig::allowsMethod(const std::string& m) const
{

    for (std::size_t i = 0; i < methods.size(); ++i)
        if (methods[i] == m)
            return true;
    return false;
}

ServerConfig::ServerConfig()
    : host(), port(0), server_names(), client_max_body_size(0),
      error_pages(), locations()
{

}

const LocationConfig* ServerConfig::matchLocation(const std::string& uri) const
{

    const LocationConfig* best = 0;
    std::size_t best_len = 0;
    for (std::size_t i = 0; i < locations.size(); ++i)
    {
        const std::string& p = locations[i].path;
        if (p.empty()) continue;
        if (uri.size() < p.size()) continue;
        if (uri.compare(0, p.size(), p) != 0) continue;
        if (best == 0 || p.size() > best_len)
        {
            best = &locations[i];
            best_len = p.size();
        }
    }
    return best;
}

Config::Config() : servers()
{

}
