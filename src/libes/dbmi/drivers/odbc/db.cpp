#include "gis.h"
#include <dbmi.h>
#include "prototypes.h"
#include "odbc.h"
#include "globals.h"
#include "proto.h"

int db_driver_open_database(dbHandle *handle)
{
    /* Open connection */
    if (open_connection() != DB_OK)
        return DB_FAILED;

    dbConnection connection = {};
    db_get_connection(&connection);
    char *name = db_get_handle_dbname(handle);

    /* if name is empty use connection.databaseName */
    if (!*name)
        name = connection.databaseName;

    /* Connect to the datasource */
    const SQLRETURN result = SQLConnect(
        ODconn, reinterpret_cast<SQLCHAR *>(name), name ? SQL_NTS : 0,
        reinterpret_cast<SQLCHAR *>(connection.user), connection.user ? SQL_NTS : 0,
        reinterpret_cast<SQLCHAR *>(connection.password), connection.password ? SQL_NTS : 0);
    if (!SQL_SUCCEEDED(result))
    {
        report_odbc_error(SQL_HANDLE_DBC, ODconn, "SQLConnect()");
        close_connection();
        return DB_FAILED;
    }
    return DB_OK;
}

int db_driver_close_database()
{
    if (ODconn != SQL_NULL_HDBC)
        SQLDisconnect(ODconn);
    return close_connection();
}
