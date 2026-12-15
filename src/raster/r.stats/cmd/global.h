#include "gis.h"

#ifndef GLOBAL
# define GLOBAL extern
# define INIT(x)
#else
# define INIT(x) =(x)
#endif

GLOBAL char * no_data_str;
GLOBAL int nfiles;
GLOBAL int nrows;
GLOBAL int ncols, no_nulls INIT(0), no_nulls_all INIT(0);
GLOBAL int nsteps, cat_ranges, raw, as_int;
GLOBAL int *is_fp INIT(NULL);
GLOBAL DCELL *DMAX INIT(NULL), *DMIN INIT(NULL);

GLOBAL CELL NULL_CELL;
GLOBAL char fs[2];
GLOBAL struct Categories *labels INIT(NULL);

/* cell_stats.c */
int cell_stats(int descriptors[], int verbose, int percentages, int counts,
               int areas, int with_labels, char *format);
/* raw_stats.c */
int raw_stats(int descriptors[], int verbose, int coordinates, int indices,
              int with_labels);
/* stats.c */
int initialize_cell_stats(int count);
int allocate_values(void);
struct Node *NewNode(double area);
int update_cell_stats(CELL **cells, int columns, double area);
int node_compare(const void *left, const void *right);
int sort_cell_stats(void);
int print_node_count(void);
int print_cell_stats(char *format, int percentages, int counts, int areas,
                     int with_labels, char *null_text);
