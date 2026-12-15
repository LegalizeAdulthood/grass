#include "dbmi.h"
#include <dbmi/macros.h>

int db_send_handle(dbHandle *handle)
{
    DB_SEND_STRING (&handle->dbName);
    DB_SEND_STRING (&handle->dbPath);

    return DB_OK;
}

int db_recv_handle(dbHandle *handle)
{
    dbHandle decoded;
    db_init_handle(&decoded);
    int status = db_recv_string(&decoded.dbName);
    if (status == DB_OK)
        status = db_recv_string(&decoded.dbPath);
    if (status == DB_OK)
    {
        db_free_handle(handle);
        *handle = decoded;
    }
    else
        db_free_handle(&decoded);
    return status;
}
