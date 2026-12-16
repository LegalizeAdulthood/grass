/* decl.c */
int scan_declination(char *input, double *declination);
/* main.c */
int parse_units(char *units);
int match(const char *text, const char *key, int minimum);
/* trig.c */
double dcos(double degrees);
double dsin(double degrees);
/* vect.c */
int openvect(char *name, char *title);
int writeline(double *x, double *y, int count, double midpoint_x,
              double midpoint_y, CELL category, char *label);
int closevect();
