#include <gis/gis_fd.h>
#include "driverlib.h"
#include "monitor_connection.h"

static bool dispatch_commands(bool (*stop_requested)())
{
    Client_Open();

    char command;
    bool shutdown = false;
    while (!stop_requested())
    {
        Do_work(1);
        if (get_command(&command) != 0)
            break;
        const int result = process_command(command);
        if (result == 2)
            shutdown = true;
        if (result > 0)
            break;
    }

    if (!shutdown)
        Client_Close();
    return shutdown;
}

bool dispatch_monitor_client(const MonitorIo &io, bool (*stop_requested)())
{
    command_init_io(io);
    return dispatch_commands(stop_requested);
}

bool dispatch_monitor_client(int reader, int writer, bool (*stop_requested)())
{
    command_init(reader, writer);
    const bool shutdown = dispatch_commands(stop_requested);
    gis_fd_close(reader);
    if (writer != reader)
        gis_fd_close(writer);
    return shutdown;
}
