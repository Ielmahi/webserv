// =============================================================================
//  src/app/StaticHandler.cpp
//  OWNER: [oachbani]
// =============================================================================

#include "Handlers.hpp"
#include "MimeTypes.hpp"
#include <cerrno>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

Response handleStaticFile(const std::string &fs_path,
                          const LocationConfig &loc)
{
    (void)loc;
    Response res;

    int fd = open(fs_path.c_str(), O_RDONLY);
    if (fd < 0)
    {
        if (errno == ENOENT)
        {
            res.setStatus(404);
        }
        else
        {
            res.setStatus(403);
        }
        return res;
    }
    struct stat file_stat;
    if (fstat(fd, &file_stat) < 0 || !S_ISREG(file_stat.st_mode))
    {
        close(fd);
        res.setStatus(403);
        return res;
    }
    if (file_stat.st_size > 0)
    {
        try
        {
            res.body.resize(file_stat.st_size);
        }
        catch (const std::exception &e)
        {
            close(fd);
            res.setStatus(500);
            return res;
        }

        size_t total_bytes_read = 0;

        while (total_bytes_read < (size_t)file_stat.st_size)
        {
            ssize_t bytes = read(fd, &res.body[total_bytes_read], file_stat.st_size - total_bytes_read);

            if (bytes < 0)
            {
                close(fd);
                res.setStatus(500);
                return res;
            }
            if (bytes == 0)
            {
                break;
            }
            total_bytes_read += bytes;
        }
        res.body.resize(total_bytes_read);
    }
    res.setStatus(200);
    res.setHeader("Content-Type", MimeTypes::fromPath(fs_path));

    close(fd);
    return res;
}
