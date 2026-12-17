#ifndef GRASS_RASTER_MONITOR_PIPE_H
#define GRASS_RASTER_MONITOR_PIPE_H

#include <windows.h>

// Leave the existing monitor protocol names available to graph.h.
#undef TEXT
#undef DUPLICATE

HANDLE monitor_pipe_listen(const char *name, DWORD flags = 0);
int monitor_pipe_connect(const char *name);
bool monitor_pipe_exists(const char *name);
bool monitor_pipe_wait_for_data(int descriptor, DWORD timeout);

#endif
