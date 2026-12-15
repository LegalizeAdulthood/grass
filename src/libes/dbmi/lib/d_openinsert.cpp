#include "dbmi.h"
#include "prototypes.h"
#include <dbmi/macros.h>
#include <cstdlib>

int
db_d_open_insert_cursor(void)
{
    dbCursor *cursor;
    dbTable *table;
    int stat;
    dbToken token;

/* get the arg(s) */
    DB_RECV_TABLE_DEFINITION(&table);

/* create a cursor */
    cursor = (dbCursor *) db_malloc (sizeof(dbCursor));
    if (cursor == NULL)
    {
        db_free_table(table);
        return DB_MEMORY_ERR;
    }
    token = db_new_token ( (dbAddress) cursor);
    if (token < 0)
    {
        db_free_table(table);
        std::free(cursor);
        return DB_MEMORY_ERR;
    }
    db_init_cursor(cursor);
    db_set_cursor_table(cursor, table);

/* call the procedure */
    stat = db_driver_open_insert_cursor (cursor);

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

/* mark this as an insert cursor */
    db_set_cursor_type_insert (cursor);

/* add this cursor to the cursors managed by the driver state */
    db_add_cursor_to_driver_state(cursor);

/* results */
    DB_SEND_TOKEN (&token);
    DB_SEND_INT (cursor->type);
    DB_SEND_INT (cursor->mode);
    return DB_OK;
}
