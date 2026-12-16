#include <math.h>
#include <limits.h>
/* #include <values.h> */

/* to add a new multiple-type function first add three prototypes
 * (one for each type).  The functions themselves must be defined
 * elsewhere */

void set_func_pointers(int type);

int is_null_c(void *value);
int is_null_f(void *value);
int is_null_d(void *value);

void set_null_value_c(void *, int);
void set_null_value_f(void *, int);
void set_null_value_d(void *, int);

int bpe_c();
int bpe_f();
int bpe_d();

void *get_min_c(void *first, void *second);
void *get_min_f(void *first, void *second);
void *get_min_d(void *first, void *second);

void *get_max_c(void *first, void *second);
void *get_max_f(void *first, void *second);
void *get_max_d(void *first, void *second);

int get_row_c(int fd, void *buffer, int row);
int get_row_f(int fd, void *buffer, int row);
int get_row_d(int fd, void *buffer, int row);

int put_row_c(int fd, void *buffer);
int put_row_f(int fd, void *buffer);
int put_row_d(int fd, void *buffer);

void *get_buf_c();
void *get_buf_f();
void *get_buf_d();

void set_min_c(void *value);
void set_min_f(void *value);
void set_min_d(void *value);

void set_max_c(void *value);
void set_max_f(void *value);
void set_max_d(void *value);

void diff_c(void *first, void *second);
void diff_f(void *first, void *second);
void diff_d(void *first, void *second);

void sum_c(void *first, void *second);
void sum_f(void *first, void *second);
void sum_d(void *first, void *second);

void quot_c(void *first, void *second);
void quot_f(void *first, void *second);
void quot_d(void *first, void *second);

void prod_c(void *first, void *second);
void prod_f(void *first, void *second);
void prod_d(void *first, void *second);

/* to add a new multitype function, add a pointer for the function and
 * its argument list to the list below */
#ifdef TINF_MAIN
int (*is_null)(void *value);
void (*set_null_value)(void *, int);
int (*bpe)();
void *(*get_max)(void *first, void *second);
void *(*get_min)(void *first, void *second);
int (*get_row)(int fd, void *buffer, int row);
void *(*get_buf)();
int (*put_row)(int fd, void *buffer);
double (*slope)(void *first, void *second, double scale);
void (*set_min)(void *value);
void (*set_max)(void *value);
void (*diff)(void *first, void *second);
void (*sum)(void *first, void *second);
void (*quot)(void *first, void *second);
void (*prod)(void *first, void *second);
#else
extern int (*is_null)(void *value);
extern void (*set_null_value)(void *, int);
extern int (*bpe)();
extern void *(*get_max)(void *first, void *second);
extern void *(*get_min)(void *first, void *second);
extern int (*get_row)(int fd, void *buffer, int row);
extern void *(*get_buf)();
extern int (*put_row)(int fd, void *buffer);
extern double (*slope)(void *first, void *second, double scale);
extern void (*set_min)(void *value);
extern void (*set_max)(void *value);
extern void (*diff)(void *first, void *second);
extern void (*sum)(void *first, void *second);
extern void (*quot)(void *first, void *second);
extern void (*prod)(void *first, void *second);
#endif
/* probably not something of general interest */

double slope_c(void *first, void *second, double scale);
double slope_f(void *first, void *second, double scale);
double slope_d(void *first, void *second, double scale);

struct band3
{
   int ns;   /* samples per line */
   int sz;   /* bytes per line */
   char *b[3];  /* pointers to start of each line */
};

int advance_band3(int fd, struct band3 *buffer);
int retreat_band3(int fd, struct band3 *buffer);
