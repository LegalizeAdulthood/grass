#ifndef V_CIRCLE_H
#define V_CIRCLE_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Vect.h"
#include "gis.h"
#include "site.h"

#define DEBUG

/*---------------------typedefs*/

typedef struct {
    double x,y;
    double z;
}circlesite;




/*--------------------functions */

/*support.c*/
int Date(char *buffer, size_t size);
int readsites(FILE *input, int all, int verbose, int field, circlesite **points);

/*circling.c*/
int circling(circlesite *points, int count, struct Map_info *map, double units);





#endif /*V_CIRCLE_H*/
