// =============================================================================
//  includes/Common.hpp
//  OWNER: [all 3]  -- shared contract, edits require team agreement
//
//  Shared enums and forward declarations used across the three modules.
//  Keep this file tiny. It must NOT include heavy headers.
// =============================================================================

#ifndef COMMON_HPP
#define COMMON_HPP

#include <string>
#include <vector>
#include <map>
#include <cstddef>

// ---- Forward declarations (avoid transitive includes) -----------------------
struct LocationConfig;
struct ServerConfig;
struct Config;
struct Request;
struct Response;
struct Connection;
class  FdRegistry;
class  RequestParser;
class  Router;
class  CgiSession;
class  IFdHandler;

// ---- Connection lifecycle states (owned by [ostouayr]) ----------------------
enum ConnState {
    CONN_READING_REQUEST,
    CONN_WRITING_RESPONSE,
    CONN_WAITING_CGI,
    CONN_CLOSING
};

// ---- Parser return codes (owned by [ilelmahi]) ------------------------------
enum ParseResult {
    PARSE_INCOMPLETE,
    PARSE_COMPLETE,
    PARSE_ERROR
};

// ---- Supported HTTP methods (owned by [ilelmahi]) ---------------------------
enum HttpMethod {
    METHOD_GET,
    METHOD_POST,
    METHOD_DELETE,
    METHOD_UNKNOWN
};

#endif // COMMON_HPP
