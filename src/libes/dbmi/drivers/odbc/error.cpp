#include <dbmi.h>
#include "odbc.h"
#include "globals.h"
#include "proto.h"
#include <stdio.h>

void
report_error(const char *err)
{
    const std::string message = std::string("DBMI-ODBC driver error: ") + err;
    db_error(message.c_str());
}

void report_odbc_error(SQLSMALLINT type, SQLHANDLE handle, const char *operation,
                       const char *statement)
{
    SQLCHAR detail[OD_MSG] = {};
    SQLINTEGER code = 0;
    char message[DB_MSG];

    SQLGetDiagRec(type, handle, 1, nullptr, &code, detail, sizeof(detail), nullptr);
    if (statement)
        snprintf(message, sizeof(message), "%s:\n%s\n%s (%ld)\n", operation,
                 statement, reinterpret_cast<const char *>(detail), static_cast<long>(code));
    else
        snprintf(message, sizeof(message), "%s:\n%s (%ld)\n", operation,
                 reinterpret_cast<const char *>(detail), static_cast<long>(code));
    report_error(message);
}
