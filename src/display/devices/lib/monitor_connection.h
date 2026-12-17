#ifndef GRASS_MONITOR_CONNECTION_H
#define GRASS_MONITOR_CONNECTION_H

#include <config.h>

class MonitorEndpoint
{
public:
    MonitorEndpoint(char *name, char *address);
    ~MonitorEndpoint();

    bool open();
    bool accept(int &reader, int &writer);

    MonitorEndpoint(const MonitorEndpoint &) = delete;
    MonitorEndpoint &operator=(const MonitorEndpoint &) = delete;

private:
    char *name;
    char *address;
#ifdef USE_G_SOCKS
    int listener = -1;
#endif
};

bool dispatch_monitor_client(int reader, int writer, bool (*stop_requested)());

#endif
