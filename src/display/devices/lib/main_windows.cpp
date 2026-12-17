#include <cstdlib>
#include <fcntl.h>
#include <io.h>
#include "config.h"
#include "driver.h"
#include "driverlib.h"
#include "monitor_connection.h"
#include "monitor_pipe.h"
#include "pad.h"

int NCOLORS;
int screen_left;
int screen_right;
int screen_bottom;
int screen_top;
int cur_x;
int cur_y;
double text_size_x;
double text_size_y;
double text_rotation;

static bool stop_requested()
{
    return false;
}

int main(int argc, char *argv[])
{
    if (argc != 4)
        return 1;
    const char *width = getenv("GRASS_WIDTH");
    const char *height = getenv("GRASS_HEIGHT");
    screen_right = (width && atoi(width)) ? atoi(width) : DEF_WIDTH;
    screen_bottom = (height && atoi(height)) ? atoi(height) : DEF_HEIGHT;
    if (Graph_Set(argc, argv) < 0)
        return 1;
    Color_table_fixed();
    if (!find_pad(""))
        create_pad("");

    HANDLE endpoint = monitor_pipe_listen(argv[1]);
    if (endpoint == INVALID_HANDLE_VALUE)
    {
        Graph_Close();
        return 1;
    }
    for (;;)
    {
        if (!ConnectNamedPipe(endpoint, nullptr) && GetLastError() != ERROR_PIPE_CONNECTED)
            break;
        HANDLE session = INVALID_HANDLE_VALUE;
        const HANDLE process = GetCurrentProcess();
        if (!DuplicateHandle(process, endpoint, process, &session, 0, FALSE, DUPLICATE_SAME_ACCESS))
            break;
        const int descriptor = _open_osfhandle(reinterpret_cast<intptr_t>(session), _O_BINARY | _O_RDWR);
        if (descriptor < 0)
        {
            CloseHandle(session);
            break;
        }
        const bool shutdown = dispatch_monitor_client(descriptor, descriptor, stop_requested);
        DisconnectNamedPipe(endpoint);
        if (shutdown)
            break;
    }
    const int closed = Graph_Close();
    CloseHandle(endpoint);
    return closed;
}
