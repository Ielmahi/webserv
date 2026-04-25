// =============================================================================
//  src/app/StaticHandler.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"
#include "MimeTypes.hpp"

Response handleStaticFile(const std::string& fs_path,
                          const LocationConfig& loc) {
    // TODO [oachbani]:
    //   1. open(fs_path, O_RDONLY)
    //        -1 with ENOENT  -> Response 404
    //        -1 with EACCES  -> Response 403
    //   2. fstat to learn size; reject pipes/sockets/dirs (403).
    //   3. read entire file into Response.body (vector<char>).
    //      For huge files you could stream, but the subject doesn't require it.
    //   4. Response.setStatus(200);
    //      Response.setHeader("Content-Type", MimeTypes::fromPath(fs_path));
    //   5. close fd, return.
    //
    //   Subject IV.1: read/write on regular disk files DO NOT need to go
    //   through poll(). So a plain read() is fine here.
    (void)fs_path; (void)loc;
    return Response();
}
