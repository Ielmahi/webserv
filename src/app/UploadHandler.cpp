// =============================================================================
//  src/app/UploadHandler.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"
#include "MultipartParser.hpp"
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>

static std::string cleanFileName(std::string fname)
{
    size_t slash_pos = fname.find_last_of("/\\");
    if (slash_pos != std::string::npos)
        fname = fname.substr(slash_pos + 1);
    if (fname.empty() || fname == "." || fname == "..")
        return "upload.bin";
    return fname;
}

static bool fileExists(const std::string &path)
{
    std::ifstream file(path.c_str());
    return file.is_open();
}

static std::string extensionFromContentType(std::string ctype)
{
    size_t semi = ctype.find(';');
    if (semi != std::string::npos)
        ctype = ctype.substr(0, semi);
    size_t slash = ctype.find_last_of('/');
    if (slash == std::string::npos || slash + 1 >= ctype.size())
        return ".bin";

    std::string ext = ctype.substr(slash + 1);
    for (size_t i = 0; i < ext.size(); ++i)
    {
        if (!std::isalnum(static_cast<unsigned char>(ext[i])))
            return ".bin";
    }
    return "." + ext;
}

static std::string uniqueUploadFileName(const std::string &upload_dir, const std::string &ctype)
{
    std::string ext = extensionFromContentType(ctype);
    for (int i = 0; ; ++i)
    {
        std::ostringstream oss;
        oss << "upload";
        if (i > 0)
            oss << i;
        oss << ext;
        if (!fileExists(upload_dir + oss.str()))
            return oss.str();
    }
}

static std::string getRawFileName(const Request &req, const LocationConfig &loc,
                                  const std::string &upload_dir, const std::string &ctype)
{
    std::map<std::string, std::string>::const_iterator it = req.headers.find("content-disposition");
    if (it != req.headers.end())
    {
        size_t pos = it->second.find("filename=");
        if (pos != std::string::npos)
        {
            pos += 9;
            if (pos < it->second.size() && it->second[pos] == '"')
            {
                size_t end = it->second.find('"', pos + 1);
                if (end != std::string::npos)
                    return cleanFileName(it->second.substr(pos + 1, end - pos - 1));
            }
            else
            {
                size_t end = it->second.find(';', pos);
                return cleanFileName(it->second.substr(pos, end - pos));
            }
        }
    }

    std::string name;
    if (req.path.compare(0, loc.path.size(), loc.path) == 0)
        name = req.path.substr(loc.path.size());
    name = cleanFileName(name);
    if (name != "upload.bin")
        return name;
    return uniqueUploadFileName(upload_dir, ctype);
}

Response handleUpload(const Request &req, const LocationConfig &loc)
{
    Response res;


    std::map<std::string, std::string>::const_iterator it = req.headers.find("content-type");
    std::map<std::string, std::string>::const_iterator itcl = req.headers.find("content-length");

    std::string ctype;
    if (it != req.headers.end())
        ctype = it->second;
    size_t boundary_pos = ctype.find("boundary=");
    if (ctype.find("multipart/form-data") != std::string::npos)
    {
        if (boundary_pos == std::string::npos)
        {
            res.setStatus(400);
            return res;
        }
        std::string boundary = ctype.substr(boundary_pos + 9);

        std::vector<MultipartPart> parts;
        if (!MultipartParser::parse(req.body, boundary, parts))
        {
            res.setStatus(400);
            return res;
        }

        std::string html = "<html><head><title>Upload Status</title></head><body>";
        html += "<h1>Upload Successful</h1><ul>";

        std::string upload_dir = loc.upload_path;
        if (!upload_dir.empty() && upload_dir[upload_dir.length() - 1] != '/')
        {
            upload_dir += "/";
        }

        for (size_t i = 0; i < parts.size(); ++i)
        {
            if (!parts[i].filename.empty())
            {
                std::string fname = parts[i].filename;
                size_t slash_pos = fname.find_last_of("/\\");
                if (slash_pos != std::string::npos)
                {
                    fname = fname.substr(slash_pos + 1);
                }
                if (fname == "." || fname == "..")
                    continue;

                std::string full_path = upload_dir + fname;

                std::ofstream ofs(full_path.c_str(), std::ios::out | std::ios::binary);
                if (!ofs.is_open()) // todo : fix the status code to forbidden 403 check it with errno
                {
                    std::cerr << "Failed to open file for writing: " << full_path << std::endl;
                    res.setStatus(403);
                    return res;
                }

                if (!parts[i].body.empty())
                {
                    ofs.write(&parts[i].body[0], parts[i].body.size());
                    if (ofs.bad())
                    {
                        ofs.close();
                        std::cerr << "Failed to open file for writing: " << full_path << std::endl;
                        res.setStatus(500);
                        return res;
                    }
                }
                ofs.close();

                html += "<li>" + fname + "</li>";
            }
        }

        html += "</ul></body></html>";

        res.setStatus(201);
        res.setHeader("Content-Type", "text/html");
        res.setBodyFromString(html);

        return res;
    }
    else if (itcl != req.headers.end() || !req.body.empty())
    {
        std::string upload_dir = loc.upload_path;
        if (!upload_dir.empty() && upload_dir[upload_dir.length() - 1] != '/')
        {
            upload_dir += "/";
        }
        std::string fname = getRawFileName(req, loc, upload_dir, ctype);
        std::string full_path = upload_dir + fname;

        std::ofstream ofs(full_path.c_str(), std::ios::out | std::ios::binary);
        if (!ofs.is_open())
        {
            std::cerr << "Failed to open file for writing: " << full_path << std::endl;
            res.setStatus(403);
            return res;
        }
        std::string html = "<html><head><title>Upload Status</title></head><body>";
        html += "<h1>Upload Successful</h1><ul>";
        if (!req.body.empty())
        {
            ofs.write(&req.body[0], req.body.size());
            if (ofs.bad())
            {
                ofs.close();
                std::cerr << "Failed to write file: " << full_path << std::endl;
                res.setStatus(500);
                return res;
            }
        }
        ofs.close();

        html += "<li>" + fname + "</li>";
        html += "</ul></body></html>";

        res.setStatus(201);
        res.setHeader("Content-Type", "text/html");
        res.setBodyFromString(html);
        return res;
    }
    res.setStatus(400);
    return res;
}
