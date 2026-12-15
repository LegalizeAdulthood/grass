#ifndef GRASS_DBMI_CLIENT_SESSION_H
#define GRASS_DBMI_CLIENT_SESSION_H

#include "dbmi.h"

#include <memory>

using ClientDriver = std::unique_ptr<dbDriver, decltype(&db_shutdown_driver)>;

inline int open_client_database(dbDriver *driver, char *name, char *location)
{
    dbHandle handle;
    db_init_handle(&handle);
    int status = db_set_handle(&handle, name, location);
    if (status == DB_OK)
        status = db_open_database(driver, &handle);
    db_free_handle(&handle);
    return status;
}

#endif
