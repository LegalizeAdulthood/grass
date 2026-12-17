#include <cerrno>
#include <cstdio>
#include <cstring>

#include "imagery.h"
#include "dted_records.h"

int read_dted_record(int fd, char *buffer, int capacity, int &profile_size)
{
    if (capacity < 81)
    {
        errno = EINVAL;
        return -1;
    }
    if (!I_tape_is_regular(fd))
    {
        const int size = I_tape_read_record(fd, buffer, capacity - 1);
        if (size >= 0)
            buffer[size] = 0;
        return size;
    }

    const int prefix = I_tape_read_record(fd, buffer, 3);
    if (prefix <= 0)
        return prefix;
    if (prefix != 3)
    {
        errno = EINVAL;
        return -1;
    }
    int size = 80; /* Tape labels and the user header label. */
    if (static_cast<unsigned char>(buffer[0]) == 0xaa)
        size = profile_size;
    else if (memcmp(buffer, "DSI", 3) == 0)
        size = 648;
    else if (memcmp(buffer, "ACC", 3) == 0)
        size = 2700;
    if (size >= prefix && size < capacity &&
        I_tape_read_record(fd, buffer + prefix, size - prefix) == size - prefix)
    {
        buffer[size] = 0;
        if (memcmp(buffer, "UHL", 3) == 0)
        {
            int samples = 0;
            if (sscanf(buffer + 51, "%4d", &samples) != 1 || samples <= 0)
            {
                errno = EINVAL;
                return -1;
            }
            profile_size = 8 + 2 * samples + 4;
        }
        return size;
    }
    errno = EINVAL;
    return -1;
}
