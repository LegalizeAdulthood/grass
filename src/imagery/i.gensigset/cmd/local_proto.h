/* invert.cpp */
int invert(double **matrix, int size, double *determinant, int *pivot,
           double **scratch, double *column);
/* lookup_class.c */
int lookup_class(CELL *categories, int count, CELL *known, int known_count, CELL *classes);
/* opencell.c */
CELL *open_cell(char *name, char *mapset, int *descriptor);
/* subcluster.cpp */
void subcluster(struct SigSet *signatures, int class_index, int *maximum, int initial_count);
