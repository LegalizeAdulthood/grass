#ifndef GLOBAL
# define GLOBAL extern
# define INIT(x)
#else
# define INIT(x) = x
#endif

#include "gis.h"
#include <cstdlib>

GLOBAL struct Cell_head window ;

#define LAYER struct _layer_
struct _layer_
{
    char *name;
    char *mapset;
    struct Categories labels;
    int nlen;               /* num chars of largest cat when printed */
    int clen;               /* num chars for cat label when printed */
    int type;               /* type of vector area, line, or site */
};
GLOBAL LAYER *layers INIT(NULL);
GLOBAL int nlayers INIT(0);

#define GSTATS struct _gstats_
struct _gstats_
{
    long *cats;
    double area;
    double length;
    long count;
};
GLOBAL GSTATS *Gstats INIT(NULL);
GLOBAL int nstats INIT(0);

#define MAX_UNITS 10
#define UNITS struct _units_
struct _units_
{
    double factor;
    int type;
    int len;
    int dp;
    int eformat;
    const char *label[2];
};
GLOBAL UNITS unit[MAX_UNITS];
GLOBAL int nunits INIT(0);

#define DEFAULT_PAGE_LENGTH 0
#define DEFAULT_PAGE_WIDTH  79
GLOBAL int page_width INIT(DEFAULT_PAGE_WIDTH);
GLOBAL int page_length INIT(DEFAULT_PAGE_LENGTH);
GLOBAL int use_formfeed INIT(0);
GLOBAL int nlines INIT(0);
GLOBAL int with_headers INIT(1);
GLOBAL int verbose INIT(1);
GLOBAL int type INIT(0);
GLOBAL int e_format INIT(0);

GLOBAL char *stats_file;
GLOBAL int stats_flag INIT(0);
#define EVERYTHING 0
#define REPORT_ONLY 1
#define STATS_ONLY 2

#define ACRES		1
#define HECTARES	2
#define SQ_MILES	3
#define COUNTS		5
#define SQ_METERS	6
#define SQ_KILOMETERS	7
#define LN_KILOMETERS	8
#define LN_METERS	9
#define LN_MILES	10
#define LN_FEET		11
#define SQ_FEET		12
/* do_v_stats.c */
int do_v_stats(int verbose, int layer, char *output);
int codes(char feature_type);
/* format.c */
int format_parms(double value, int *width, int *decimals, int *scientific,
                 int allow_scientific);
int scient_format(double value, char *buffer, int width, int decimals);
int format_double(double value, char *buffer, int width, int decimals);
/* header.c */
int header(int first_unit, int last_unit);
int divider(const char *edge);
int trailer(void);
int newline(void);
int lcr(const char *left, const char *center, const char *right,
        char *buffer, int width);
/* label.c */
char *print_label(char *label, int length, int print, int spacing, int dot);
/* parse.c */
int parse_command_line(int argc, char *argv[]);
int parse_units(char *unit_name, char *feature_type);
int parse_type(char *name);
int parse_layer(char *name);
int match(const char *input, const char *key, int minimum);
/* perimeter.c */
double perimeter(int count, double *east, double *north);
/* prt_report.c */
int print_report(int first_unit, int last_unit);
/* prt_unit.c */
int print_unit(int unit_index, int stat_index, int depth);
/* report.c */
int report(void);
/* stats.c */
int get_stats(void);
/* sums.c */
double area_sum(int *stat_index, int depth);
double len_sum(int *stat_index, int depth);
long count_sum(int *stat_index, int depth);
int same_cats(int first_stat, int second_stat, int depth);
