// =============================================================================
//  src/http/SessionStore.cpp
//  OWNER: [ilelmahi]  -- cookie-based session management (BONUS)
// =============================================================================

#include "SessionStore.hpp"
#include <sstream>

SessionStore::SessionStore() : _sessions(), _counter(0) {}

SessionStore& SessionStore::instance()
{
    static SessionStore store;   // C++98: constructed on first call, lives forever
    return store;
}

// Not cryptographically strong -- the bonus only asks for "simple examples".
// Uniqueness comes from a monotonic counter mixed with the clock.
std::string SessionStore::generateId()
{
    std::string id;
    do {
        unsigned long t   = static_cast<unsigned long>(std::time(NULL));
        unsigned long c   = ++_counter;
        unsigned long mix = (t * 1000003UL) ^ (c * 2654435761UL) ^ (c << 16);

        std::ostringstream oss;
        oss << std::hex << t << c << mix;
        id = oss.str();
    } while (_sessions.find(id) != _sessions.end());
    return id;
}

Session& SessionStore::touch(const Request& req, Response& resp)
{
    std::map<std::string, std::string> cookies = req.getCookies();
    std::map<std::string, std::string>::const_iterator it =
        cookies.find("session_id");

    bool need_new = (it == cookies.end())
                 || (_sessions.find(it->second) == _sessions.end());

    std::string id;
    if (need_new)
    {
        id = generateId();
        Session s;
        s.id      = id;
        s.created = std::time(NULL);
        _sessions[id] = s;
        // Only set the cookie when the session is brand new, so a returning
        // client (who already sent it) does NOT get it re-issued -- that is how
        // you can SEE the server recognised them.
        resp.addSetCookie("session_id=" + id + "; Path=/; HttpOnly");
    }
    else
    {
        id = it->second;
    }

    Session& sess = _sessions[id];
    sess.visits   += 1;
    sess.last_seen = std::time(NULL);
    return sess;
}

Response SessionStore::handleDemo(const Request& req)
{
    Response resp;

    // ---- logout: forget the session and expire the cookie ------------------
    if (req.query.find("logout") != std::string::npos)
    {
        std::map<std::string, std::string> cookies = req.getCookies();
        std::map<std::string, std::string>::const_iterator it =
            cookies.find("session_id");
        if (it != cookies.end())
            _sessions.erase(it->second);

        resp.setStatus(200);
        resp.addSetCookie("session_id=; Path=/; Max-Age=0");   // tell browser to drop it
        resp.setHeader("Content-Type", "text/html");
        resp.setBodyFromString(
            "<html><body><h1>Logged out</h1>"
            "<p>Session cleared. <a href=\"/session\">Start again</a></p>"
            "</body></html>");
        return resp;
    }

    // ---- normal visit: find-or-create + count ------------------------------
    Session& s = touch(req, resp);

    std::ostringstream visits_str;
    visits_str << s.visits;

    std::ostringstream body;
    body << "<html><body>"
         << "<h1>Session demo</h1>"
         << "<p>session_id = <code>" << s.id << "</code></p>"
         << "<p>This session has made <b>" << s.visits << "</b> request(s).</p>"
         << "<p>Refresh to increment, or <a href=\"/session?logout=1\">log out</a>.</p>"
         << "</body></html>";

    resp.setStatus(200);
    resp.setHeader("Content-Type", "text/html");
    resp.setHeader("X-Session-Visits", visits_str.str());
    resp.setBodyFromString(body.str());
    return resp;
}
