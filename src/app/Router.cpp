// =============================================================================
//  src/app/Router.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Router.hpp"
#include "Handlers.hpp"
#include "CgiSession.hpp"
#include "SessionStore.hpp"   // [ilelmahi] session bonus
#include <sys/stat.h>

bool hasParentDirectorySegment(const std::string &path)
{
    std::string::size_type start = 0;

    while (start <= path.length())
    {
        std::string::size_type slash = path.find('/', start);
        std::string segment = path.substr(start, slash - start);
        if (segment == "..")
            return true;
        if (slash == std::string::npos)
            break;
        start = slash + 1;
    }
    return false;
}


Router::Router(const Config &cfg, const ServerConfig &srv)
    : _config(cfg), _server(srv)
{
    (void)_config;
}

Response Router::route(const Request &req,
                       Connection &conn,
                       CgiSession *&out_cgi,
                       EventLoop &loop)
{
    out_cgi = NULL;

    // --- [ilelmahi] session bonus: virtual endpoint, all logic in SessionStore.
    //     This is the ONLY line of the session feature that lives in oachbani's
    //     file. Everything else is in includes/SessionStore.hpp + src/http/.
    if (req.path == "/session")
        return SessionStore::instance().handleDemo(req);

    const LocationConfig *loc = _server.matchLocation(req.path);
    if (!loc)
        return buildError(404);
    if (!loc->allowsMethod(req.method_str))
        return buildError(405);

    if (req.body.size() > _server.client_max_body_size)
        return buildError(413);

    if (!loc->redirect.empty())
        return handleRedirect(loc->redirect, loc->redirect_code);
    std::string fs_path = resolveUriToPath(req.path, *loc);
    if (hasParentDirectorySegment(req.path))
        return buildError(403);

    struct stat path_stat;
    if (stat(fs_path.c_str(), &path_stat) == 0 && S_ISDIR(path_stat.st_mode)
        && !req.path.empty() && req.path[req.path.length() - 1] != '/')
    {
        std::string target = req.path + "/";
        if (!req.query.empty())
            target += "?" + req.query;
        return handleRedirect(target, 301);
    }

    for (std ::map<std::string, std::string>::const_iterator it = loc->cgi.begin(); it != loc->cgi.end(); ++it)
    {
        const std::string &ext = it->first;
        const std::string &interpreter = it->second;
        if (fs_path.length() >= ext.length() && fs_path.compare(fs_path.length() - ext.length(), ext.length(), ext) == 0)
        {
            struct stat script_stat;
            if (stat(fs_path.c_str(), &script_stat) < 0)
                return buildError(404);
            if (!S_ISREG(script_stat.st_mode))
                return buildError(403);

            out_cgi = new CgiSession(req, fs_path, interpreter, *loc, conn, loop);
            if (!out_cgi->start())
            {
                delete out_cgi;
                out_cgi = NULL;
                return buildError(500);
            }

            Response cgi_placeholder;
            cgi_placeholder.status_code = 200;
            return cgi_placeholder;
        }
    }
    switch (req.method)
    {
    case METHOD_GET:
        return handleGet(req, *loc, fs_path);
    case METHOD_POST:
        return handlePost(req, *loc, fs_path);
    case METHOD_DELETE:
        return handleDelete(req, *loc, fs_path);
    default:
        return buildError(405);
    }
    return Response();
}

std::string Router::resolveUriToPath(const std::string &uri,
                                     const LocationConfig &loc)
{
    std ::string hard_drive_path = loc.root;

    if (!hard_drive_path.empty() && hard_drive_path[hard_drive_path.length() - 1] == '/')
    {
        if (!uri.empty() && uri[0] == '/')
            return hard_drive_path + uri.substr(1);
        return hard_drive_path + uri;
    }

    if (!uri.empty() && uri[0] != '/')
        hard_drive_path += "/";
    return hard_drive_path + uri;
}

Response Router::handleGet(const Request &r, const LocationConfig &l,
                           const std::string &fs_path)
{
    struct stat file_stat;

    if (stat(fs_path.c_str(), &file_stat) < 0)
    {
        return buildError(404);
    }

    if (S_ISDIR(file_stat.st_mode))
    {
        const std::string &index = l.index.empty() ? _server.intdex : l.index;
        if (!index.empty())
        {
            std::string index_path = fs_path + "/" + index;
            struct stat index_stat;
            if (stat(index_path.c_str(), &index_stat) == 0 && S_ISREG(index_stat.st_mode))
            {
                return handleStaticFile(index_path, l);
            }
        }
        if (l.autoindex)
        {
            return handleAutoindex(fs_path, r.path, l);
        }
        return buildError(403);
    }
    if (S_ISREG(file_stat.st_mode))
    {
        return handleStaticFile(fs_path, l);
    }
    return buildError(403);
}

Response Router::handlePost(const Request &req, const LocationConfig &loc,
                            const std::string &fs_path)
{
    (void)fs_path;

    if (loc.upload_path.empty())
        return buildError(403);

    return handleUpload(req, loc);
}

Response Router::handleDelete(const Request &r, const LocationConfig &l,
                              const std::string &fs_path)
{
    (void)r;
    (void)l;
    Response res;
    struct stat file_stat;
    if (stat(fs_path.c_str(), &file_stat) < 0)
    {
        if (errno == ENOENT)
            res.setStatus(404);
        else
            res.setStatus(403);
        return res;
    }

    if (!S_ISREG(file_stat.st_mode))
    {
        res.setStatus(403);
        return res;
    }
    if (unlink(fs_path.c_str()) == 0)
        res.setStatus(204);
    else
    {
        if (errno == EACCES || errno == EPERM)
            res.setStatus(403);
        else
            res.setStatus(500);
    }
    return res;
}

Response Router::buildError(int code) const
{
    return ResponseSerializer::buildErrorResponse(code, _server.error_pages);
}
