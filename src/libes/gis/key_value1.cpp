#include <climits>
#include <cstdlib>
#include <cstring>
#include <limits>
#include "gis.h"

struct Key_Value *G_create_key_value(void)
{
    struct Key_Value *kv = static_cast<struct Key_Value *>(malloc(sizeof *kv));
    if (kv)
    {
        kv->nitems = 0;
        kv->nalloc = 0;
        kv->key = nullptr;
        kv->value = nullptr;
    }
    return kv;
}

static char *copy_text(const char *text)
{
    const size_t length = strlen(text) + 1;
    char *copy = static_cast<char *>(malloc(length));
    if (copy)
        memcpy(copy, text, length);
    return copy;
}

static bool reserve_key_values(struct Key_Value *kv)
{
    if (kv->nitems < kv->nalloc)
        return true;
    if (kv->nalloc > INT_MAX / 2)
        return false;

    const int capacity = kv->nalloc ? kv->nalloc * 2 : 8;
    if (static_cast<size_t>(capacity) >
        std::numeric_limits<size_t>::max() / sizeof *kv->key)
        return false;

    const size_t bytes = static_cast<size_t>(capacity) * sizeof *kv->key;
    char **keys = static_cast<char **>(malloc(bytes));
    char **values = static_cast<char **>(malloc(bytes));
    if (!keys || !values)
    {
        free(keys);
        free(values);
        return false;
    }

    if (kv->nitems)
    {
        const size_t used = static_cast<size_t>(kv->nitems) * sizeof *kv->key;
        memcpy(keys, kv->key, used);
        memcpy(values, kv->value, used);
    }
    free(kv->key);
    free(kv->value);
    kv->key = keys;
    kv->value = values;
    kv->nalloc = capacity;
    return true;
}

/* if key has spaces in it, this will break the logic 
 * so rule is: NO SPACES IN key
 * returns 0 - no memory
 *         1 - ok, but key was NULL or "" so ignored
 *         2 - ok
 */
int G_set_key_value(const char *key, const char *value, struct Key_Value *kv)
{
    if (!key)
        return 1;

    char *copy = value && *value ? copy_text(value) : nullptr;
    if (value && *value && !copy)
        return 0;

    for (int index = 0; index < kv->nitems; ++index)
    {
        if (strcmp(key, kv->key[index]) == 0)
        {
            free(kv->value[index]);
            kv->value[index] = copy;
            return 2;
        }
    }

    char *new_key = copy_text(key);
    if (!new_key || !reserve_key_values(kv))
    {
        free(new_key);
        free(copy);
        return 0;
    }

    kv->key[kv->nitems] = new_key;
    kv->value[kv->nitems] = copy;
    ++kv->nitems;
    return 2;
}

char *G_find_key_value(const char *key, struct Key_Value *kv)
{
    for (int index = 0; index < kv->nitems; ++index)
        if (strcmp(key, kv->key[index]) == 0)
            return kv->value[index] && kv->value[index][0] ? kv->value[index] : nullptr;
    return nullptr;
}

int G_free_key_value(struct Key_Value *kv)
{
    for (int index = 0; index < kv->nitems; ++index)
    {
        free(kv->key[index]);
        free(kv->value[index]);
    }
    free(kv->key);
    free(kv->value);
    kv->nitems = 0; /* just for safe measure */
    kv->nalloc = 0;
    free(kv);
    return 0;
}
