#pragma once

/* accum_down.c */
int accum_down(OUTPUT *output);
/* basin_maps.c */
int basin_maps(INPUT *input, OUTPUT *output);
/* com_line.c */
int com_line_Gwater(INPUT *input, OUTPUT *output);
void com_line_add(std::vector<std::string> &arguments, const char *key, const char *map_layer, const char *mapset);
void basin_com_add(std::vector<std::string> &arguments, double area, double modifier, const Cell_head *window);
void com_add(std::vector<std::string> &arguments, const char *key, int value);
/* file_in.c */
int ar_file_in(char *file_name, OUTPUT *output);
/* free.c */
int free_input(INPUT *input);
int free_output(OUTPUT *output);
/* insert_cat.c */
int insert_cat(CAT *cat, CELL value, int num_cells);
CAT *new_cat(CELL value, int num_cat);
/* intro.c */
int intro(void);
/* print.c */
int print_output(OUTPUT *output);
/* read.c */
int read_basins(char *haf_name, OUTPUT *output);
/* valid.c */
int valid_basins(char *accum_name, OUTPUT *output);
