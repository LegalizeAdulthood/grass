#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include "dbmi.h"

char *
db_store(const char *s)
{
    char *a;

    const size_t size = strlen(s) + 1;
    if (size > INT_MAX)
    {
        db_memory_error();
        return nullptr;
    }
    a = static_cast<char *>(db_malloc(static_cast<int>(size)));
    if (a)
	strcpy (a, s);
    return a;
}

void *
db_malloc(int n)
{
    void *s;

    if (n <= 0)
	n = 1;
    s = malloc((unsigned int) n);
    if (s == NULL)
	db_memory_error ();
    return s;
}

void *
db_calloc(int n, int m)
{
    void *s;

    if (n <= 0)
	n = 1;
    if (m <= 0)
	m = 1;
    s = calloc((unsigned int) n, (unsigned int) m);
    if (s == NULL)
	db_memory_error ();
    return s;
}

void *
db_realloc(void *s, int n)
{
    if (n <= 0)
	n = 1;
    if(s == NULL)
	s = malloc((unsigned int) n);
    else
	s = realloc (s, (unsigned int) n);
    if (s == NULL)
	db_memory_error ();
    return s;
}
