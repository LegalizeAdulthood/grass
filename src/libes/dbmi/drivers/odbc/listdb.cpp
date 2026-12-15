#include <dbmi.h>
#include "prototypes.h"
#include "odbc.h"
#include "globals.h"
#include "proto.h"
#include <utility>
#include <vector>

int db_driver_list_databases(dbString *dbpath, int npaths, dbHandle **dblist, int *dbcount)
{
    *dblist = nullptr;
    *dbcount = 0;

    SQLHENV environment = SQL_NULL_HENV;
    if (open_environment(&environment) != DB_OK)
        return DB_FAILED;

    std::vector<std::pair<std::string, std::string>> sources;
    SQLCHAR name[SQL_MAX_DSN_LENGTH + 1];
    SQLCHAR description[SQL_MAX_MESSAGE_LENGTH];
    SQLUSMALLINT direction = SQL_FETCH_FIRST;
    SQLRETURN result;
    while (SQL_SUCCEEDED(result = SQLDataSources(environment, direction, name, sizeof(name),
                                                 nullptr, description, sizeof(description), nullptr)))
    {
        sources.emplace_back(reinterpret_cast<char *>(name), reinterpret_cast<char *>(description));
        direction = SQL_FETCH_NEXT;
    }

    if (result != SQL_NO_DATA)
        report_odbc_error(SQL_HANDLE_ENV, environment, "SQLDataSources()");
    SQLFreeHandle(SQL_HANDLE_ENV, environment);
    if (result != SQL_NO_DATA)
        return DB_FAILED;

    const int count = static_cast<int>(sources.size());
    if (!count)
        return DB_OK;

    dbHandle *list = db_alloc_handle_array(count);
    if (!list)
    {
        report_error("db_alloc_handle_array()");
        return DB_FAILED;
    }
    for (int index = 0; index < count; ++index)
    {
        if (db_set_handle(&list[index], sources[index].first.data(),
                          sources[index].second.data()) != DB_OK)
        {
            report_error("db_set_handle()");
            db_free_handle_array(list, count);
            return DB_FAILED;
        }
    }
    *dblist = list;
    *dbcount = count;
    return DB_OK;
}
