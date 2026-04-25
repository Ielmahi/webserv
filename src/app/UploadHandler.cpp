// =============================================================================
//  src/app/UploadHandler.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"
#include "MultipartParser.hpp"

Response handleUpload(const Request& req, const LocationConfig& loc) {
    // TODO [oachbani]:
    //   1. Read Content-Type header (req.getHeader("content-type")).
    //   2. boundary = MultipartParser::extractBoundary(content_type);
    //      if boundary empty -> 400.
    //   3. vector<MultipartPart> parts;
    //      if (!MultipartParser::parse(req.body, boundary, parts)) -> 400.
    //   4. For each part where !part.filename.empty():
    //        sanitize filename (strip path components, reject "..").
    //        open/create loc.upload_path + "/" + sanitized_name.
    //        write part.body to it. close.
    //   5. Build a tiny HTML response listing what was uploaded.
    //   6. Response.setStatus(201); set Content-Type: text/html.
    //
    //   IMPORTANT: subject says servers must remain stable -- handle
    //   write() failures (disk full) gracefully and return 500, never crash.
    (void)req; (void)loc;
    return Response();
}
