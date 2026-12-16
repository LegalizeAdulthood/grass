/* execute.cpp */
int execute_distance(int quiet);
/* find_dist.cpp */
int begin_distance(int row);
int find_distances(int row);
int reset_distances(void);
int find_ll_distance_ncols(int row);
/* init.cpp */
int init_grass(void);
/* parse_dist.cpp */
int parse_distances(char **zones, double to_meters);
/* process_at.cpp */
int process_at(int from_row, int to_row, int start_col, int first_zone);
/* process_left.cpp */
int process_left(int from_row, int to_row, int start_col, int first_zone);
/* process_rite.cpp */
int process_right(int from_row, int to_row, int start_col, int first_zone);
/* process_row.cpp */
int process_row(int row, int start_col);
/* read_map.cpp */
int read_input_map(char *input, char *mapset, int quiet, int use_zero);
/* support.cpp */
int make_support_files(char *output, char *units);
/* write_map.cpp */
int write_output_map(char *output, int offset, int quiet);
