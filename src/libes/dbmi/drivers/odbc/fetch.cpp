#include <dbmi.h>
#include "prototypes.h"
#include "odbc.h"
#include "globals.h"
#include "proto.h"

int read_text(SQLHSTMT statement, SQLUSMALLINT column, std::string &text,
              SQLLEN &length)
{
    text.clear();
    char buffer[MAX_CHAR_SIZE];
    SQLRETURN result;
    do
    {
        result = SQLGetData(statement, column, SQL_C_CHAR, buffer, sizeof(buffer), &length);
        if (!SQL_SUCCEEDED(result))
            return DB_FAILED;
        if (length == SQL_NULL_DATA)
            return DB_OK;
        text += buffer;
    } while (result == SQL_SUCCESS_WITH_INFO &&
             (length == SQL_NO_TOTAL || length >= static_cast<SQLLEN>(sizeof(buffer))));
    return DB_OK;
}

static SQLRETURN fetch_datetime(SQLHSTMT stmt, SQLUSMALLINT col, int sqltype,
                                dbValue *value, SQLLEN &length)
{
    SQLRETURN result = SQL_ERROR;
    switch (sqltype)
    {
    case DB_SQL_TYPE_DATE:
    {
        DATE_STRUCT date = {};
        result = SQLGetData(stmt, col, SQL_C_TYPE_DATE, &date, sizeof(date), &length);
        value->t.year = date.year;
        value->t.month = date.month;
        value->t.day = date.day;
        value->t.hour = 0;
        value->t.minute = 0;
        value->t.seconds = 0.0;
        break;
    }
    case DB_SQL_TYPE_TIME:
    {
        TIME_STRUCT time = {};
        result = SQLGetData(stmt, col, SQL_C_TYPE_TIME, &time, sizeof(time), &length);
        value->t.year = 0;
        value->t.month = 0;
        value->t.day = 0;
        value->t.hour = time.hour;
        value->t.minute = time.minute;
        value->t.seconds = time.second;
        break;
    }
    case DB_SQL_TYPE_TIMESTAMP:
    {
        TIMESTAMP_STRUCT timestamp = {};
        result = SQLGetData(stmt, col, SQL_C_TYPE_TIMESTAMP, &timestamp,
                            sizeof(timestamp), &length);
        value->t.year = timestamp.year;
        value->t.month = timestamp.month;
        value->t.day = timestamp.day;
        value->t.hour = timestamp.hour;
        value->t.minute = timestamp.minute;
        value->t.seconds = timestamp.second + timestamp.fraction / 1e9;
        break;
    }
    /*
    case DB_SQL_TYPE_INTERVAL:
        break;
    default:
        break;
    */
    }
    return result;
}

int db_driver_fetch(dbCursor *cn, int position, int *more)
{
    /* get cursor token */
    const dbToken token = db_get_cursor_token(cn);

    /* get the cursor by its token */
    cursor *c = static_cast<cursor *>(db_find_token(token));
    if (!c)
    {
        db_error("cursor not found");
        return DB_FAILED;
    }

    /* fetch on position */
    SQLSMALLINT orientation;
    switch (position)
    {
    case DB_NEXT:     orientation = SQL_FETCH_NEXT; break;
    case DB_CURRENT:  orientation = SQL_FETCH_RELATIVE; break;
    case DB_PREVIOUS: orientation = SQL_FETCH_PRIOR; break;
    case DB_FIRST:    orientation = SQL_FETCH_FIRST; break;
    case DB_LAST:     orientation = SQL_FETCH_LAST; break;
    default:
        return DB_FAILED;
    }

    const SQLRETURN fetched = orientation == SQL_FETCH_NEXT
        ? SQLFetch(c->stmt) : SQLFetchScroll(c->stmt, orientation, 0);
    *more = 0;
    if (fetched == SQL_NO_DATA)
        return DB_OK;
    if (!SQL_SUCCEEDED(fetched))
    {
        report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLFetch()");
        return DB_FAILED;
    }

    /* get the data out of the descriptor into the table */
    dbTable *table = db_get_cursor_table(cn);
    const int ncols = db_get_table_number_of_columns(table);
    std::string text;
    for (int col = 1; col <= ncols; ++col)
    {
        dbColumn *column = db_get_table_column(table, col - 1);
        dbValue *value = db_get_column_value(column);
        db_free_string(&value->s);

        const int sqltype = db_get_column_sqltype(column);
        SQLLEN length = 0;
        SQLRETURN result;
        switch (db_sqltype_to_Ctype(sqltype))
        {
        case DB_C_TYPE_INT:
            result = SQLGetData(c->stmt, col, SQL_C_SLONG, &value->i, sizeof(value->i), &length);
            break;
        case DB_C_TYPE_DOUBLE:
            result = SQLGetData(c->stmt, col, SQL_C_DOUBLE, &value->d, sizeof(value->d), &length);
            break;
        case DB_C_TYPE_DATETIME:
            result = fetch_datetime(c->stmt, col, sqltype, value, length);
            break;
        default:
            /* Read CHAR and VARCHAR through the same ODBC character conversion. */
            if (read_text(c->stmt, col, text, length) != DB_OK)
                result = SQL_ERROR;
            else if (length != SQL_NULL_DATA && db_set_string(&value->s, text.c_str()) != DB_OK)
                return DB_FAILED;
            else
                result = SQL_SUCCESS;
            break;
        }

        if (!SQL_SUCCEEDED(result))
        {
            report_odbc_error(SQL_HANDLE_STMT, c->stmt, "SQLGetData()");
            return DB_FAILED;
        }
        /* Is null? */
        value->isNull = length == SQL_NULL_DATA;
    }
    *more = 1;
    return DB_OK;
}
