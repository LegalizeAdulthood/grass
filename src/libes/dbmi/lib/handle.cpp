#include "dbmi.h"
#include <stdlib.h>

void
db_init_handle(dbHandle *handle)
{
    db_init_string (&handle->dbName);
    db_init_string (&handle->dbPath);
}

int
db_set_handle(dbHandle *handle, char *dbName, char *dbPath)
{
    int stat;

    stat = db_set_string (&handle->dbName, dbName);
    if (stat != DB_OK)
	return stat;
    stat = db_set_string (&handle->dbPath, dbPath);
    return stat;
}

char *
db_get_handle_dbname(dbHandle *handle)
{
    return db_get_string (&handle->dbName);
}

char *
db_get_handle_dbpath(dbHandle *handle)
{
    return db_get_string (&handle->dbPath);
}

void
db_free_handle(dbHandle *handle)
{
    db_free_string (&handle->dbName);
    db_free_string (&handle->dbPath);
}

void
db_free_handle_array(dbHandle *handle, int count)
{
    int i;

    if (handle)
    {
	for (i = 0; i < count; i++)
	    db_free_handle(&handle[i]);
	free(handle);
    }
}

dbHandle *
db_alloc_handle_array(int count)
{
    int i;
    dbHandle *handle;

    handle = (dbHandle *) db_calloc (count, sizeof(dbHandle));
    if (handle)
	for (i = 0; i < count; i++)
	    db_init_handle (&handle[i]);
    return handle;
}
