/* Define ANOTHER_BUTTON to click conveniently for two button mouse.
 * Read src/CMD/head/head and do not define here for consistency.
#define ANOTHER_BUTTON
*/

#define	LEFTB	1

#ifndef ANOTHER_BUTTON
#	define MIDDLEB	2
#	define RIGHTB	3
#else
#	define MIDDLEB	3
#	define RIGHTB	2
#endif

/* bnw_line.c */
int black_and_white_line(int screen_x, int screen_y, int cur_screen_x, int cur_screen_y);
/* create_map.c */
int create_map(char *name, char *polyfile);
/* digitize.c */
int digitize(FILE *file);
/* get_en.c */
int get_east_north(int x, int y, char *east, char *north);
/* get_map.c */
int get_map_name(char *name);
/* get_point.c */
int get_point(int *x, int *y, char *east, char *north);
/* get_type.c */
int get_type(void);
/* instruct.c */
int instructions(int limit);
int reset_instructions(void);
int left_button(char *text);
int middle_button(char *text);
int right_button(char *text);
/* setup_graph.c */
int move(int x, int y);
int cont(int x, int y);
int setup_graphics(void);

#ifdef GRASS_GIS_H
/* get_area.c */
int get_area(FILE *file, struct Categories *labels);
/* get_circle.c */
int get_circle(FILE *file, struct Categories *labels);
int draw_and_record(FILE *file, int x, int y, int center_x, int center_y);
/* get_label.c */
long get_cat(const char *type);
char *get_label(long category, struct Categories *labels);
int get_category(FILE *file, const char *type, struct Categories *labels);
/* get_line.c */
int get_line(FILE *file, struct Categories *labels);
#endif
