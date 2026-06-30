#ifndef COMMON_HPP
#define COMMON_HPP

#include <string>
#include <vector>
#include <map>
#include <cstddef>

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

enum ConnState {
    CONN_READING_REQUEST,
    CONN_WRITING_RESPONSE,
    CONN_WAITING_CGI,
    CONN_CLOSING
};

enum ParseResult {
    PARSE_INCOMPLETE,
    PARSE_COMPLETE,
    PARSE_ERROR
};

enum HttpMethod {
    METHOD_GET,
    METHOD_POST,
    METHOD_DELETE,
    METHOD_UNKNOWN
};

#endif
