#include "dbmi.h"
#include <dbmi/macros.h>
#include <cstdlib>
#include <utility>

int db_send_table_definition(dbTable *table)
{
    int i;

    DB_SEND_INT (table->numColumns);

    for (i = 0; i < table->numColumns; i++)
    {
	DB_SEND_COLUMN_DEFINITION (&table->columns[i]);
    }
    DB_SEND_STRING (&table->tableName);
    DB_SEND_STRING (&table->description);

    DB_SEND_INT (table->insert);
    DB_SEND_INT (table->delete_privilege);

    return DB_OK;
}

static int receive_table_definition(dbTable *t)
{
    int i;

    for (i = 0; i < t->numColumns; i++)
    {
	DB_RECV_COLUMN_DEFINITION (&t->columns[i]);
    }
    DB_RECV_STRING (&t->tableName);
    DB_RECV_STRING (&t->description);

    DB_RECV_INT (&t->insert);
    DB_RECV_INT (&t->delete_privilege);

    return DB_OK;
}

int db_recv_table_definition(dbTable **table)
{
    *table = nullptr;
    int ncols;
    DB_RECV_INT(&ncols);
    if (ncols < 0)
    {
        db_protocol_error();
        return DB_PROTOCOL_ERR;
    }

    dbTable *decoded = db_alloc_table(ncols);
    if (!decoded)
        return DB_MEMORY_ERR;
    const int status = receive_table_definition(decoded);
    if (status != DB_OK)
    {
        db_free_table(decoded);
        return status;
    }
    *table = decoded;
    return DB_OK;
}

int
db_send_table_data(dbTable *table)
{
    int i,ncols;

    ncols = table->numColumns;
    DB_SEND_INT (ncols);
    for (i = 0; i < ncols; i++)
    {
	DB_SEND_COLUMN_VALUE (db_get_table_column(table,i));
    }

    return DB_OK;
}

int db_recv_table_data(dbTable *table)
{
    int count;
    DB_RECV_INT(&count);
    if (count != table->numColumns)
    {
        db_error("fetch: table has wrong number of columns");
        return DB_FAILED;
    }
    if (!count)
        return DB_OK;

    dbValue *decoded = static_cast<dbValue *>(db_calloc(count, sizeof(dbValue)));
    if (!decoded)
        return DB_MEMORY_ERR;
    int status = DB_OK;
    for (int index = 0; status == DB_OK && index < count; ++index)
    {
        db_init_string(&decoded[index].s);
        const int type = db_sqltype_to_Ctype(table->columns[index].sqlDataType);
        status = db_recv_value(&decoded[index], type);
    }
    for (int index = 0; index < count; ++index)
    {
        if (status == DB_OK)
            std::swap(decoded[index], table->columns[index].value);
        db_free_string(&decoded[index].s);
    }
    std::free(decoded);
    return status;
}
