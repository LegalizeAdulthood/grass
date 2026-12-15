#include "dbmi.h"
#include <climits>

/* these routines manage a mapping between tokens (ints) and memory addresses */

static dbAddress *list = nullptr;
static dbToken count = 0;

dbAddress 
db_find_token(dbToken token)
{
    if (token >= 0 && token < count)
	return list[token];
    return (nullptr);
}

void
db_drop_token(dbToken token)
{
    if (token >= 0 && token < count)
	list[token] = nullptr;
}

dbToken
db_new_token(dbAddress address)
{
    dbToken token;
    dbAddress *p;

    for (token = 0; token < count; token++)
	if (list[token] == nullptr)
	{
	    list[token] = address;
	    return token;
	}
    
    if (count >= INT_MAX / static_cast<int>(sizeof(*list)))
    {
        db_memory_error();
        return -1;
    }
    p = static_cast<dbAddress *>(db_realloc(list, sizeof(*list) * (count + 1)));
    if (p == NULL)
	return -1;
    
    list = p;
    token = count++;
    list[token] = address;
    return (token);
}
