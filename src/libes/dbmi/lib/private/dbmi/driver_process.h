#ifndef GRASS_DBMI_DRIVER_PROCESS_H
#define GRASS_DBMI_DRIVER_PROCESS_H

#include "dbmi.h"

struct DbmiProcess
{
    dbDriver driver = {};
    void *native_handle = nullptr;
};

bool start_dbmi_process(DbmiProcess &process);
int wait_dbmi_process(DbmiProcess &process);

#endif
