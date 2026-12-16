/* die.cpp */
void die(const char *name, const char *mapset, const char *message);
/* percent.c */
int percent(int count, int total, int increment);
/* read_map.cpp */
CELL *read_map(char *name, char *mapset, int no_mask, int rows, int cols);
