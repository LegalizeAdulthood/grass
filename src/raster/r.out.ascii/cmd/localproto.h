int writeGRASSheader(FILE *output);
int write_GRASS(int descriptor, FILE *output, int rows, int columns,
                int type, int precision, char *null_value);

int writeMFheader(FILE *output, int precision, int width, int type);
int write_MODFLOW(int descriptor, FILE *output, int rows, int columns,
                  int type, int precision, int width);

int writeGSheader(FILE *output, char *name, char *mapset);
int write_GSGRID(int descriptor, FILE *output, int rows, int columns,
                 int type, int precision, char *null_value, int width);
