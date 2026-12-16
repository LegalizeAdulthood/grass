
/* global definitions for v.in.landmark */


/* MAXNCFCC is about 10 bigger than expected value of NCFCC */
#define MAXNCFCC 200
#define NMATCHES 10

#ifdef MAIN

char *sphere;
int proj,zone;
int interactive;
int both_conds_req;

struct tigerfile {
  char type;
  FILE *fp;
  char *file; /* tiger file name given on command line */
  char *name; /* tiger file name computed and used in pgm */
};
/* N_TIGERS also defined in tig_record.c */
#define N_TIGERS 12
struct tigerfile tiger[N_TIGERS+1];
FILE *sitefile;
int vectorfile;
char *mapset;
char vect_name[50];
char site_name[50];
char t1buf[250];
struct GModule *module;
struct Flag *flag1;
struct Flag *flag2;
struct Option *opt1; /* t1    */
struct Option *opt2; /* t2    */
struct Option *opt3; /* t3    */
struct Option *opt7; /* t7    */
struct Option *opt8; /* t8    */
struct Option *optA; /* tA    */
struct Option *optI; /* tI    */
struct Option *optP; /* tP    */
struct Option *optin; /* input */
struct Option *optv;  /* vect  */
struct Option *opts;  /* site  */
struct Option *optz ; /* UTM zone */
struct Option *optsph;/* UTM spheroid */

/* NCFCC = total number of CFCC categories */
int NCFCC;
char want[MAXNCFCC][4];    /* array to request cats */
char cat[MAXNCFCC][4];    /* array to signal cats */
         /* initialize too large, real size about 190 */
char feature_type[4][3]; /* array to mark Point, Area, Line requests */
char match_string[NMATCHES][32];


#else

extern char *sphere;
extern int proj, zone;
extern int interactive;
extern int both_conds_req;

struct tigerfile {
  char type;
  FILE *fp;
  char *file;
  char *name;
};
#define N_TIGERS 12
extern struct tigerfile tiger[N_TIGERS+1];
extern FILE  *sitefile;
extern int vectorfile;
extern char *mapset;
extern char vect_name[50];
extern char site_name[50];
extern char t1buf[250];
extern struct GModule *module;
extern struct Flag *flag1;
extern struct Flag *flag2;
extern struct Option *opt1; /* t1    */
extern struct Option *opt2; /* t2    */
extern struct Option *opt3; /* t3    */
extern struct Option *opt7; /* t7    */
extern struct Option *opt8; /* t8    */
extern struct Option *optA; /* tA    */
extern struct Option *optI; /* tI    */
extern struct Option *optP; /* tP    */
extern struct Option *optin; /* input */
extern struct Option *optv;  /* vect  */
extern struct Option *opts;  /* site  */
extern struct Option *optz ; /* UTM zone */
extern struct Option *optsph;/* UTM spheroid */

/* NCFCC = total number of CFCC categories */
extern int NCFCC;
extern char want[MAXNCFCC][4];    /* array to request cats */
extern char cat[MAXNCFCC][4];    /* array to signal cats */
extern char feature_type[4][3];   /* array to mark Point, Area, Line requests */
extern char match_string[NMATCHES][32]; /* for matching strings */

#endif

/* areas.c */
int cmp_int(const void *left, const void *right);
int do_areas(void);
int area_yes(char *record);
int track(int count);
/* cats_stuff.c */
int reset_cats(void);
int ask_cfcc_list(void);
int sub_actual_cat(void);
int show_list(char *filename);
int decode(char *input);
char *skip_to_CC(char *input);
/* cmd_parse.c */
int process(FILE *commands);
/* coords.c */
int get_point_coords(char *record, double *x, double *y);
int ll_from_str(char *record, double *longitude, double *latitude);
int make_utms(double *x, double *y, int *zone, int count);
/* info_type.c */
int ask_info_type(void);
/* lines.c */
int do_lines(void);
/* main.c */
int report(int points, int areas, int lines);
/* match_text.c */
int vask_matches(void);
int report_matches(char *output);
int is_a_match(char *name, char *category);
int reset_m_strings(void);
int get_m_strings(FILE *commands, char *output);
int both_conds(void);
int good_one(int kind, char *record, int conditions);
/* parse_input.c */
int parse_input(int argc, char *argv[]);
/* points.c */
int do_points(void);
int point_yes(char *record);
int open_site_file(void);
int save_site(char *record);
int close_site_file(int count);
/* tig_control.c */
int tig_open(int type);
int make_open_file(int index);
int tig_names(void);
int tig_close(int type);
int tig_rewind(int type);
/* tig_record.c */
int get_tiger_record(FILE *input, int type, char *record);

void run_tiger_basic(const char *selection);
void build_tiger_topology();
