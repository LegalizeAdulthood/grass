typedef int (*ifunc)(void);
typedef DCELL (*cfunc)(DCELL *values, int count, RASTER_MAP_TYPE type);
struct menu
{
    cfunc method;	/* routine to compute new value */
    ifunc cat_names;	/* routine to make category names */
    int copycolr;	/* flag if color table can be copied */
    const char *name;  	/* method name */
    const char *text;		/* menu display - full description */
};
#ifdef MAIN
#define NO_CATS 0


/* declare all methods here */
    DCELL c_ave(DCELL *values, int count, RASTER_MAP_TYPE type);
    DCELL c_divr(DCELL *values, int count, RASTER_MAP_TYPE type);
    DCELL c_intr(DCELL *values, int count, RASTER_MAP_TYPE type);
    DCELL c_max(DCELL *values, int count, RASTER_MAP_TYPE type);
    DCELL c_median(DCELL *values, int count, RASTER_MAP_TYPE type);
    DCELL c_min(DCELL *values, int count, RASTER_MAP_TYPE type);
    DCELL c_mode(DCELL *values, int count, RASTER_MAP_TYPE type);
    DCELL c_stddev(DCELL *values, int count, RASTER_MAP_TYPE type);
    DCELL c_sum(DCELL *values, int count, RASTER_MAP_TYPE type);
    DCELL c_var(DCELL *values, int count, RASTER_MAP_TYPE type);

/* declare all category name routines here */
/* note: these routines must not read from the tty */

    int divr_cats(void);
    int intr_cats(void);
    int null_cats(void);

/* modify this table to add new methods */
    struct menu menu[] = {

    {c_ave,    NO_CATS, 1,   "average", "average value"},
    {c_median, NO_CATS, 1,   "median","median value"},
    {c_mode,   NO_CATS, 1,   "mode",  "most frequently occuring value"},
    {c_min,    NO_CATS, 1,   "minimum", "lowest value"},
    {c_max,    NO_CATS, 1,   "maximum", "highest value"},
    {c_stddev, NO_CATS, 0,   "stddev", "standard deviation"},
    {c_sum,    NO_CATS, 1,   "sum", "sum of values"},
    {c_var,    NO_CATS, 0,   "variance", "statistical variance"},
    {c_divr,   divr_cats, 0, "diversity", "number of different values"},
    {c_intr,   intr_cats, 0, "interspersion", "number of values different than center value"},

    {0,0,0,0,0} };

#else
    extern struct menu menu[];
#endif
