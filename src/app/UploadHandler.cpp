// =============================================================================
//  src/app/UploadHandler.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"
#include "MultipartParser.hpp"
#include <fstream>
#include <iostream>

Response handleUpload(const Request &req, const LocationConfig &loc)
{
    Response res;

    std::map<std::string, std::string>::const_iterator it = req.headers.find("content-type");
    if (it == req.headers.end())
    {
        res.setStatus(400);
        return res;
    }

    std::string ctype = it->second;
    size_t boundary_pos = ctype.find("boundary=");
    if (boundary_pos == std::string::npos)
    {
        res.setStatus(400); // Bad Request (No boundary provided)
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
            if (!ofs.is_open())
            {
                std::cerr << "Failed to open file for writing: " << full_path << std::endl;
                res.setStatus(500);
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
