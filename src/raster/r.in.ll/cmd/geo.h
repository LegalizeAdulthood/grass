#include "gis.h"
#include "rowio.h"
struct GEO
{
    double lon;
    double lat;
    double lat_res;
    double lon_res;
    int ncols;
    int nrows;
    int bpc;
    int sflag;
    double a,e;	/* spheroid parameters */
};

/* geo_value.c */
int geo_value(double lat, double lon, struct GEO *geo, ROWIO *rows);

/* getargs.c */
int getargs(int argc, char *argv[], struct GEO *geo, char **input, char **output);
/* row_col.c */
int row_col(struct GEO *geo, double lat, double lon, int *row, int *col);
