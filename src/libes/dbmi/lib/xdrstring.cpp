#include <dbmi/xdr.h>

#include <climits>
#include <cstring>

int db_send_string_array(dbString *a, int count)
{
    if (count < 0 || (count > 0 && !a))
        return grass_dbmi::protocol_error();
    int status = db_send_int(count);
    for (int index = 0; status == DB_OK && index < count; ++index)
        status = db_send_string(&a[index]);
    return status;
}

/* note: dbString *a; ...(...,&a...) */
int db_recv_string_array(dbString **a, int *n)
{
    *n = 0;
    *a = nullptr;
    int count;
    int status = db_recv_int(&count);
    if (status != DB_OK)
        return status;
    if (count < 0)
        return grass_dbmi::protocol_error();

    dbString *strings = db_alloc_string_array(count);
    if (!strings)
        return DB_MEMORY_ERR;
    for (int index = 0; index < count; ++index)
    {
        status = db_recv_string(&strings[index]);
        if (status != DB_OK)
        {
            db_free_string_array(strings, count);
            return status;
        }
    }
    *n = count;
    *a = strings;
    return DB_OK;
}

int db_send_Cstring(const char *s)
{
    if (!s)
        s = "";  /* can't send a NULL string */
    const std::size_t size = std::strlen(s);
    FILE *stream = grass_dbmi::send_stream();
    if (!stream || size >= INT_MAX)
        return grass_dbmi::protocol_error();

    const std::int32_t length = static_cast<std::int32_t>(size);
    /* DBMI sends the buffer size including NUL, then the XDR string. */
    return grass_dbmi::finish_send(grass_xdr::write_integer(stream, length + 1) &&
                                  grass_xdr::write_integer(stream, length) &&
                                  grass_xdr::write_opaque(stream, s, size));
}

int db_send_string(dbString *x)
{
    return db_send_Cstring(db_get_string(x));
}

/*
 * Read a string from the transport. Return DB_OK, DB_MEMORY_ERR or
 * DB_PROTOCOL_ERR. Keep the caller's string intact if the read fails.
 * The caller must initialize x with db_init_string().
 */
int db_recv_string(dbString *x)
{
    FILE *stream = grass_dbmi::receive_stream();
    std::int32_t capacity, length;
    if (!stream || !grass_xdr::read_integer(stream, capacity) ||
        !grass_xdr::read_integer(stream, length) ||
        length < 0 || length >= capacity)
        return grass_dbmi::protocol_error();

    dbString decoded;
    db_init_string(&decoded);
    const int status = db_enlarge_string(&decoded, length + 1);
    if (status != DB_OK)
        return status;

    char *value = db_get_string(&decoded);
    if (!grass_xdr::read_opaque(stream, value, static_cast<std::size_t>(length)))
    {
        db_free_string(&decoded);
        return grass_dbmi::protocol_error();
    }
    value[length] = '\0';

    db_free_string(x);
    *x = decoded;
    return DB_OK;
}
