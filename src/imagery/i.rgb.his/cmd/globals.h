#define NBANDS 3
enum { raster_name_size = 255 };

#ifdef MAIN

int              Rgb2His;           /* flag for rgb-his/his-rgb conversion   */
int              fd_input[NBANDS];  /* the input files                     */
int              fd_output[NBANDS]; /* the ouput files                     */

#else

extern int       Rgb2His;
extern int       fd_input[NBANDS];
extern int       fd_output[NBANDS];

#endif



#ifdef MAIN
char inputfiles[NBANDS][raster_name_size], outputfiles[NBANDS][raster_name_size];

#else
extern char inputfiles[NBANDS][raster_name_size], outputfiles[NBANDS][raster_name_size];
#endif

/* closefiles.cpp */
int closefiles(CELL *rowbuf[NBANDS]);
/* command.c */
int save_args(int option, char *value);
int set_default_args(void);
/* getinput.c */
void getinput(void);
/* his2rgb.cpp */
void his2rgb(CELL *rowbuffer[NBANDS], int columns);
/* openfiles.cpp */
#ifdef __cplusplus
void copy_raster_name(char (&buffer)[raster_name_size], const char *name);
#endif
void openfiles(CELL *rowbuf[NBANDS]);
/* putoutput.c */
int putoutput(void);
/* rgb2his.cpp */
void rgb2his(CELL *rowbuffer[NBANDS], int columns);
