#include "matrixdefs.h"
#include "local_proto.h"

/*
 * m_copy: matrix equivalency (return a = b).
 */

int m_copy (MATRIX *a, MATRIX *b)
{
    int r, c;
    double *ap, *bp;

    if (!matrix_defined(b))
        return ortho_matrix_diagnostic("=: arg2 not defined\n");

    r = b->nrows;
    a->nrows = b->nrows;
    a->ncols = b->ncols;
    while (r--)
    {
        c = b->ncols;
        ap = &(a->x[r][0]);
        bp = &(b->x[r][0]);
        while (c--)
            *ap++ = *bp++;
    }

    return 1;
}
