#include "dbmi.h"
#include <dbmi/macros.h>

int db_send_index(dbIndex *index)
{
    int i;

    DB_SEND_STRING (&index->indexName);
    DB_SEND_STRING (&index->tableName);
    DB_SEND_CHAR (index->unique);

    DB_SEND_INT (index->numColumns);

    for (i = 0; i < index->numColumns; i++)
    {
	DB_SEND_STRING (&index->columnNames[i]);
    }

    return DB_OK;
}

int
db_send_index_array(dbIndex *list, int count)
{
    int i;

    DB_SEND_INT (count);
    for (i = 0; i < count; i++)
    {
	DB_SEND_INDEX(&list[i]);
    }
    return DB_OK;
}

static int
receive_index(dbIndex *index)
{
    int i,ncols;

    DB_RECV_STRING (&index->indexName);
    DB_RECV_STRING (&index->tableName);
    DB_RECV_CHAR (&index->unique);

    DB_RECV_INT (&ncols);
    if (ncols < 0)
    {
        db_protocol_error();
        return DB_PROTOCOL_ERR;
    }

    if (db_alloc_index_columns (index, ncols) != DB_OK)
	return db_get_error_code();

    for (i = 0; i < ncols; i++)
    {
	DB_RECV_STRING (&index->columnNames[i]);
    }

    return DB_OK;
}

int db_recv_index(dbIndex *index)
{
    db_init_index(index);
    const int status = receive_index(index);
    if (status != DB_OK)
        db_free_index(index);
    return status;
}

int db_recv_index_array(dbIndex **list, int *count)
{
    *list = nullptr;
    *count = 0;
    int length;
    DB_RECV_INT(&length);
    if (length < 0)
    {
        db_protocol_error();
        return DB_PROTOCOL_ERR;
    }

    dbIndex *decoded = db_alloc_index_array(length);
    if (!decoded)
        return DB_MEMORY_ERR;
    for (int index = 0; index < length; ++index)
    {
        const int status = db_recv_index(&decoded[index]);
        if (status != DB_OK)
        {
            db_free_index_array(decoded, length);
            return status;
        }
    }
    *list = decoded;
    *count = length;
    return DB_OK;
}
