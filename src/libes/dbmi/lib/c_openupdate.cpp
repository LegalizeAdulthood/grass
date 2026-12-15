#include "dbmi.h"
#include <dbmi/macros.h>

int db_open_update_cursor(dbDriver *driver, dbString *table_name, dbString *select, dbCursor *cursor, int mode)
{
    int ret_code;

    db_init_cursor (cursor);


/* start the procedure call */
    db_set_protocol_fds (driver->send, driver->recv);
    DB_START_PROCEDURE_CALL(DB_PROC_OPEN_UPDATE_CURSOR);

/* send the argument(s) to the procedure */
    DB_SEND_STRING (table_name);
    DB_SEND_STRING (select);
    DB_SEND_INT (mode);

/* get the return code for the procedure call */
    DB_RECV_RETURN_CODE(&ret_code);

    if (ret_code != DB_OK)
	return ret_code; /* ret_code SHOULD == DB_FAILED */

/* get the results */
    dbCursor opened;
    db_init_cursor(&opened);
    opened.driver = driver;
    DB_RECV_TOKEN(&opened.token);
    DB_RECV_INT(&opened.type);
    DB_RECV_INT(&opened.mode);
    DB_RECV_TABLE_DEFINITION(&opened.table);
    const int status = db_alloc_cursor_column_flags(&opened);
    if (status != DB_OK)
    {
        if (db_close_cursor(&opened) != DB_OK)
            db_free_cursor(&opened);
        return status;
    }
    *cursor = opened;
    return DB_OK;
}
