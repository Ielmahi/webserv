// =============================================================================
//  includes/Handlers.hpp
//  OWNER: [oachbani]
//  PURPOSE: free-function handlers dispatched by Router.  Each takes a
//           Request + the matched LocationConfig + server config, returns a
//           Response.  Handlers touch the filesystem (read, stat, opendir)
//           but never block on the network.
// =============================================================================

#ifndef HANDLERS_HPP
#define HANDLERS_HPP

#include "Common.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include "Config.hpp"

namespace Handlers {

	// GET on a regular file.
	// [oachbani] TODO: open with open(O_RDONLY), stat for size, read whole
	// file into Response::body, set Content-Type via MimeTypes::fromPath.
	Response handleStaticFile(const Request& req,
	                          const std::string& fs_path,
	                          const ServerConfig& srv);

	// GET on a directory with autoindex on.
	// [oachbani] TODO: opendir/readdir, build an HTML listing page, set
	// Content-Type: text/html.
	Response handleAutoindex(const Request& req,
	                         const std::string& fs_path,
	                         const LocationConfig& loc,
	                         const ServerConfig& srv);

	// POST upload.
	// [oachbani] TODO: if Content-Type is multipart/form-data, call
	// MultipartParser and write each part with a filename to loc.upload_path.
	// Otherwise, if upload is allowed, write the raw body under a
	// generated filename.  Return 201 Created or 4xx.
	Response handleUpload(const Request& req,
	                      const LocationConfig& loc,
	                      const ServerConfig& srv);

	// DELETE.
	// [oachbani] TODO: check the resolved path exists, is inside loc.root,
	// unlink() it, return 204.
	Response handleDelete(const Request& req,
	                      const std::string& fs_path,
	                      const ServerConfig& srv);

	// 301/302 from LocationConfig::redirect.
	// [oachbani] TODO: parse "<code> <url>" from loc.redirect, emit the
	// matching Location: header.
	Response handleRedirect(const LocationConfig& loc);

} // namespace Handlers

#endif // HANDLERS_HPP
