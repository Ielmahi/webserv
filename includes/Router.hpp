// =============================================================================
//  includes/Router.hpp
//  OWNER: [oachbani]  -- the decision-maker; turns a Request into a Response
//
//  Steps inside route():
//    1. matchLocation(uri)              -> 404 if no match
//    2. allowsMethod(req.method_str)    -> 405 if not allowed
//    3. enforce client_max_body_size    -> 413 if exceeded
//    4. if location.redirect != ""      -> 301/302
//    5. resolve URI -> filesystem path  (with traversal guard -> 403)
//    6. if extension matches a CGI map  -> spawn CgiSession (out_cgi)
//    7. dispatch to handler:            handleStaticFile / handleUpload /
//                                       handleDelete    / handleAutoindex
// =============================================================================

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

    // [oachbani]: produces the Response. If the request is a CGI, sets
    //             out_cgi to a newly-allocated CgiSession (caller registers
    //             it with FdRegistry and stores in conn.cgi_session).
    //             Otherwise out_cgi stays NULL.
    Response route(const Request& req,
                   Connection& conn,
                   CgiSession*& out_cgi,
                   EventLoop& loop);

    // [oachbani]: URI -> filesystem path using location.root.
    //             Strips matched prefix, joins with root, normalizes.
    //             Caller must still check for "../" traversal.
    static std::string resolveUriToPath(const std::string& uri,
                                        const LocationConfig& loc);

private:
    const Config&         _config;
    const ServerConfig&   _server;

    // [oachbani]: per-method dispatchers
    Response handleGet   (const Request& r, const LocationConfig& l,
                          const std::string& fs_path);
    Response handlePost  (const Request& r, const LocationConfig& l,
                          const std::string& fs_path);
    Response handleDelete(const Request& r, const LocationConfig& l,
                          const std::string& fs_path);

    // [oachbani]: convenience wrapper around ResponseSerializer::buildErrorResponse
    Response buildError(int code) const;

    Router(const Router&);
    Router& operator=(const Router&);
};

#endif // ROUTER_HPP
