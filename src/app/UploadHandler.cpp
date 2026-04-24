// =============================================================================
//  src/app/UploadHandler.cpp
//  OWNER: [oachbani]
//  PURPOSE: POST upload under loc.upload_path.  STUB.
// =============================================================================

#include "Handlers.hpp"
#include "MultipartParser.hpp"

Response Handlers::handleUpload(const Request& req,
                                const LocationConfig& loc,
                                const ServerConfig& srv) {
	(void)req;
	(void)loc;
	// TODO [oachbani]:
	//   1. Enforce srv.client_max_body_size: if body exceeds -> 413.
	//   2. Look at Content-Type:
	//        - starts with "multipart/form-data":
	//            boundary = MultipartParser::extractBoundary(ct)
	//            parts    = MultipartParser::parse(body, boundary)
	//            for each part with a non-empty filename:
	//                sanitize filename (strip any '/', '\', '..')
	//                write to loc.upload_path + "/" + safe_filename
	//        - other / absent:
	//            generate a unique filename (timestamp + counter),
	//            write the raw body there.
	//   3. On success, return 201 Created with a short text body listing
	//      the stored filenames; on any write error, 500.
	(void)srv;
	Response r;
	r.setStatus(501);
	r.setHeader("Content-Type", "text/plain");
	r.setBodyFromString("UploadHandler not yet implemented\n");
	return r;
}
