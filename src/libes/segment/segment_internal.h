#ifndef GRASS_SEGMENT_INTERNAL_H
#define GRASS_SEGMENT_INTERNAL_H

#include <config.h>

#include <cerrno>
#include <climits>
#include <cstdint>
#include <limits>

#ifdef HAVE_IO_H
#include <fcntl.h>
#include <io.h>
#elif defined(HAVE_UNISTD_H)
#include <unistd.h>
#endif

inline bool segment_set_binary(int fd)
{
#ifdef HAVE_IO_H
    if (fd < 0)
    {
        errno = EBADF;
        return false;
    }
    return _setmode(fd, _O_BINARY) != -1;
#else
    (void)fd;
    return true;
#endif
}

inline int segment_read(int fd, void *buffer, int size)
{
#ifdef HAVE_IO_H
    const int count = _read(fd, buffer, size);
#else
    const int count = static_cast<int>(read(fd, buffer, size));
#endif
    if (count >= 0 && count != size)
        errno = EIO;
    return count;
}

inline int segment_write(int fd, const void *buffer, int size)
{
#ifdef HAVE_IO_H
    const int count = _write(fd, buffer, size);
#else
    const int count = static_cast<int>(write(fd, buffer, size));
#endif
    if (count >= 0 && count != size)
        errno = EIO;
    return count;
}

inline std::int64_t segment_file_seek(int fd, std::int64_t offset, int whence)
{
#ifdef HAVE_IO_H
    if (fd < 0)
    {
        errno = EBADF;
        return -1;
    }
    return _lseeki64(fd, offset, whence);
#else
    if (offset > std::numeric_limits<off_t>::max())
    {
        errno = EOVERFLOW;
        return -1;
    }
    return lseek(fd, static_cast<off_t>(offset), whence);
#endif
}

struct SegmentLayout
{
    int size;
    int segments_per_row;
    std::int64_t data_size;
};

inline bool segment_layout(int nrows, int ncols, int srows, int scols, int len,
                           SegmentLayout &layout)
{
    if (nrows <= 0 || ncols <= 0 || srows <= 0 || scols <= 0 || len <= 0)
        return false;
    if (srows > INT_MAX / scols || srows * scols > INT_MAX / len)
        return false;

    layout.size = srows * scols * len;
    layout.segments_per_row = (ncols - 1) / scols + 1;
    const int segments_per_col = (nrows - 1) / srows + 1;
    const std::int64_t segments =
        static_cast<std::int64_t>(segments_per_col) * layout.segments_per_row;
    if (segments - 1 > INT_MAX)
        return false;
    layout.data_size = segments * layout.size;
    return true;
}

#endif
