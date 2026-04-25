// =============================================================================
//  src/app/Router.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Router.hpp"
#include "Handlers.hpp"
#include "CgiSession.hpp"

Router::Router(const Config& cfg, const ServerConfig& srv)
    : _config(cfg), _server(srv) {
    (void)_config;  // currently unused; remove when needed
}

Response Router::route(const Request& req,
                       Connection& conn,
                       CgiSession*& out_cgi) {
    // TODO [oachbani]:
    //   out_cgi = NULL;
    //   const LocationConfig* loc = _server.matchLocation(req.path);
    //   if (!loc) return buildError(404);
    //
    //   if (!loc->allowsMethod(req.method_str)) return buildError(405);
    //
    //   if (req.body.size() > _server.client_max_body_size)
    //       return buildError(413);
    //
    //   if (!loc->redirect.empty())
    //       return handleRedirect(loc->redirect);
    //
    //   std::string fs_path = resolveUriToPath(req.path, *loc);
    //   if (fs_path.find("..") != std::string::npos) return buildError(403);
    //
    //   // CGI dispatch -- if extension matches a configured CGI:
    //   for (each entry in loc->cgi) {
    //       if (fs_path ends with entry.first) {
    //           out_cgi = new CgiSession(req, fs_path, entry.second,
    //                                    *loc, conn, /* loop */ );
    //           // caller (the connection IFdHandler) starts it and switches
    //           // conn.state to CONN_WAITING_CGI. We return an empty Response;
    //           // the real Response comes from CgiSession::response() later.
    //           return Response();
    //       }
    //   }
    //
    //   switch (req.method) {
    //     case METHOD_GET:    return handleGet   (req, *loc, fs_path);
    //     case METHOD_POST:   return handlePost  (req, *loc, fs_path);
    //     case METHOD_DELETE: return handleDelete(req, *loc, fs_path);
    //     default:            return buildError(501);
    //   }
    (void)req; (void)conn; (void)out_cgi;
    return Response();
}

std::string Router::resolveUriToPath(const std::string& uri,
                                     const LocationConfig& loc) {
    // TODO [oachbani]:
    //   1. strip the matched prefix `loc.path` from `uri`.
    //   2. join with `loc.root`. Make sure exactly one '/' between them.
    //   3. canonicalize: collapse "//" to "/", but DO NOT resolve ".."
    //      (that's a 403; let the caller detect it).
    //   4. example: uri="/images/cat.png", loc.path="/images", loc.root="/var/www/img"
    //              -> "/var/www/img/cat.png"
    (void)uri; (void)loc;
    return "";
}

Response Router::handleGet(const Request& r, const LocationConfig& l,
                           const std::string& fs_path) {
    // TODO [oachbani]:
    //   stat(fs_path):
    //     if missing                    -> 404
    //     if directory:
    //         if l.index non-empty AND fs_path/l.index is a file
    //             -> handleStaticFile(fs_path + "/" + l.index, l)
    //         else if l.autoindex == true
    //             -> handleAutoindex(fs_path, r.path, l)
    //         else -> 403
    //     if regular file               -> handleStaticFile(fs_path, l)
    (void)r; (void)l; (void)fs_path;
    return buildError(404);
}

Response Router::handlePost(const Request& r, const LocationConfig& l,
                            const std::string& fs_path) {
    // TODO [oachbani]:
    //   if l.upload_path is set AND request is multipart/form-data
    //       -> handleUpload(r, l)
    //   else (POST to a non-upload route is 405 in our subject scope)
    //       -> 405
    (void)r; (void)l; (void)fs_path;
    return buildError(405);
}

Response Router::handleDelete(const Request& r, const LocationConfig& l,
                              const std::string& fs_path) {
    // TODO [oachbani]:
    //   delegate to ::handleDelete free function in Handlers.hpp.
    (void)r; (void)l; (void)fs_path;
    return buildError(404);
}

Response Router::buildError(int code) const {
    // TODO [oachbani]:
    //   return ResponseSerializer::buildErrorResponse(code, _server.error_pages);
    (void)code;
    return Response();
}
