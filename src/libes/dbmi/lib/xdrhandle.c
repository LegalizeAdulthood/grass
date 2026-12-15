#include "dbmi.h"
#include <dbmi/macros.h>

int db_send_handle (handle)
    dbHandle *handle;
{
    DB_SEND_STRING (&handle->dbName);
    DB_SEND_STRING (&handle->dbPath);

    return DB_OK;
}

int
db_recv_handle (handle)
    dbHandle *handle;
{
    DB_RECV_STRING (&handle->dbName);
    DB_RECV_STRING (&handle->dbPath);

    return DB_OK;
}
