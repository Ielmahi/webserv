// =============================================================================
//  src/config/Config.cpp
//  OWNER: [ostouayr]
//  PURPOSE: struct constructors + matchLocation() longest-prefix lookup +
//           allowsMethod() helper.  No parsing here — see ConfigParser.cpp.
// =============================================================================

#include "Config.hpp"

// ---- LocationConfig --------------------------------------------------------

LocationConfig::LocationConfig()
	: path()
	, root()
	, methods()
	, index()
	, autoindex(false)
	, redirect()
	, upload_path()
	, cgi()
{}

bool LocationConfig::allowsMethod(const std::string& method) const {
	for (std::size_t i = 0; i < methods.size(); ++i) {
		if (methods[i] == method) return true;
	}
	return false;
}

// ---- ServerConfig ----------------------------------------------------------

ServerConfig::ServerConfig()
	: host("0.0.0.0")
	, port(80)
	, server_names()
	, client_max_body_size(0)
	, error_pages()
	, locations()
{}

// Longest-prefix match over location paths.  A location "/" always matches;
// more specific ones (/images, /api/v1) win.
const LocationConfig* ServerConfig::matchLocation(const std::string& uri_path) const {
	const LocationConfig* best = 0;
	std::size_t best_len = 0;

	for (std::size_t i = 0; i < locations.size(); ++i) {
		const LocationConfig& loc = locations[i];
		const std::string& p = loc.path;
		if (p.empty()) continue;

		// `uri_path` must start with `p`, and the character right after `p`
		// must be either end-of-string or '/'.  This stops "/imagesfoo" from
		// matching location "/images".
		if (uri_path.compare(0, p.size(), p) == 0) {
			if (p.size() == uri_path.size() || p == "/" || uri_path[p.size()] == '/') {
				if (p.size() >= best_len) {
					best     = &loc;
					best_len = p.size();
				}
			}
		}
	}
	return best;
}
