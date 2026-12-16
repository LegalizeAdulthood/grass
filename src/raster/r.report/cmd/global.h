#ifndef GLOBAL
# define GLOBAL extern
# define INIT(x)
#else
# define INIT(x) = x
#endif

#include "gis.h"

GLOBAL struct Cell_head window ;

#define LAYER struct _layer_
GLOBAL LAYER
{
    char *name;
    char *mapset;
    struct Categories labels;
    int nlen;               /* num chars of largest cat when printed */
    int clen;               /* num chars for cat label when printed */
} *layers INIT(NULL);
GLOBAL int nlayers INIT(0);

#define GSTATS struct _gstats_
GLOBAL GSTATS
{
    CELL *cats;
    double area;
    long count;
} *Gstats INIT(NULL);
GLOBAL int nstats INIT(0);

#define MAX_UNITS 10
#define UNITS struct _units_
GLOBAL UNITS
{
    double factor;
    int type;
    int len;
    int dp;
    int eformat;
    const char *label[2];
}unit[MAX_UNITS];
GLOBAL int nunits INIT(0);

#define DEFAULT_PAGE_LENGTH 0
#define DEFAULT_PAGE_WIDTH  79
GLOBAL int page_width INIT(DEFAULT_PAGE_WIDTH);
GLOBAL int page_length INIT(DEFAULT_PAGE_LENGTH);
GLOBAL int masking INIT(1);
GLOBAL int use_formfeed INIT(0);
GLOBAL int nlines INIT(0);
GLOBAL int with_headers INIT(1);
GLOBAL int verbose INIT(1);
GLOBAL int e_format INIT(0);
GLOBAL int no_nulls INIT(0);
GLOBAL int no_nulls_all INIT(0);

GLOBAL char *stats_file;
GLOBAL char *no_data_str;
GLOBAL int stats_flag INIT(0);
GLOBAL int nsteps, cat_ranges, as_int;
GLOBAL int *is_fp INIT(NULL);
GLOBAL DCELL *DMAX INIT(NULL), *DMIN INIT(NULL);

GLOBAL int maskfd;
GLOBAL CELL *mask;
GLOBAL CELL NULL_CELL;
/* format.c */
int format_parms(double value, int *width, int *decimals, int *scientific, int option);
int scient_format(double value, char *buffer, int width, int decimals);
int format_double(double value, char *buffer, int width, int decimals);
/* header.c */
int header(int first_unit, int last_unit);
int divider(const char *edge);
int trailer(void);
int newline(void);
int lcr(const char *left, const char *center, const char *right, char *buffer, int width);
/* label.c */
const char *print_label(const char *text, int width, int print, int spacing, int fill);
/* main.c */
int main(int argc, char *argv[]);
/* maskinfo.c */
char *maskinfo(void);
/* parse.c */
int parse_command_line(int argc, char *argv[]);
int parse_units(char *text);
int parse_layer(char *name);
int match(const char *text, const char *key, int min);
/* prt_report.c */
int print_report(int first_unit, int last_unit);
int construct_val_str(int layer, CELL *category, char *text);
char *construct_cat_label(int layer, CELL category);
/* prt_unit.c */
int print_unit(int unit_index, int stats_index, int layer);
/* report.c */
int report(void);
/* stats.c */
int get_stats(const char *report_program);
/* sums.c */
double area_sum(int *stats_index, int layer);
long count_sum(int *stats_index, int layer);
int same_cats(int left, int right, int layer);

GLOBAL char fs[2];
GLOBAL struct Categories *labels INIT(NULL) ;
#define EVERYTHING 0
#define REPORT_ONLY 1
#define STATS_ONLY 2

#define ACRES		1
#define HECTARES	2
#define SQ_MILES	3
#define PERCENT_COVER	4
#define CELL_COUNTS	5
#define SQ_METERS	6
#define SQ_KILOMETERS	7
