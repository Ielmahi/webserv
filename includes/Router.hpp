// =============================================================================
//  includes/Router.hpp
//  OWNER: [oachbani]
//  PURPOSE: turns (Request, ServerConfig) into a Response.  This is the
//           entry-point into the application layer.  After ilelmahi's parser
//           returns PR_COMPLETE, ostouayr calls Router::route().
// =============================================================================

#ifndef ROUTER_HPP
#define ROUTER_HPP

#include "Common.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include "Config.hpp"

class Router {
public:
	// Decide what to do with `req`:
	//   1. matchLocation() -> pick a LocationConfig (404 if none)
	//   2. method check (405 if not allowed)
	//   3. redirect? -> 301/302
	//   4. CGI extension match? -> allocate *out_cgi, return empty Response
	//      (the Response will be produced later when the CGI exits).
	//   5. upload path + POST -> UploadHandler
	//   6. DELETE -> DeleteHandler
	//   7. GET on a directory: index file, else autoindex if enabled, else 403
	//   8. GET on a file -> StaticHandler
	//
	// If a CgiSession is started, ownership is transferred to the caller
	// (Connection takes it, registers its fds with FdRegistry, later deletes).
	//
	// [oachbani] TODO: implement the decision tree above.
	static Response route(const Request& req,
	                      const ServerConfig& server,
	                      CgiSession** out_cgi);

	// URI-to-filesystem-path resolution with traversal guard.
	// Given matched location "/images" root "/var/www/img" and URI
	// "/images/cat.png", returns "/var/www/img/cat.png".  Refuses any path
	// that, after resolution, escapes `root` (i.e. contains "..").
	// Returns "" on refusal.
	static std::string resolvePath(const LocationConfig& loc,
	                               const std::string& uri_path);
};

#endif // ROUTER_HPP
