#include "gis.h"
#include "local_proto.h"

double *vector (int nl, int nh)
{
    double *v;

    v=(double *)G_malloc((unsigned) (nh+1)*sizeof(double));
    return v;
}

double **matrix (int nrl, int nrh, int ncl, int nch)
{
    int i;
    double **m;

    m=(double **) G_malloc((unsigned) (nrh+1)*sizeof(double*));

    for(i=nrl;i<=nrh;i++) {
            m[i]=(double *) G_malloc((unsigned) (nch+1)*sizeof(double));
    }
    return m;
}

int free_vector (double *v, int nl, int nh)
{
    G_free(v);

    return 0;
}

int free_matrix (double **m, int nrl, int nrh, int ncl, int nch)
{
    int i;

    for(i=nrh;i>=nrl;i--) G_free(m[i]);
    G_free(m);

    return 0;
}
