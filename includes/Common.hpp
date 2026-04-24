// =============================================================================
//  includes/Common.hpp
//  OWNER: [all 3]  --  shared across every module, edit with peer review
//  PURPOSE: common enums, typedefs, and forward declarations used by the
//           whole project.  Keep this file small; anything module-specific
//           belongs in its own header.
// =============================================================================

#ifndef COMMON_HPP
#define COMMON_HPP

#include <string>
#include <vector>
#include <map>
#include <cstddef>

// Forward declarations used by the shared headers.
struct Config;
struct ServerConfig;
struct LocationConfig;
struct Request;
struct Response;
class  Connection;
class  FdRegistry;
class  EventLoop;
class  RequestParser;
class  CgiSession;

// ---------- HTTP methods we support ------------------------------------------
// [ilelmahi] uses this enum after parsing the request line; [oachbani] reads it
// to check allowed methods and dispatch handlers.
enum HttpMethod {
	METHOD_UNKNOWN = 0,
	METHOD_GET,
	METHOD_POST,
	METHOD_DELETE
};

// ---------- connection state machine ----------------------------------------
// [ostouayr] owns the transitions; [ilelmahi] and [oachbani] only read the
// current state from Connection.
enum ConnState {
	CS_READING_REQUEST = 0, // receiving request bytes, feeding RequestParser
	CS_ROUTING,             // parser is done, Router is about to produce Response
	CS_CGI_RUNNING,         // Router attached a CgiSession, waiting for its output
	CS_WRITING_RESPONSE,    // serialized Response sits in send_buf, draining via send()
	CS_CLOSING              // response fully sent (or fatal error), drop the client
};

// ---------- RequestParser result --------------------------------------------
// [ilelmahi] returns one of these from feedBytes().  [ostouayr] uses it to
// decide whether to keep reading or to hand off to the Router.
enum ParseResult {
	PR_INCOMPLETE = 0, // parser needs more bytes
	PR_COMPLETE,       // Request object is fully populated
	PR_ERROR           // malformed input, close with 400
};

#endif // COMMON_HPP
