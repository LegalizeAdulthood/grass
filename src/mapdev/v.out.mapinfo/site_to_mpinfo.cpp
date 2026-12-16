/*
*
*  THIS FUNCTION CONVERTS GRASS SITE DATA INTO MAPINFO IMPORT FORMAT
*
*  WRITTEN BY:
*  R.L. GLENN, USDA, NRCS, 09/27/95
*/

#include "gis.h"
#include "mapinfo_export.h"

void write_mapinfo_sites(FILE *sites, FILE *mif, FILE *mid)
{
    char *description;
    double east, north;

    /* Convert site coordinates and their full site-list descriptions. */
    const int warnings = G_suppress_warnings(1);
    while (G_get_site(sites, &east, &north, &description) > 0) {
        fputs("Point ", mif);
        write_mapinfo_vertices(mif, 1, &east, &north);
        fputs("    Symbol (49,0,12)\n", mif);
        write_mapinfo_label(mid, 0, description, false);
    }
    G_suppress_warnings(warnings);
}
