#define BLOCK_ROWS 300
/* number of whole rows to collect from DTED for better rotating
 * (dted ordering is south->north/west->east rather than
 *  west->east/north->south)
*/

#define FIRST_REC 3428L
#define DTED_NULL (-32767)

#define DB_RECOG 170
/* recognition value = 252,base8 */

#define NORTH_POLE 1
#define SOUTH_POLE 2
/* to handle special cases of data incompatability - see get_header */

/* use at least two byte type here */
typedef short dted_d;

/* dted_read.c */
int sbytes_to_int(const unsigned char *inc, int num);
int ubytes_to_int(const unsigned char *inc, int num);
int dmshtodd(const char *input, double *degrees);
int get_header(FILE *stream, struct Cell_head *header, int *pole);
int add_dted_hist(FILE *stream, struct History *history);
int read_record(FILE *stream, int points, dted_d *samples);
int dted_zone_compute(double latitude, long *zone);
int check_record(FILE *stream, int points);
/* read_write.c */
int do_read_write(FILE *stream, int fd, int rows, int cols, int quiet, char *error, int pole);
