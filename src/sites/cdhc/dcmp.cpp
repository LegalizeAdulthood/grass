#include "cdhc.h"

int dcmp(const void *first, const void *second)
{
    const double *i = static_cast<const double *>(first);
    const double *j = static_cast<const double *>(second);
    if (*i < *j)
        return  -1;

    if (*i > *j)
        return 1;

    return 0;
}
