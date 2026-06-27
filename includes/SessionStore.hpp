// =============================================================================
//  includes/SessionStore.hpp
//  OWNER: [ilelmahi]  -- cookie-based session management (BONUS)
//
//  A process-wide, single-instance store mapping a session id (carried in the
//  "session_id" cookie) to a small Session record. The whole server is one
//  process / one thread driven by a single poll() loop, so a singleton with no
//  locking is correct here.
//
//  Flow:
//    1. [ilelmahi] RequestParser already stored the "Cookie" header.
//    2. Router (oachbani) calls SessionStore::instance().handleDemo(req) for
//       the virtual "/session" endpoint -- ONE line on his side.
//    3. touch() reads the cookie, finds-or-creates a Session, and (only when a
//       new session is created) appends a "Set-Cookie" to the Response.
//    4. [ilelmahi] ResponseSerializer emits every Response::set_cookies entry.
// =============================================================================

#ifndef SESSION_STORE_HPP
#define SESSION_STORE_HPP

#include "Common.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include <ctime>

struct Session {
    std::string  id;
    int          visits;       // how many requests this session has made
    std::time_t  created;      // first seen
    std::time_t  last_seen;    // most recent request

    Session() : id(), visits(0), created(0), last_seen(0) {}
};

class SessionStore {
public:
    // [ilelmahi]: the one shared instance (created on first use)
    static SessionStore& instance();

    // [ilelmahi]: find-or-create the session named by req's "session_id" cookie.
    //   On a brand-new session, appends a Set-Cookie to `resp`.
    //   Always bumps visits + last_seen. Returns the live Session.
    Session& touch(const Request& req, Response& resp);

    // [ilelmahi]: the demo endpoint behind "/session".
    //   ?logout  -> drop the session and expire the cookie.
    //   else     -> show a tiny HTML page with the visit counter.
    Response handleDemo(const Request& req);

private:
    SessionStore();

    std::string generateId();

    std::map<std::string, Session> _sessions;
    unsigned long                  _counter;   // mixed into new ids

    SessionStore(const SessionStore&);
    SessionStore& operator=(const SessionStore&);
};

#endif // SESSION_STORE_HPP
