#include <dbmi.h>
#include "prototypes.h"
#include "odbc.h"
#include "globals.h"
#include "proto.h"

int db_driver_execute_immediate(dbString *sql)
{
    /* allocate cursor */
    cursor *c = alloc_cursor();
    if (!c)
        return DB_FAILED;

    char *statement = db_get_string(sql);
    const SQLRETURN result = SQLExecDirect(
        c->stmt, reinterpret_cast<SQLCHAR *>(statement), SQL_NTS);
    if (!SQL_SUCCEEDED(result) && result != SQL_NO_DATA)
        report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLExecDirect()", statement);

    free_cursor(c);
    return SQL_SUCCEEDED(result) || result == SQL_NO_DATA ? DB_OK : DB_FAILED;
}
