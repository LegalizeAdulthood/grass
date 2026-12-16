#pragma once

/* Prototypes from src/mapdev/v.build */
/* area.cpp */
int build_all_areas(struct Map_info *map, struct Map_info *errors);
int build_area(struct Map_info *map, int line);
int check_area(struct Map_info *map, int line, double x, double y);
/* ascii_io.cpp */
char codes(int type);
int Wr_P_node_asc(int number, struct P_node *node, FILE *stream);
int Wr_P_line_asc(int number, struct P_line *line, FILE *stream);
int Wr_P_area_asc(int number, struct P_area *area, FILE *stream);
int Wr_P_att_asc(int number, struct P_att *attribute, FILE *stream);
int Wr_P_isle_asc(int number, struct P_isle *isle, FILE *stream);
int Wr_Plus_head_asc(struct Plus_head *header, FILE *stream);
/* atts_file.cpp */
int clean_atts_file(char *file);
int cp_file(char *from, char *to);
/* b_a_plus.cpp */
int main(int argc, char *argv[]);
/* find_nodes.cpp */
int find_nodes(double x, double y, int count, struct P_node *nodes,
               double threshold);
/* import_line.cpp */
int import_line(struct Map_info *map, int type, struct new_node *node,
                struct line_pnts *points, long offset);
/* init_plus_s.cpp */
int init_plus_struct(struct Plus_head *header);
int init_map_struct(struct Map_info *map);
/* isle.cpp */
int matchup_isles(struct Map_info *map);
int matchup_isle(struct Map_info *map, int isle);
/* labels.cpp */
int read_atts(struct Map_info *map, char *file);
/* main.cpp */
int debugf(const char *format, ...);
/* open_files.cpp */
int open_dig_files(char *name, FILE **plus_file, struct Map_info *map,
                   struct Plus_head *header);
/* read_digit.cpp */
int read_digit(struct Map_info *map, struct Plus_head *header);
int init_extents(void);
int init_extents_from_head(struct dig_head *header);
int update_head_from_ext(struct dig_head *header);
/* write_ascii.cpp */
int write_plus_asc(struct Map_info *map, FILE *ascii, FILE *plus);
int write_nodes_asc(struct Map_info *map, FILE *ascii, FILE *plus,
                    struct Plus_head *header);
int write_lines_asc(struct Map_info *map, FILE *ascii, FILE *plus,
                    struct Plus_head *header);
int write_areas_asc(struct Map_info *map, FILE *ascii, FILE *plus,
                    struct Plus_head *header);
int write_atts_asc(struct Map_info *map, FILE *ascii, FILE *plus,
                   struct Plus_head *header);
int write_isles_asc(struct Map_info *map, FILE *ascii, FILE *plus,
                    struct Plus_head *header);
