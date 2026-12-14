#ifndef GRASS_GIS_TERMINAL_H
#define GRASS_GIS_TERMINAL_H

#include <config.h>

#ifdef HAVE_IO_H
#include <io.h>
#elif defined(HAVE_UNISTD_H)
#include <unistd.h>
#endif

inline bool gis_isatty(int fd)
{
#ifdef HAVE_IO_H
    return _isatty(fd) != 0;
#else
    return isatty(fd) != 0;
#endif
}

#endif
