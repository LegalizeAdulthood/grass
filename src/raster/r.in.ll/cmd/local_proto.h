#include "gis.h"

/* getargs.c */
int usage(int full);
/* main.c */
int getrow(int fd, char *buffer, int row, int length);
/* scan_geo.c */
int scan_lat(char *text, double *latitude);
int scan_lon(char *text, double *longitude);
/* sph.c */
char *spheroid_list(void);
/* value.c */
int value(const unsigned char *bytes, int length, int signed_value);
