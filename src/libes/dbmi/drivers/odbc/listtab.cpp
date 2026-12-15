#include <dbmi.h>
#include "prototypes.h"
#include "odbc.h"
#include "globals.h"
#include "proto.h"
#include <vector>

int db_driver_list_tables(dbString **tlist, int *tcount, int system)
{
    *tlist = nullptr;
    *tcount = 0;

    /* allocate cursor */
    cursor *c = alloc_cursor();
    if (!c)
        return DB_FAILED;

    /* Execute SQL */
    SQLCHAR systemTypes[] = "SYSTEM TABLE";
    SQLCHAR userTypes[] = "TABLE, VIEW";
    SQLRETURN result = SQLTables(c->stmt, nullptr, 0, nullptr, 0, nullptr, 0,
                                 system ? systemTypes : userTypes, SQL_NTS);
    if (!SQL_SUCCEEDED(result))
    {
        report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLTables()");
        free_cursor(c);
        return DB_FAILED;
    }

    /* WARNING: after SQLTables(), SQLRowCount() doesn't sets number of rows
     * to number of tables! ODBC developers said, this is correct. */
    /* Get table names and count rows in a single forward pass. */
    std::vector<std::string> names;
    std::string name;
    while (SQL_SUCCEEDED(result = SQLFetch(c->stmt)))
    {
        SQLLEN length = 0;
        if (read_text(c->stmt, 3, name, length) != DB_OK)
        {
            report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLGetData()");
            free_cursor(c);
            return DB_FAILED;
        }
        names.push_back(length == SQL_NULL_DATA ? "Unknown" : name);
    }

    if (result != SQL_NO_DATA)
        report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLFetch()");
    free_cursor(c);
    if (result != SQL_NO_DATA)
        return DB_FAILED;

    const int count = static_cast<int>(names.size());
    if (!count)
        return DB_OK;
    dbString *list = db_alloc_string_array(count);
    if (!list)
        return DB_FAILED;
    for (int index = 0; index < count; ++index)
    {
        if (db_set_string(&list[index], names[index].c_str()) != DB_OK)
        {
            db_free_string_array(list, count);
            return DB_FAILED;
        }
    }
    *tlist = list;
    *tcount = count;
    return DB_OK;
}
