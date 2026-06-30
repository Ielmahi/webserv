#ifndef HANDLERS_HPP
#define HANDLERS_HPP

#include "Common.hpp"
#include "Config.hpp"
#include "Request.hpp"
#include "Response.hpp"

Response handleStaticFile(const std::string& fs_path,
                          const LocationConfig& loc);

Response handleUpload(const Request& req,
                      const LocationConfig& loc);

Response handleDelete(const std::string& fs_path,
                      const LocationConfig& loc);

Response handleAutoindex(const std::string& fs_path,
                         const std::string& uri,
                         const LocationConfig& loc);

Response handleRedirect(const std::string& target, int status_code);

#endif
