/* describe.c */
int describe(char *name, char *mapset, int compact, int verbose, char *null_text,
             int range, int windowed, int steps, int as_integer);
/* dumplist.c */
int long_list(struct Cell_stats *stats, DCELL minimum, DCELL maximum,
              char *null_text, RASTER_MAP_TYPE type, int steps);
int compact_list(struct Cell_stats *stats, DCELL minimum, DCELL maximum,
                 char *null_text, RASTER_MAP_TYPE type, int steps);
int compact_range_list(CELL negative_min, CELL negative_max, CELL zero,
                       CELL positive_min, CELL positive_max, CELL null_cell,
                       char *null_text);
int range_list(CELL negative_min, CELL negative_max, CELL zero,
               CELL positive_min, CELL positive_max, CELL null_cell,
               char *null_text);
/* main.c */
int main(int argc, char *argv[]);
/* percent.c */
int percent(int current, int total, int step);
/* tree.c */
int plant_tree(void);
int add_node_to_tree(CELL value);
int first_node(void);
int next_node(void);
int first_cat(CELL *category);
int next_cat(CELL *category);
