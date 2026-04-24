// =============================================================================
//  src/app/StaticHandler.cpp
//  OWNER: [oachbani]
//  PURPOSE: GET a regular file from disk.  STUB.
// =============================================================================

#include "Handlers.hpp"
#include "MimeTypes.hpp"

Response Handlers::handleStaticFile(const Request& req,
                                    const std::string& fs_path,
                                    const ServerConfig& srv) {
	(void)req;
	(void)fs_path;
	// TODO [oachbani]:
	//   1. Open fs_path with open(O_RDONLY).  If it fails, return
	//      ResponseSerializer::buildErrorResponse(404, srv.error_pages).
	//   2. fstat / lseek SEEK_END to get file size.
	//   3. read() the full contents into Response::body.  Regular files are
	//      exempt from the poll() rule (see subject IV.1), so a simple
	//      blocking read is allowed.
	//   4. close().
	//   5. Set Content-Type via MimeTypes::fromPath(fs_path).
	//   6. status = 200.
	(void)srv;
	Response r;
	r.setStatus(501);
	r.setHeader("Content-Type", "text/plain");
	r.setBodyFromString("StaticHandler not yet implemented\n");
	return r;
}
