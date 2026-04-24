// =============================================================================
//  src/app/Autoindex.cpp
//  OWNER: [oachbani]
//  PURPOSE: generate an HTML directory listing.  STUB.
// =============================================================================

#include "Handlers.hpp"

Response Handlers::handleAutoindex(const Request& req,
                                   const std::string& fs_path,
                                   const LocationConfig& loc,
                                   const ServerConfig& srv) {
	(void)req;
	(void)fs_path;
	(void)loc;
	// TODO [oachbani]:
	//   1. opendir(fs_path); 404 if it fails.
	//   2. Iterate with readdir() until NULL.  Skip ".".
	//   3. Build an HTML page with:
	//        <h1>Index of {req.path}</h1>
	//        <ul>
	//          <li><a href="..">../</a></li>
	//          <li><a href="name/">name/</a></li>      (if entry is a dir)
	//          <li><a href="name">name</a></li>        (regular file)
	//        </ul>
	//      Use stat() to tell files from dirs.
	//   4. closedir().
	//   5. 200 OK, Content-Type: text/html; charset=utf-8.
	(void)srv;
	Response r;
	r.setStatus(501);
	r.setHeader("Content-Type", "text/plain");
	r.setBodyFromString("Autoindex not yet implemented\n");
	return r;
}
