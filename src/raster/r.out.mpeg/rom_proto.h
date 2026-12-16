#define USE_PPM

#ifndef USE_PPM
void write_ycc(char *red, char *green, char *blue, int rows, int cols,
               int *encoded_rows, int *encoded_cols, const char *filename);
#endif

void write_ppm(char *red, char *green, char *blue, int rows, int cols,
               int *encoded_rows, int *encoded_cols, const char *filename);
void write_params(const char *parameters, char *files[], const char *outfile,
                  int frames, int quality, int rows, int cols, bool on_the_fly);
void clean_files(char *parameters, char *files[], int frames);
void parse_command(int argc, char **argv, char *files[4][400], int *numviews,
                   int *numframes, int *quality, int *convert);
int load_files(void);
int use_r_out(void);
