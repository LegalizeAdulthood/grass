#include <config.h>
#include <unistd.h>

#include "driverlib.h"
#include "monitor_connection.h"

MonitorEndpoint::MonitorEndpoint(char *monitor_name, char *monitor_address)
    : name(monitor_name), address(monitor_address)
{
}

MonitorEndpoint::~MonitorEndpoint()
{
#ifdef USE_G_SOCKS
    if (listener >= 0)
    {
        close(listener);
        unlink(address);
    }
#endif
}

bool MonitorEndpoint::open()
{
    if (!address || check_connection(name, address) != 0)
        return false;
#ifdef USE_G_SOCKS
    listener = prepare_connection_sock(name, address);
    return listener >= 0;
#else
    return true;
#endif
}

bool MonitorEndpoint::accept(int &reader, int &writer)
{
#ifdef USE_G_SOCKS
    return get_connection_sock(listener, &reader, &writer, Work_stream()) >= 0;
#else
    return get_connection_fifo(address, &reader, &writer, Has_work()) >= 0;
#endif
}
