#include <cstdio>
#include "local_proto.h"

/* Report the matrix error and return zero to the caller. */
int ortho_matrix_diagnostic(const char *message)
{
    fprintf(stderr, "%s", message);
    return 0;
}
