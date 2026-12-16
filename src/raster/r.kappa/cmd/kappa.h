#ifndef GLOBAL
# define GLOBAL extern
# define INIT(x)
#else
# define INIT(x)=x
#endif

#include "gis.h"
#include <math.h>

GLOBAL struct Cell_head window;
GLOBAL int verbose INIT(0);

GLOBAL char *maps[2];
GLOBAL char *output;
GLOBAL char *title;
GLOBAL long *matr;
GLOBAL long *rlst;
GLOBAL int ncat;


#define LAYER struct _layer_
GLOBAL LAYER
{
    char *name;
    char *mapset;
    struct Categories labels;
} *layers INIT(NULL);
GLOBAL int nlayers INIT(0);

#define GSTATS struct _gstats_
GLOBAL GSTATS
{
    long *cats;
    long count;
} *Gstats INIT(NULL);
GLOBAL int nstats INIT(0);

void stats(const char *program);
void prn_header(void);
void prn_error_mat(int columns, int no_header);
void calc_kappa(void);
void prt_label(void);
char *maskinfo(void);
long count_sum(int *statistic, int layer);
int collapse(long *categories, int count);
