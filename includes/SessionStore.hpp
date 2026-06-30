#ifndef SESSION_STORE_HPP
#define SESSION_STORE_HPP

#include "Common.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include <ctime>

struct Session {
    std::string  id;
    int          visits;
    std::time_t  created;
    std::time_t  last_seen;

    Session() : id(), visits(0), created(0), last_seen(0) {}
};

class SessionStore {
public:

    static SessionStore& instance();

    Session& touch(const Request& req, Response& resp);

    Response handleDemo(const Request& req);

private:
    SessionStore();

    std::string generateId();

    std::map<std::string, Session> _sessions;
    unsigned long                  _counter;

    SessionStore(const SessionStore&);
    SessionStore& operator=(const SessionStore&);
};

#endif
