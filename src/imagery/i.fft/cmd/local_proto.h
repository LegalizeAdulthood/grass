/* do_histogram.c */
int do_histogram(char *name, char *mapset);
/* fft_colors.cpp */
int fft_colors(void);
/* orig_wind.cpp */
int get_orig_window(struct Cell_head *window, char *real_mapset, char *imag_mapset);
int put_orig_window(struct Cell_head *window);
/* save_fft.cpp */
int save_fft(int total, double *data[2], double *maximum, double *minimum);
