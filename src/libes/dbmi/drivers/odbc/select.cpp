#include <dbmi.h>
#include "prototypes.h"
#include "odbc.h"
#include "globals.h"
#include "proto.h"

int db_driver_open_select_cursor(dbString *sel, dbCursor *dbc, int mode)
{
    /* allocate cursor */
    cursor *c = alloc_cursor();
    if (!c)
        return DB_FAILED;

    if (mode == DB_SCROLL &&
        !SQL_SUCCEEDED(SQLSetStmtAttr(c->stmt, SQL_ATTR_CURSOR_SCROLLABLE,
                                     reinterpret_cast<SQLPOINTER>(SQL_SCROLLABLE), 0)))
    {
        report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLSetStmtAttr()");
        free_cursor(c);
        return DB_FAILED;
    }

    db_set_cursor_mode(dbc, mode);
    db_set_cursor_type_readonly(dbc);

    char *sql = db_get_string(sel);
    if (!SQL_SUCCEEDED(SQLExecDirect(c->stmt, reinterpret_cast<SQLCHAR *>(sql), SQL_NTS)))
    {
        report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLExecDirect()", sql);
        free_cursor(c);
        return DB_FAILED;
    }

    dbTable *table = nullptr;
    if (describe_table(c->stmt, &table) != DB_OK)
    {
        free_cursor(c);
        return DB_FAILED;
    }

    /* record table with dbCursor */
    db_set_cursor_table(dbc, table);

    /* set dbCursor's token for my cursor */
    db_set_cursor_token(dbc, c->token);

    return DB_OK;
}
