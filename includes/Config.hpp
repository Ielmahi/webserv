// =============================================================================
//  includes/Config.hpp
//  OWNER: [ostouayr]   (consumed read-only by [ilelmahi] and [oachbani])
//  PURPOSE: in-memory representation of the .conf file.  After
//           ConfigParser::parseFromFile() returns, nobody mutates these
//           structs: they are read-only for the rest of the program's life.
//
//  DEPENDENCY CONTRACT:
//      - [ostouayr]  builds Config and exposes it to EventLoop
//      - [oachbani]  reads ServerConfig/LocationConfig to route requests
//      - [ilelmahi]  reads client_max_body_size, error_pages, nothing else
// =============================================================================

#ifndef CONFIG_HPP
#define CONFIG_HPP

#include "Common.hpp"

// -------------------------------------------------------------------
// One "location" block (per-route rules).
// -------------------------------------------------------------------
struct LocationConfig {
	std::string                         path;              // e.g. "/images"
	std::string                         root;              // filesystem root mapped to `path`
	std::vector<std::string>            methods;           // allowed: GET/POST/DELETE
	std::string                         index;             // default file when path is a dir
	bool                                autoindex;         // directory listing on/off
	std::string                         redirect;          // empty, or "301 https://..." / "302 /foo"
	std::string                         upload_path;       // empty = uploads disabled
	std::map<std::string, std::string>  cgi;               // ".php" -> "/usr/bin/php-cgi"

	LocationConfig();

	// [oachbani] method check: does this location accept the given HTTP verb?
	bool allowsMethod(const std::string& method) const;
};

// -------------------------------------------------------------------
// One "server" block.  A single webserv process can host several of these.
// -------------------------------------------------------------------
struct ServerConfig {
	std::string                         host;              // "127.0.0.1" or "0.0.0.0"
	int                                 port;              // 8080, 80, ...
	std::vector<std::string>            server_names;      // for Host-header matching (optional)
	std::size_t                         client_max_body_size; // 0 == unlimited
	std::map<int, std::string>          error_pages;       // 404 -> "/errors/404.html"
	std::vector<LocationConfig>         locations;         // routes, scanned longest-prefix first

	ServerConfig();

	// [oachbani] longest-prefix-match: returns NULL if no location matches.
	//   "/images/cat.png" -> the location with path="/images" if present,
	//                        else "/" if configured, else NULL.
	const LocationConfig* matchLocation(const std::string& uri_path) const;
};

// -------------------------------------------------------------------
// Top-level config: a list of servers.
// -------------------------------------------------------------------
struct Config {
	std::vector<ServerConfig> servers;
};

// -------------------------------------------------------------------
// Parser entry-point.  Owned by [ostouayr].
// -------------------------------------------------------------------
class ConfigParser {
public:
	// Reads `path`, produces a populated Config.
	// Throws std::runtime_error on any syntax or semantic error.
	// (main.cpp is the only place allowed to catch this; everywhere else we
	//  assume a valid config.)
	static Config parseFromFile(const std::string& path);
};

#endif // CONFIG_HPP
