#ifndef ROUTER_HPP
#define ROUTER_HPP

#include "Common.hpp"
#include "Config.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include "EventLoop.hpp"

class Router {
public:
    Router(const Config& cfg, const ServerConfig& srv);

    Response route(const Request& req,
                   Connection& conn,
                   CgiSession*& out_cgi,
                   EventLoop& loop);

    static std::string resolveUriToPath(const std::string& uri,
                                        const LocationConfig& loc);

private:
    const Config&         _config;
    const ServerConfig&   _server;

    Response handleGet   (const Request& r, const LocationConfig& l,
                          const std::string& fs_path);
    Response handlePost  (const Request& r, const LocationConfig& l,
                          const std::string& fs_path);
    Response handleDelete(const Request& r, const LocationConfig& l,
                          const std::string& fs_path);

    Response buildError(int code) const;

    Router(const Router&);
    Router& operator=(const Router&);
};

#endif
