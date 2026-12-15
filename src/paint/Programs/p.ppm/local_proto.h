/* color.c */
int build_color_tables(void);
int build_dither_tables(void);
int printer_color_number(int red, int green, int blue);
int red_dither(unsigned char *red, int row, int column, int count);
int grn_dither(unsigned char *green, int row, int column, int count);
int blu_dither(unsigned char *blue, int row, int column, int count);
/* header.c */
int header(int *rows, int *columns, int *maximum);
/* nextword.c */
int nextword(char *word);
int eol(void);
/* paint.c */
int begin_paint(int rows, int columns);
int paint(unsigned char *red, unsigned char *green, unsigned char *blue,
          int row, int columns);
/* readcolors.c */
int readcolors(unsigned char *red, unsigned char *green, unsigned char *blue,
               int columns, int maximum);
/* xalloc.c */
char *xalloc(int bytes);
