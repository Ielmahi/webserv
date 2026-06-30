#include "SessionStore.hpp"
#include <sstream>

SessionStore::SessionStore() : _sessions(), _counter(0) {}

SessionStore& SessionStore::instance()
{
    static SessionStore store;
    return store;
}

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
        resp.addSetCookie("session_id=" + id + "; Path=/; HttpOnly");
    }
    else
        id = it->second;
    Session& sess = _sessions[id];
    sess.visits   += 1;
    sess.last_seen = std::time(NULL);
    return sess;
}

Response SessionStore::handleDemo(const Request& req)
{
    Response resp;

    if (req.query.find("logout") != std::string::npos)
    {
        std::map<std::string, std::string> cookies = req.getCookies();
        std::map<std::string, std::string>::const_iterator it =
            cookies.find("session_id");
        if (it != cookies.end())
            _sessions.erase(it->second);

        resp.setStatus(200);
        resp.addSetCookie("session_id=; Path=/; Max-Age=0");
        resp.setHeader("Content-Type", "text/html");
        resp.setBodyFromString(
            "<html><body><h1>Logged out</h1>"
            "<p>Session cleared. <a href=\"/session\">Start again</a></p>"
            "</body></html>");
        return resp;
    }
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
