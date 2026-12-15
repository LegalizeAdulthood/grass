#ifndef GRASS_READSITES_H
#define GRASS_READSITES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "gis.h"
#include "site.h"

/*---------------------typedefs*/

struct zstruct
{
  double x, y, z;
};
typedef struct zstruct Z;
  
/*--------------------functions */
#ifdef __cplusplus
extern "C" {
#endif
int G_readsites(FILE *stream, int all, int verbose, int field, struct Cell_head *region, Z **sites);
#ifdef __cplusplus
}
#endif

#endif
