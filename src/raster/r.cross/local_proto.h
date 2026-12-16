/* cats.cpp */
int set_cat(CELL result, CELL *categories, struct Categories *output);
/* cross.cpp */
CELL cross(int input[], int verbose, int non_zero, int primary, int output);
/* renumber.cpp */
int renumber(int input, int output, int verbose);
/* store.cpp */
int store_reclass(CELL result, int primary, CELL *categories);
/* tree.cpp */
int plant_tree(void);
int first_node(CELL **category, CELL **result);
int next_node(int current, CELL **category, CELL **result);
CELL index_cat(CELL category);
int uproot_tree(void);
