#ifndef GRASS_DBMI_STATEMENT_H
#define GRASS_DBMI_STATEMENT_H

#include "dbmi.h"
#include <cstddef>

/* Treat each input stream as one SQL statement, as the legacy tools do. */
inline int read_statement(FILE *input, dbString *statement)
{
    char buffer[1024];
    std::size_t size;
    while ((size = fread(buffer, 1, sizeof buffer - 1, input)) != 0)
    {
        buffer[size] = '\0';
        const int status = db_append_string(statement, buffer);
        if (status != DB_OK)
            return status;
    }
    if (ferror(input))
    {
        db_syserror("cannot read SQL statement");
        return DB_FAILED;
    }
    return DB_OK;
}

inline bool has_statement(dbString *statement)
{
    char first[2];
    return sscanf(db_get_string(statement), "%1s", first) == 1;
}

#endif
