#include "gis.h"
typedef struct
{
    int size;       /* size of filter matrix */
    int **matrix;   /* filter coefficient matrix */
    int **dmatrix;  /* divisor coefficient matrix */
    int divisor;    /* filter scale factor */
    int type;       /* sequential or parallel */
    int start;      /* starting corner */
} FILTER ;

#define PARALLEL 1
#define SEQUENTIAL 2
#define UL 1
#define UR 2
#define LL 3
#define LR 4

/* apply.cpp */
CELL apply_filter(FILTER *filter, CELL **box);
/* getfilt.cpp */
FILTER *get_filter(char *name, int *count, char *title);
/* perform.cpp */
int perform_filter(char *input, char *mapset, char *output, FILTER *filter,
                   int filter_count, int repeat);

#ifdef GRASS_ROWIO_H
/* execute.cpp */
int execute_filter(ROWIO *cache, int output, FILTER *filter, CELL *cell);
#endif
