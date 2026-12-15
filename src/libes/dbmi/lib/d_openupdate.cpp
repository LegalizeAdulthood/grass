#include "dbmi.h"
#include "prototypes.h"
#include <dbmi/macros.h>
#include <cstdlib>

int
db_d_open_update_cursor(void)
{
    dbCursor *cursor;
    int stat;
    dbToken token;
    dbString select;
    dbString table_name;
    int mode;

/* get the arg(s) */
    db_init_string (&table_name);
    db_init_string (&select);
    DB_RECV_STRING(&table_name);
    DB_RECV_STRING(&select);
    DB_RECV_INT(&mode);

/* create a cursor */
    cursor = (dbCursor *) db_malloc (sizeof(dbCursor));
    if (cursor == NULL)
    {
        db_free_string(&table_name);
        db_free_string(&select);
        return DB_MEMORY_ERR;
    }
    token = db_new_token ( (dbAddress) cursor);
    if (token < 0)
    {
        db_free_string(&table_name);
        db_free_string(&select);
        std::free(cursor);
        return DB_MEMORY_ERR;
    }
    db_init_cursor(cursor);

/* call the procedure */
    stat = db_driver_open_update_cursor (&table_name, &select, cursor, mode);
    db_free_string (&table_name);
    db_free_string (&select);

/* send the return code */
    if (stat != DB_OK)
    {
        db_drop_token(token);
        db_free_cursor(cursor);
        std::free(cursor);
	DB_SEND_FAILURE();
	return DB_OK;
    }
    DB_SEND_SUCCESS();

/* mark this as an update cursor */
    db_set_cursor_type_update (cursor);

/* add this cursor to the cursors managed by the driver state */
    db_add_cursor_to_driver_state(cursor);

/* results */
    DB_SEND_TOKEN (&token);
    DB_SEND_INT (cursor->type);
    DB_SEND_INT (cursor->mode);
    DB_SEND_TABLE_DEFINITION (cursor->table);
    return DB_OK;
}
