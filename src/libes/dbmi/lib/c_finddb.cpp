#include "dbmi.h"
#include <dbmi/macros.h>

int db_find_database(dbDriver *driver, dbHandle *handle, int *found)
{
    int ret_code;


/* start the procedure call */
    db_set_protocol_fds (driver->send, driver->recv);
    DB_START_PROCEDURE_CALL(DB_PROC_FIND_DATABASE);

/* send the arguments to the procedure */
    DB_SEND_HANDLE (handle);

/* get the return code for the procedure call */
    DB_RECV_RETURN_CODE(&ret_code);

    if (ret_code != DB_OK)
	return ret_code; /* ret_code SHOULD == DB_FAILED */

/* get results */
    int is_found;
    DB_RECV_INT(&is_found);
    if (is_found)
    {
        const int status = db_recv_handle(handle);
        if (status != DB_OK)
            return status;
    }
    *found = is_found;
    return DB_OK;
}
