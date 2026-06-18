// =============================================================================
//  includes/Handlers.hpp
//  OWNER: [oachbani]  -- per-feature handler functions, called by Router
//
//  Free functions (not a class) so each can live in its own .cpp.
// =============================================================================

#ifndef HANDLERS_HPP
#define HANDLERS_HPP

#include "Common.hpp"
#include "Config.hpp"
#include "Request.hpp"
#include "Response.hpp"

// [oachbani]: open + read file at fs_path, set MIME via MimeTypes::fromPath.
//             404 if missing, 403 if no read permission.
Response handleStaticFile(const std::string& fs_path,
                          const LocationConfig& loc);

// [oachbani]: parse multipart body, write each file to loc.upload_path.
//             201 on success.
Response handleUpload(const Request& req,
                      const LocationConfig& loc);

// [oachbani]: unlink fs_path. 204 on success, 404 if missing, 403 if not allowed.
Response handleDelete(const std::string& fs_path,
                      const LocationConfig& loc);

// [oachbani]: build an HTML page listing entries in fs_path (autoindex).
//             Triggered when the URI maps to a directory and loc.autoindex is true.
Response handleAutoindex(const std::string& fs_path,
                         const std::string& uri,
                         const LocationConfig& loc);

// [oachbani]: redirect with Location: <target>
Response handleRedirect(const std::string& target, int status_code);

#endif // HANDLERS_HPP
