#include <gis/gis_fd.h>
#include "driverlib.h"
#include "monitor_connection.h"

bool dispatch_monitor_client(int reader, int writer, bool (*stop_requested)())
{
    command_init(reader, writer);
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

    gis_fd_close(reader);
    if (writer != reader)
        gis_fd_close(writer);
    if (!shutdown)
        Client_Close();
    return shutdown;
}
