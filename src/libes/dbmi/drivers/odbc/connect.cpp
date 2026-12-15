#include <cstdint>
#include <dbmi.h>
#include "odbc.h"
#include "globals.h"
#include "proto.h"

int open_environment(SQLHENV *environment)
{
    /* Allocate Environment handle and register version */
    if (!SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, environment)))
    {
        report_error("SQLAllocHandle()");
        return DB_FAILED;
    }

    SQLPOINTER version = reinterpret_cast<SQLPOINTER>(static_cast<std::intptr_t>(SQL_OV_ODBC3));
    if (!SQL_SUCCEEDED(SQLSetEnvAttr(*environment, SQL_ATTR_ODBC_VERSION, version, 0)))
    {
        report_odbc_error(SQL_HANDLE_ENV, *environment, "SQLSetEnvAttr()");
        SQLFreeHandle(SQL_HANDLE_ENV, *environment);
        *environment = SQL_NULL_HENV;
        return DB_FAILED;
    }
    return DB_OK;
}

int open_connection()
{
    if (open_environment(&ODenvi) != DB_OK)
        return DB_FAILED;

    /* Allocate connection handle */
    if (!SQL_SUCCEEDED(SQLAllocHandle(SQL_HANDLE_DBC, ODenvi, &ODconn)))
    {
        report_odbc_error(SQL_HANDLE_ENV, ODenvi, "SQLAllocHandle()");
        close_connection();
        return DB_FAILED;
    }

    /* Set timeout */
    SQLPOINTER timeout = reinterpret_cast<SQLPOINTER>(static_cast<std::intptr_t>(5));
    SQLSetConnectAttr(ODconn, SQL_LOGIN_TIMEOUT, timeout, 0);
    return DB_OK;
}

int close_connection()
{
    if (ODconn != SQL_NULL_HDBC)
        SQLFreeHandle(SQL_HANDLE_DBC, ODconn);
    if (ODenvi != SQL_NULL_HENV)
        SQLFreeHandle(SQL_HANDLE_ENV, ODenvi);
    ODconn = SQL_NULL_HDBC;
    ODenvi = SQL_NULL_HENV;
    return DB_OK;
}
