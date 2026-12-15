#include "dbmi.h"
#include <dbmi/macros.h>

int db_list_databases(dbDriver *driver, dbString *path, int npaths, dbHandle **handles, int *count)
{
    int ret_code;
    *handles = nullptr;
    *count = 0;

/* start the procedure call */
    db_set_protocol_fds (driver->send, driver->recv);
    DB_START_PROCEDURE_CALL(DB_PROC_LIST_DATABASES);

/* arguments */
    DB_SEND_STRING_ARRAY(path, npaths);

/* get the return code for the procedure call */
    DB_RECV_RETURN_CODE(&ret_code);

    if (ret_code != DB_OK)
	return ret_code; /* ret_code SHOULD == DB_FAILED */

/* results */
    int length;
    DB_RECV_INT(&length);
    if (length < 0)
    {
        db_protocol_error();
        return DB_PROTOCOL_ERR;
    }

    dbHandle *decoded = db_alloc_handle_array(length);
    if (!decoded)
        return DB_MEMORY_ERR;
    for (int index = 0; index < length; ++index)
    {
        const int status = db_recv_handle(&decoded[index]);
        if (status != DB_OK)
        {
            db_free_handle_array(decoded, length);
            return status;
        }
    }
    *handles = decoded;
    *count = length;
    return DB_OK;
}
