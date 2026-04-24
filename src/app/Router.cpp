// =============================================================================
//  src/app/Router.cpp
//  OWNER: [oachbani]
//  PURPOSE: request -> response decision tree.  STUB.  Skeleton wires up the
//           right decisions in the right order; each branch has a TODO so
//           you can implement them one feature at a time.
// =============================================================================

#include "Router.hpp"
#include "Handlers.hpp"
#include "CgiSession.hpp"
#include "ErrorPages.hpp"

Response Router::route(const Request& req,
                       const ServerConfig& server,
                       CgiSession** out_cgi) {
	if (out_cgi) *out_cgi = 0;

	// 1. pick a LocationConfig (longest-prefix match).
	const LocationConfig* loc = server.matchLocation(req.path);
	if (!loc) {
		return ResponseSerializer::buildErrorResponse(404, server.error_pages);
	}

	// 2. method allowed on this route?
	if (!loc->allowsMethod(req.method_str)) {
		Response r = ResponseSerializer::buildErrorResponse(405, server.error_pages);
		// Per RFC: 405 MUST include Allow.
		std::string allow;
		for (std::size_t i = 0; i < loc->methods.size(); ++i) {
			if (i) allow += ", ";
			allow += loc->methods[i];
		}
		r.setHeader("Allow", allow);
		return r;
	}

	// 3. redirect configured on this location?
	if (!loc->redirect.empty()) {
		return Handlers::handleRedirect(*loc);
	}

	// 4. resolve filesystem path (may return "" if traversal is detected).
	const std::string fs_path = resolvePath(*loc, req.path);
	if (fs_path.empty()) {
		return ResponseSerializer::buildErrorResponse(403, server.error_pages);
	}

	// 5. CGI by extension?
	//    TODO [oachbani]: if `fs_path` ends in any key of loc->cgi, allocate
	//    a new CgiSession(...) using loc->cgi[ext] as interpreter, assign to
	//    *out_cgi, return an empty Response (the real one comes later).
	//    Remember: server takes ownership of the CgiSession via Connection.

	// 6. dispatch by method.
	if (req.method == METHOD_DELETE) {
		return Handlers::handleDelete(req, fs_path, server);
	}
	if (req.method == METHOD_POST) {
		// Upload route? (loc->upload_path non-empty)
		if (!loc->upload_path.empty()) {
			return Handlers::handleUpload(req, *loc, server);
		}
		// POST without an upload target is nonsensical here unless CGI.
		return ResponseSerializer::buildErrorResponse(403, server.error_pages);
	}

	// 7. GET.
	//    TODO [oachbani]: stat(fs_path):
	//      - ENOENT -> 404
	//      - directory?
	//          * if loc->index set and that file exists -> serve it (static)
	//          * else if loc->autoindex -> handleAutoindex
	//          * else -> 403
	//      - regular file -> handleStaticFile
	return Handlers::handleStaticFile(req, fs_path, server);
}

std::string Router::resolvePath(const LocationConfig& loc,
                                const std::string& uri_path) {
	// TODO [oachbani]:
	//   1. Strip `loc.path` prefix from `uri_path`.
	//      loc.path "/images", uri "/images/cat.png" -> suffix "/cat.png"
	//      (special case: loc.path "/" -> suffix = uri_path verbatim)
	//   2. Build candidate = loc.root + suffix.
	//   3. Traversal guard: reject if any path component is ".." OR if the
	//      candidate resolves (realpath-style normalization) outside loc.root.
	//      We cannot call realpath on files that don't exist yet (uploads),
	//      so do this logically on the string: split on '/', stack-reduce
	//      "..", then make sure the result still starts with loc.root.
	//   4. Return candidate on success, "" on refusal.
	(void)loc;
	(void)uri_path;
	return "";
}
