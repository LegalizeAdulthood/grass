/* check.cpp */
int check_report_size(void);
/* cmd_parms.cpp */
int command_version(int argc, char *argv[]);
/* format.cpp */
int format_double(double value, char *buffer, int width);
/* inter.cpp */
int interactive_version(void);
/* make_coin.cpp */
int make_coin(int verbose);
/* print_coin.cpp */
int print_coin(int format, int columns, int to_file);
/* print_hdr.cpp */
int print_coin_hdr(int format);
/* prnt_entry.cpp */
int print_entry(int format, long count, double area);
int print_area(double area);
int print_percent(double percent);
/* totals.cpp */
int row_total(int row, int ignore_zero, long *count, double *area);
int col_total(int column, int ignore_zero, long *count, double *area);
