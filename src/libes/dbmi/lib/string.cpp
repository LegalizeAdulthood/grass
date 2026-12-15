#include "dbmi.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>

static char empty_string[] = "";

void db_init_string(dbString *x)
{
    x->string = empty_string;
    x->nalloc = 0;
}

/* Insert a string by copying its contents or borrowing the caller's buffer.
 * Return DB_OK or DB_MEMORY_ERR.
 */
int db_set_string(dbString *x, const char *s)
{
    if (!s)
        s = "";
    const size_t size = strlen(s) + 1;
    if (size > INT_MAX)
    {
        db_memory_error();
        return DB_MEMORY_ERR;
    }

    if (x->nalloc < static_cast<int>(size))
    {
        char *copy = db_store(s);
        if (!copy)
            return DB_MEMORY_ERR;
        db_free_string(x);
        x->string = copy;
        x->nalloc = static_cast<int>(size);
    }
    else
        memmove(x->string, s, size);
    return DB_OK;
}

int db_set_string_no_copy(dbString *x, char *s)
{
    if (!s)
        return db_set_string(x, nullptr);
    if (s != x->string)
    {
        db_free_string(x);
        x->string = s;
        x->nalloc = -1;
    }
    return DB_OK;
}

unsigned int db_sizeof_string(dbString *x)
{
    return x->nalloc > 0 ? static_cast<unsigned int>(x->nalloc) : 0;
}

int db_zero_string(dbString *x)
{
    db_zero(x->string, static_cast<int>(db_sizeof_string(x)));
    return DB_OK;
}

int db_enlarge_string(dbString *x, int len)
{
    if (len <= x->nalloc)
        return DB_OK;

    const bool owned = x->nalloc > 0;
    const size_t existing_size = strlen(x->string) + 1;
    if (existing_size > INT_MAX)
    {
        db_memory_error();
        return DB_MEMORY_ERR;
    }
    if (len < static_cast<int>(existing_size))
        len = static_cast<int>(existing_size);

    char *buffer = static_cast<char *>(db_realloc(owned ? x->string : nullptr, len));
    if (!buffer)
        return DB_MEMORY_ERR;
    if (!owned)
        memcpy(buffer, x->string, existing_size);
    x->string = buffer;
    x->nalloc = len;
    return DB_OK;
}

char *db_get_string(dbString *x)
{
    return x->string;
}

void db_free_string(dbString *x)
{
    if (x->nalloc > 0)
        free(x->string);
    db_init_string(x);
}

void db_free_string_array(dbString *a, int n)
{
    if (a)
    {
        for (int index = 0; index < n; ++index)
            db_free_string(&a[index]);
        free(a);
    }
}

dbString *db_alloc_string_array(int count)
{
    if (count < 0)
        count = 0;
    dbString *a = static_cast<dbString *>(db_calloc(count, sizeof(dbString)));
    if (a)
    {
        for (int index = 0; index < count; ++index)
            db_init_string(&a[index]);
    }
    return a;
}

int db_append_string(dbString *x, const char *s)
{
    const size_t start = strlen(x->string);
    const size_t suffix_size = strlen(s) + 1;
    if (start > INT_MAX || suffix_size > INT_MAX - start)
    {
        db_memory_error();
        return DB_MEMORY_ERR;
    }
    const int len = static_cast<int>(start + suffix_size);
    if (x->nalloc >= len)
        memmove(x->string + start, s, suffix_size);
    else
    {
        char *buffer = static_cast<char *>(db_malloc(len));
        if (!buffer)
            return DB_MEMORY_ERR;
        memcpy(buffer, x->string, start);
        memcpy(buffer + start, s, suffix_size);
        db_free_string(x);
        x->string = buffer;
        x->nalloc = len;
    }
    return DB_OK;
}

int db_copy_string(dbString *dst, dbString *src)
{
    return db_set_string(dst, db_get_string(src));
}
