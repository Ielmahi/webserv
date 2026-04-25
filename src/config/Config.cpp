// =============================================================================
//  src/config/Config.cpp
//  OWNER: [ostouayr]
//
//  Implementations of LocationConfig / ServerConfig / Config defaults
//  and the longest-prefix matchLocation helper.
// =============================================================================

#include "Config.hpp"

// -----------------------------------------------------------------------------
// LocationConfig
// -----------------------------------------------------------------------------
LocationConfig::LocationConfig()
    : path(), root(), methods(), index(), autoindex(false),
      redirect(), upload_path(), cgi() {
    // TODO [ostouayr]: nothing else; defaults set in initializer list.
}

bool LocationConfig::allowsMethod(const std::string& m) const {
    // TODO [ostouayr]: linear scan of `methods` for `m`. Case-sensitive (HTTP methods are uppercase).
    (void)m;
    return false;
}

// -----------------------------------------------------------------------------
// ServerConfig
// -----------------------------------------------------------------------------
ServerConfig::ServerConfig()
    : host(), port(0), server_names(), client_max_body_size(0),
      error_pages(), locations() {
    // TODO [ostouayr]: pick sensible default for client_max_body_size (e.g. 1 MB).
}

const LocationConfig* ServerConfig::matchLocation(const std::string& uri) const {
    // TODO [ostouayr]: longest-prefix-match semantics:
    //   - iterate locations
    //   - keep the candidate whose `path` is the longest prefix of `uri`
    //     among matches
    //   - "" means no match -> return NULL (Router will 404)
    (void)uri;
    return 0;
}

// -----------------------------------------------------------------------------
// Config
// -----------------------------------------------------------------------------
Config::Config() : servers() {}
