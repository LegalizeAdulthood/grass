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
