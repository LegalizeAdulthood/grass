/* break2.c */
int break_lines_at_segs_w_point(struct Map_info *map, double x, double y,
                                int first, int first_segment, struct line_pnts *first_points,
                                int second, int second_segment, struct line_pnts *second_points,
                                int existing_node);
int break_line_at_seg_w_point(struct Map_info *map, double x, double y, int line,
                              int segment, struct line_pnts *points, int existing_node);
int break_line_at_segs_w_point(struct Map_info *map, double x, double y, int line,
                               int first_segment, int second_segment,
                               struct line_pnts *points, int existing_node);
int local_check_dist(struct Map_info *map, struct line_pnts *points, double x, double y, double *distance);
/* compress.c */
int compress(struct Map_info *map, int tell);
/* graphic.c */
int debug_graphic(struct Map_info *map, int first, int second, double x, double y);
int g_set_window(double north, double south, double east, double west);
int g_reset_window(void);
int reset_d_window(void);
int g_graph_line(struct Map_info *map, int first, int second, double x, double y);
/* intersect.c */
int intersect(struct Map_info *map, int identical_only);
int cross_lines(struct Map_info *map, int first, int second);
int Same_lines(struct Map_info *map, int first, int second);
int clean_lines(struct Map_info *map, double threshold);
double line_length(struct line_pnts *points);
/* linecros.c */
int test_for_intersection(double ax1, double ay1, double ax2, double ay2,
                          double bx1, double by1, double bx2, double by2);
int find_intersection(double ax1, double ay1, double ax2, double ay2,
                      double bx1, double by1, double bx2, double by2, double *x, double *y);
/* main2.c */
int main(int argc, char **argv);
int debugf(const char *format, ...);
int debugf2(const char *format, ...);
/* new_line.c */
int new_line(struct Map_info *map, int type, struct new_node *node, struct line_pnts *points);
/* remove.c */
int _remove_line(struct Map_info *map, int line);
/* spag2.c */
int spagetti(struct Map_info *map, double threshold);
int process_lines(struct Map_info *map, int first, int second);
int set_window(double north, double south, double east, double west);
int reset_window(void);
int bboxes_cross(P_LINE *first, P_LINE *second);
