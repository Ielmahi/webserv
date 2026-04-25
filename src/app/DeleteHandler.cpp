// =============================================================================
//  src/app/DeleteHandler.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"

Response handleDelete(const std::string& fs_path,
                      const LocationConfig& loc) {
    // TODO [oachbani]:
    //   1. stat(fs_path):
    //        ENOENT -> 404
    //        not a regular file -> 403 (don't delete directories)
    //   2. unlink(fs_path):
    //        success         -> 204 No Content (empty body)
    //        EACCES/EPERM    -> 403
    //        other failure   -> 500
    (void)fs_path; (void)loc;
    return Response();
}
