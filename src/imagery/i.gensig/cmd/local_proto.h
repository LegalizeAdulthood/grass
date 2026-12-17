/* alloc.cpp */
double *vector(int low, int high);
double **matrix(int row_low, int row_high, int col_low, int col_high);
int free_vector(double *values, int low, int high);
int free_matrix(double **values, int row_low, int row_high, int col_low, int col_high);
/* can_invert.cpp */
int can_invert(double **values, int size);
/* copy.cpp */
int copy_covariances(double **destination, double **source, int bands);
/* eigen.cpp */
int eigen(double **values, double *eigenvalues, int size);
int tqli(double values[], double off_diagonal[], int size, double **vectors);
int tred2(double **values, int size, double diagonal[], double off_diagonal[]);
/* lookup_class.cpp */
int lookup_class(CELL *categories, int count, CELL *known, int known_count, CELL *classes);
/* opencell.cpp */
CELL *open_cell(char *name, char *mapset, int *descriptor);
