#include <stdlib.h>
#include <string.h>
#include "gis.h"
#include "site.h"
#include "raster.h"
#include "display.h"

#ifndef GLOBAL
#define GLOBAL extern
#endif

#define MAXSITES 25000


GLOBAL char **site;
GLOBAL int nsites;
GLOBAL int *Snum;
GLOBAL Site ***CurSites;


/* loadsites.c */
int load_sites(int index, int verbose);
int site_mem(Site *site);
int compress_cached_site(Site *site);
int free_cached_sites(void);
Site *closest_site(int index, double east, double north);
/* what.c */
int what(double east, double north, int width, int mapset_width);

