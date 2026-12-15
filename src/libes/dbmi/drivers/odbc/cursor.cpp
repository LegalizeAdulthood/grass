#include <dbmi.h>
#include "prototypes.h"
#include "odbc.h"
#include "globals.h"
#include "proto.h"
#include <cstdlib>

int db_driver_close_cursor(dbCursor *dbc)
{
    /* get my cursor via the dbc token */
    cursor *c = static_cast<cursor *>(db_find_token(db_get_cursor_token(dbc)));
    if (!c)
        return DB_FAILED;

    /* free_cursor(cursor) */
    free_cursor(c);
    return DB_OK;
}

cursor *alloc_cursor()
{
    /* allocate the cursor */
    cursor *c = static_cast<cursor *>(db_malloc(sizeof(cursor)));
    if (!c)
    {
        report_error("allocate cursor");
        return nullptr;
    }

    if (!SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_STMT, ODconn, &c->stmt)))
    {
        report_odbc_error(SQL_HANDLE_DBC, ODconn, "AllocStatement()");
        std::free(c);
        return nullptr;
    }

    /* tokenize it */
    c->token = db_new_token(c);
    if (c->token < 0)
    {
        SQLFreeHandle(SQL_HANDLE_STMT, c->stmt);
        std::free(c);
        report_error("db_new_token()");
        return nullptr;
    }
    return c;
}

void free_cursor(cursor *c)
{
    db_drop_token(c->token);
    SQLFreeHandle(SQL_HANDLE_STMT, c->stmt);
    std::free(c);
}
