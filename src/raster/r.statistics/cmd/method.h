#include <string>

#define DISTRIB 0
#define AVERAGE 1
#define MODE    2
#define MEDIAN  3
#define ADEV    4       /* Average deviation     */
#define SDEV    5       /* Standard deviation    */
#define VARIANC 6       /* Variance              */
#define SKEWNES 7       /* Skewnes               */
#define KURTOSI 8       /* Kurtosis              */
#define MIN	9	/* Minimum		 */
#define MAX	10	/* Maximum		 */
#define SUM	11	/* Sum  		 */

struct stats
{
    int nalloc;
    int n;
    long *cat;
    double *area;
};

struct menu
{
    const char *name;  	/* method name */
    int  val;           /* number of function */
    const char *text;		/* menu display - full description */
};



#ifdef MAIN

/* modify this table to add new methods */
    struct menu menu[] = {
    {"distribution", DISTRIB, "distribution of values in specified objects in %%"},
    {"average",      AVERAGE, "average of values in specified objects"},
    {"mode",         MODE,    "mode of values in specified objects"},
    {"median",       MEDIAN,  "median of values in specified objects"},
    {"avedev",       ADEV,    "Average deviation of values in specified objects"},
    {"stddev",       SDEV,    "Standard deviation of values in specified objects"},
    {"variance",     VARIANC, "Variance of values in specified objects"},
    {"skewness",     SKEWNES, "Skewnes of values in specified objects"},
    {"kurtosis",     KURTOSI, "Kurtosis of values in specified objects"},
    {"min",	    MIN,     "Minimum of values in specified objects"},
    {"max",	    MAX,     "Maximum of values in specified objects"},
    {"sum",	    SUM,     "Sum of values in specified objects"},
    {0,0,0} };

#else
    extern struct menu menu[];
#endif

/* main.cpp */
int is_ok(const char *method, char *map);
/* o_adev.cpp */
int o_adev(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
int a_dev(double *values, int count, double *result);
/* o_average.cpp */
int o_average(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
int out(FILE *rules, long category, double weighted_sum, double area);
/* o_distrib.cpp */
int o_distrib(char *base, char *cover, char *output, int use_categories);
/* o_kurt.cpp */
int o_kurt(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
int kurt(double *values, int count, double *result);
/* o_max.cpp */
int o_max(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
/* o_median.cpp */
int o_median(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
long median(struct stats *values);
/* o_min.cpp */
int o_min(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
/* o_mode.cpp */
int o_mode(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
/* o_sdev.cpp */
int o_sdev(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
int s_dev(double *values, int count, double *result);
/* o_skew.cpp */
int o_skew(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
int skew(double *values, int count, double *result);
/* o_sum.cpp */
int o_sum(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
int sum_out(FILE *rules, long category, double sum);
/* o_var.cpp */
int o_var(char *base, char *cover, char *output, int use_categories,
          struct Categories *categories);
int m_var(double *values, int count, double *result);
/* read_stats.cpp */
int read_stats(FILE *source, long *base, long *cover, double *value);
/* write_rec.cpp */
int write_reclass(FILE *rules, long base, long cover, const char *label, int use_categories);


/* method_io.cpp */
extern const char *statistics_executable;
FILE *open_method_stats(const char *base, const char *cover, const char *flags,
                        std::string &temporary_path);
void close_method_stats(FILE *source, const std::string &temporary_path);
int apply_method_rules(FILE *rules, char *base, char *output);
