#include <cstdlib>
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

namespace
{
bool stopping = false;

void pump_messages()
{
    MSG message;
    while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
    {
        if (message.message == WM_QUIT)
        {
            stopping = true;
            return;
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    if (!stopping)
        Do_work(0);
}

class PipeSession
{
public:
    explicit PipeSession(HANDLE pipe) : endpoint(pipe)
    {
        operation.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    }

    ~PipeSession()
    {
        if (operation.hEvent)
            CloseHandle(operation.hEvent);
    }

    bool accept()
    {
        if (!operation.hEvent)
            return false;
        ResetEvent(operation.hEvent);
        if (ConnectNamedPipe(endpoint, &operation))
            return true;
        const DWORD error = GetLastError();
        if (error == ERROR_PIPE_CONNECTED)
            return true;
        DWORD unused = 0;
        return error == ERROR_IO_PENDING && wait(unused);
    }

    int read(void *buffer, int count)
    {
        DWORD size = 0;
        ResetEvent(operation.hEvent);
        const BOOL complete = ReadFile(endpoint, buffer, count, &size, &operation);
        if (complete || (GetLastError() == ERROR_IO_PENDING && wait(size)))
            return static_cast<int>(size);
        return 0;
    }

    int write(const void *buffer, int count)
    {
        DWORD size = 0;
        ResetEvent(operation.hEvent);
        const BOOL complete = WriteFile(endpoint, buffer, count, &size, &operation);
        if (complete || (GetLastError() == ERROR_IO_PENDING && wait(size)))
            return static_cast<int>(size);
        return 0;
    }

private:
    bool wait(DWORD &transferred)
    {
        while (!monitor_shutdown_requested())
        {
            const DWORD result = MsgWaitForMultipleObjectsEx(1, &operation.hEvent,
                INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            if (result == WAIT_OBJECT_0)
                return GetOverlappedResult(endpoint, &operation, &transferred, FALSE) != FALSE;
            if (result != WAIT_OBJECT_0 + 1)
                break;
            pump_messages();
        }

        CancelIoEx(endpoint, &operation);
        GetOverlappedResult(endpoint, &operation, &transferred, TRUE);
        return false;
    }

    HANDLE endpoint;
    OVERLAPPED operation = {};
};

int read_pipe(void *context, void *buffer, int count)
{
    return static_cast<PipeSession *>(context)->read(buffer, count);
}

int write_pipe(void *context, const void *buffer, int count)
{
    return static_cast<PipeSession *>(context)->write(buffer, count);
}
}

bool monitor_shutdown_requested()
{
    return stopping;
}

void monitor_request_shutdown()
{
    stopping = true;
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

    HANDLE endpoint = monitor_pipe_listen(argv[1], FILE_FLAG_OVERLAPPED);
    if (endpoint == INVALID_HANDLE_VALUE)
    {
        Graph_Close();
        return 1;
    }
    while (!monitor_shutdown_requested())
    {
        PipeSession session(endpoint);
        if (!session.accept())
            break;
        const MonitorIo io = {&session, read_pipe, write_pipe};
        const bool shutdown = dispatch_monitor_client(io, monitor_shutdown_requested);
        DisconnectNamedPipe(endpoint);
        if (shutdown)
            break;
    }
    const int closed = Graph_Close();
    CloseHandle(endpoint);
    return closed;
}
