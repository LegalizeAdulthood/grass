#ifndef GRASS_LOCK_PLATFORM_H
#define GRASS_LOCK_PLATFORM_H

#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

inline bool lock_file_exists(const char *file)
{
#ifdef _WIN32
    return _access(file, 0) == 0;
#else
    return access(file, 0) == 0;
#endif
}

#endif
