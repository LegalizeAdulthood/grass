/*****************************************
 * I_tape_advance(fd,n)
 *
 * fd: tape file descriptor
 * n: -1 advance file, >0 n advance records
 *
 * two versions, one for systems which support
 * mtio ioctl calls [see unix manual entry mt(4)]
 * and one (slow) for those which do not
 *******************************************/

#include "gis_fd.h"
#include "imagery.h"

#ifdef HAVE_TAPE_IOCTL
#include <sys/ioctl.h>
#include <sys/mtio.h>
#endif

namespace
{
bool regular_file(int fd, std::int64_t *length)
{
#if defined(HAVE_IO_H)
    struct _stat64 info{};
    if (_fstat64(fd, &info) != 0 || (info.st_mode & _S_IFMT) != _S_IFREG)
        return false;
#else
    struct stat info{};
    if (fstat(fd, &info) != 0 || !S_ISREG(info.st_mode))
        return false;
#endif
    if (length)
        *length = info.st_size;
    return true;
}

int read_bytes(int fd, void *buffer, int bytes)
{
    int count;
    do
        count = gis_fd_read(fd, buffer, bytes);
    while (count < 0 && errno == EINTR);
    return count;
}
}

int I_tape_open(const char *path)
{
    return gis_fd_open(path, O_RDONLY);
}

int I_tape_close(int fd)
{
    return gis_fd_close(fd);
}

int I_tape_is_regular(int fd)
{
    return regular_file(fd, nullptr);
}

int I_tape_read_record(int fd, void *buffer, int bytes)
{
    if (bytes < 0)
    {
        errno = EINVAL;
        return -1;
    }
    if (!regular_file(fd, nullptr))
        return read_bytes(fd, buffer, bytes);

    /* A regular-file image has fixed record boundaries set by the caller. */
    int length = 0;
    unsigned char *destination = static_cast<unsigned char *>(buffer);
    while (length < bytes)
    {
        const int count = read_bytes(fd, destination + length, bytes - length);
        if (count < 0)
            return -1;
        if (count == 0)
            break;
        length += count;
    }
    return length;
}

int I_tape_read_framed_record(int fd, unsigned char *record, int capacity)
{
    constexpr int header_length = 12;
    if (capacity < header_length)
    {
        errno = EINVAL;
        return -1;
    }
    const bool regular = regular_file(fd, nullptr);
    const int received = I_tape_read_record(fd, record, regular ? header_length : capacity);
    if (received <= 0)
        return received;
    if (received < header_length)
    {
        errno = EINVAL;
        return -1;
    }

    /* CC-format records store their complete length in header bytes 9-12. */
    std::uint32_t size = 0;
    for (int index = 8; index < header_length; index++)
        size = size * 256 + record[index];
    if (size < header_length || size > static_cast<std::uint32_t>(capacity))
    {
        errno = EINVAL;
        return -1;
    }
    const int declared = static_cast<int>(size);
    if (regular)
    {
        const int remainder = declared - received;
        if (I_tape_read_record(fd, record + received, remainder) == remainder)
            return declared;
    }
    else if (declared == received)
        return received;
    errno = EINVAL;
    return -1;
}

int I_tape_skip_records(int fd, int records, int record_bytes)
{
    if (records < 0 || record_bytes <= 0)
    {
        errno = EINVAL;
        return -1;
    }
    if (!records)
        return 0;

    std::int64_t length;
    if (regular_file(fd, &length))
    {
        const std::int64_t current = gis_fd_seek(fd, 0, SEEK_CUR);
        const std::int64_t distance = static_cast<std::int64_t>(records) * record_bytes;
        if (current < 0)
            return -1;
        if (current > length || distance > length - current)
        {
            errno = EINVAL;
            return -1;
        }
        return gis_fd_seek(fd, distance, SEEK_CUR) < 0 ? -1 : 0;
    }
    return I_tape_advance(fd, records);
}

int I_tape_advance(int fd, int records)
{
    if (!records)
        return 0;
    if (regular_file(fd, nullptr))
    {
        /* Raw file images have no tape file marks or variable record sizes. */
        errno = EINVAL;
        return -1;
    }
#ifdef HAVE_TAPE_IOCTL
    struct mtop command{};
    if (records < 0)
    {
        command.mt_op = MTFSF; /* advance file */
        command.mt_count = 1;
    }
    else
    {
        command.mt_op = MTFSR; /* advance record(s) */
        command.mt_count = records;
    }
    return ioctl(fd, MTIOCTOP, &command);
#else
    char buffer[32767]; /* large enough for the usual tape records */
    if (records < 0)
    {
        int result;
        do
            result = read_bytes(fd, buffer, sizeof buffer);
        while (result > 0);
        return result;
    }
    while (records-- > 0)
    {
        const int count = read_bytes(fd, buffer, sizeof buffer);
        if (count < 0)
            return -1;
        if (count == 0)
        {
            errno = EINVAL;
            return -1;
        }
    }
    return 0;
#endif
}
