// =============================================================================
//  src/config/ConfigParser.cpp
//  OWNER: [ostouayr]
//  PURPOSE: read a .conf file and produce a Config.
//
//  STATUS: STUB.  Currently ignores the file contents and returns a
//          hardcoded single-server config good enough to run M1 (echo) and
//          M2 (hello HTTP).  The real parser is ostouayr's first big task.
//
//  TODO [ostouayr]: implement a real parser.  Suggested grammar (NGINX-like):
//
//      server {
//          listen 127.0.0.1:8080;
//          server_name example.com;
//          client_max_body_size 10M;
//          error_page 404 /errors/404.html;
//          error_page 500 502 503 504 /errors/500.html;
//
//          location / {
//              root www/html;
//              index index.html;
//              methods GET POST DELETE;
//              autoindex off;
//          }
//
//          location /upload {
//              root www/uploads;
//              methods POST;
//              upload_path www/uploads;
//              client_max_body_size 50M;
//          }
//
//          location /cgi-bin {
//              root www/cgi-bin;
//              methods GET POST;
//              cgi .php /usr/bin/php-cgi;
//              cgi .py  /usr/bin/python3;
//          }
//
//          location /old {
//              return 301 https://example.com/new;
//          }
//      }
//
//  Tokenize into {identifier, string, '{', '}', ';'}, then recursive descent.
//  Validate at the end (ports 1-65535, at least one location, every
//  error_page file is readable on disk, etc.).  Throw std::runtime_error
//  with a descriptive message on any failure; main.cpp catches it.
// =============================================================================

#include "Config.hpp"

#include <fstream>
#include <stdexcept>

Config ConfigParser::parseFromFile(const std::string& path) {
	// Sanity check: path must at least exist so the user gets a clear error.
	std::ifstream in(path.c_str());
	if (!in.good()) {
		throw std::runtime_error("cannot open config file: " + path);
	}

	// ---- HARDCODED CONFIG (replace in ostouayr's real parser) ------------
	Config cfg;

	ServerConfig srv;
	srv.host                 = "127.0.0.1";
	srv.port                 = 8080;
	srv.client_max_body_size = 1024 * 1024; // 1 MiB

	LocationConfig root;
	root.path      = "/";
	root.root      = "www/html";
	root.index     = "index.html";
	root.autoindex = false;
	root.methods.push_back("GET");
	root.methods.push_back("POST");
	root.methods.push_back("DELETE");

	srv.locations.push_back(root);
	cfg.servers.push_back(srv);

	return cfg;
}
