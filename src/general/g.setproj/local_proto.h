#include <cstdio>
#include "geo.h"

/* $GISBASE-relative locations of parameter files */
#define STP1927PARAMS "/etc/state27"
#define STP1983PARAMS "/etc/state83"

/* get_deg.c */
int get_deg(char *coordinate, int latitude);
/* get_num.c */
extern double LLSTUFF[NLLSTUFF];
int get_KFACT(int index);
int get_MFACT(int index);
int get_MSFACT(int index);
int get_NFACT(int index);
int get_QFACT(int index);
int get_WFACT(int index);
int get_AZIM(int index);
int get_TILT(int index);
int get_HEIGH(int index);
int get_SNUM(int index);
int get_SPATH(int index);
int get_x0(int index);
int get_y0(int index);
int get_zone(void);
int get_LL_stuff(int latitude, int index);
double prompt_num_double(const char *prompt, double default_value, int has_default);
int prompt_num_int(const char *prompt, int default_value, int has_default);
/* get_stp.c */
void get_stp_proj(char parameters[]);
int get_stp_code(int code, char *parameters, char *table);
int get_stp_num(void);
int ask_fips(FILE *table, int *state, int *county, int *special_case);
/* main.c */
/* some global variables */
extern int ier, proj_index, zone, snum, spath;

extern double radius, kfact, mfact, msfact, nfact, qfact,
              wfact, unit_fact, x_false, y_false, heigh, azim, tilt;
int min1(int left, int right);
[[noreturn]] void leave(int status);

/* this is from gislib! */
/* table.c */
int init_table(void);
int get_proj_index(char *name);
int init_unit_table(void);

/* get_datum.c */
int ask_datum(char *datum, char *ellipsoid, char *parameters);
