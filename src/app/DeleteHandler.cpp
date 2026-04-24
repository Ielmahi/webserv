// =============================================================================
//  src/app/DeleteHandler.cpp
//  OWNER: [oachbani]
//  PURPOSE: DELETE a file under the resolved path.  STUB.
// =============================================================================

#include "Handlers.hpp"

Response Handlers::handleDelete(const Request& req,
                                const std::string& fs_path,
                                const ServerConfig& srv) {
	(void)req;
	(void)fs_path;
	// TODO [oachbani]:
	//   1. stat(fs_path):
	//        - ENOENT         -> 404
	//        - is directory   -> 409 Conflict (or 403)
	//   2. access(fs_path, W_OK):
	//        - no             -> 403
	//   3. unlink(fs_path):
	//        - failure        -> 500
	//   4. 204 No Content on success (empty body, no Content-Type).
	(void)srv;
	Response r;
	r.setStatus(501);
	r.setHeader("Content-Type", "text/plain");
	r.setBodyFromString("DeleteHandler not yet implemented\n");
	return r;
}
