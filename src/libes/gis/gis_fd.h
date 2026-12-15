#ifndef GRASS_GIS_FD_H
#define GRASS_GIS_FD_H

#include "config.h"

#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <fcntl.h>
#include <limits>
#include <sys/stat.h>

#ifdef HAVE_IO_H
#include <io.h>
#elif defined(HAVE_UNISTD_H)
#include <unistd.h>
#endif

inline int gis_fd_open(const char *path, int flags, int permissions = 0666)
{
#ifdef HAVE_IO_H
    return _open(path, flags | _O_BINARY, permissions);
#else
    return open(path, flags, permissions);
#endif
}

inline int gis_fd_close(int fd)
{
#ifdef HAVE_IO_H
    return _close(fd);
#else
    return close(fd);
#endif
}

inline std::int64_t gis_fd_seek(int fd, std::int64_t offset, int origin)
{
#ifdef HAVE_IO_H
    return _lseeki64(fd, offset, origin);
#else
    if (offset < std::numeric_limits<off_t>::min() ||
        offset > std::numeric_limits<off_t>::max())
    {
        errno = EOVERFLOW;
        return -1;
    }
    return lseek(fd, static_cast<off_t>(offset), origin);
#endif
}

inline int gis_fd_read(int fd, void *buffer, int size)
{
#ifdef HAVE_IO_H
    return _read(fd, buffer, size);
#else
    return static_cast<int>(read(fd, buffer, size));
#endif
}

inline int gis_fd_write(int fd, const void *buffer, int size)
{
#ifdef HAVE_IO_H
    return _write(fd, buffer, size);
#else
    return static_cast<int>(write(fd, buffer, size));
#endif
}

#endif
