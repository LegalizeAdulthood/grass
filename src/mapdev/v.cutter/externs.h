/**** externs.h ****/
/*
**  Written by David Gerdes  Fall 1992
**  US Army Construction Engineering Research Lab
**  Copyright  David Gerdes  USA-CERL  1992

  Added prototypes - Bill Hughes, 1999/06/19
*/
/* alloc.c */
int alloc_poly_t(struct poly_t *poly, int count, int allocate_points);
int alloc_poly_t_lines(struct sub_poly *polygon, int count);
int alloc_intersections(struct intersects *points, int count);
/* area.c */
int get_area_line_pos_subpoly(struct Map_info *Map, int poly, int subpoly, plus_t line);
int get_area_line_pos(struct Map_info *Map, int poly, plus_t line);
plus_t get_next_area_line(struct Map_info *Map, plus_t poly, plus_t line);
plus_t get_prev_area_line(struct Map_info *Map, plus_t poly, plus_t line);
/* array.c */
int Array_set_chunk_size(int size);
struct array_t *Array_new_struct(int size);
int Array_alloc(struct array_t *array, int count);
int Array_destroy(struct array_t *array);
/* bbox.c */
int line_bboxes_cross(P_LINE *first, P_LINE *second);
int area_bboxes_cross(P_AREA *first, P_AREA *second);
/* build.c */
int build_polys(struct Map_info Maps[2], struct Map_info *MapC, struct t_data *Table);
int find_next_intersection(struct array_p *active, struct poly_vert_info *Vert, struct
    poly_vert_info *Vert2, int ab_mode, int in_out, struct poly_t *Poly);
int dump_active_list(struct array_p *active);
int load_active_list(struct t_data *Table, struct array_p *active, plus_t poly, int code);
int draw_vertex(double x, double y, const char *colr);
int vert2_after_vert1(struct poly_vert_info *Vert, struct poly_vert_info *Vert2, struct poly_t
    *Polys[2], int AB_MODE);
int dump_line(struct line_pnts *Points);
/* dump.c */
int dump_table(struct t_data *table);
int dump_table_entry(struct t_data *p);
/* init.c */
struct table_base *table_init(void);
struct t_data *table_new(struct table_base *table);
int table_cleanup(struct table_base *table);
int cutter_init(struct Map_info *map);
/* interior.c */
int interior_polys(struct Map_info Maps[2], struct Map_info *Out, struct t_data *Table);
int inter_clean(int ret);
int update_intersect_table(struct Map_info Maps[2]);
int dump_nointersect(struct Map_info Maps[2]);
/* interline.c */
int interior_lines(struct Map_info Maps[2], struct Map_info *Out, struct t_data *Table);
/* intersect.c */
int intersect(struct line_t l1, struct line_t l2);
int ccw(struct point_t p0, struct point_t p1, struct point_t p2);
int point_right_of_line(struct point_t p0, struct point_t p1, struct point_t p2);
int tribbles_intersect(struct tribble A, struct tribble B);
/* label.c */
int write_out_new_poly_att(struct Map_info Maps[2], struct Map_info *Out, struct poly_t
    *Polys[2], struct line_pnts *Points);
int poly_t_load_islands(struct poly_t *OPoly, struct poly_t *Polys[2]);
int poly_t_interior_load_islands(struct poly_t *OPoly, struct poly_t *Polys[2]);
int poly_t_load_base_points(struct poly_t *P, struct line_pnts *Points);
int dump_opoly(struct poly_t *Poly);
int dump_opoly0(struct poly_t *Poly);
int write_out_new_line_att(struct Map_info *Out, struct line_pnts *Points, int type, int att);
/* lbuild.c */
int build_lines(struct Map_info Maps[2], struct Map_info *MapC, struct t_data *Table);
int load_active_line_list(struct t_data *Table, struct array_p *active, plus_t line, int
    code);
int find_next_line_intersection(struct array_p *active, struct poly_vert_info *Vert, struct
    poly_vert_info *Vert2, int ab_mode, int dir, struct t_data *T);
/* linecent.c */
int get_line_center(double *x, double *y, struct line_pnts *Points);
/* linecros.c */
int test_for_intersection(double ax1, double ay1, double ax2, double ay2, double bx1, double
    by1, double bx2, double by2);
int find_intersection(double ax1, double ay1, double ax2, double ay2, double bx1, double by1,
    double bx2, double by2, double *x, double *y);
/* linepnts.c */
struct point_t *next_vert(struct Map_info *Map, struct line_pnts *Points, plus_t lnum, int
    pnum, plus_t anum, int dir);
struct point_t *prev_vert(struct Map_info *Map, struct line_pnts *Points, plus_t lnum, int
    pnum, plus_t anum, int dir);
int seg_colinear(struct point_t *A1, struct point_t *A2, struct point_t *B1, struct point_t
    *B2);
/* lsort.c */
int sort_intersections_on_line(struct array_p *active, int code);
/* ltable.c */
struct table_base *build_line_table(struct Map_info *cutter, struct Map_info *data);
int intersect_line_table(struct Map_info *cutter, struct Map_info *data,
                         struct line_pnts *cutter_points, struct line_pnts *data_points,
                         plus_t cutter_line, plus_t data_line, struct table_base *table);
/* main.c */
int debugf(const char *format, ...);
/* mod.c */
int ring_mod(int index, int size);
/* plane.c */
int point_to_right_of_segment(struct line_t *, struct point_t *);
/* point.c */
int Cut_get_point_in_poly_t(struct poly_t *Poly, double *X, double *Y);
int Cut__intersect_line_with_poly(struct line_pnts *Points, double y, struct intersects *I,
    int poly);
int Cut_find_poly_centroid(struct line_pnts *points, double *cent_x, double *cent_y);
int Cut_point_in_islands(struct poly_t *Poly, double cent_x, double cent_y);
int intersect_append_point(struct intersects *I, double x, int poly);
/* poly.c */
struct poly_t *new_poly_t(void);
int load_poly(struct Map_info *Map, plus_t poly, struct poly_t *P);
int bump_vert_to_next_line(struct sub_poly *P, struct poly_vert_info *Vert);
int poly_next_vert(struct poly_t *poly, struct poly_vert_info *old, struct poly_vert_info
    *next);
int poly_prev_vert(struct poly_t *poly, struct poly_vert_info *old, struct poly_vert_info
    *prev);
/* readline.c */
int V2_read_line_poly_order(struct Map_info *Map, struct line_pnts *Points, int line, plus_t
    poly);
/* sort.c */
int sort_intersections_on_poly(struct array_p *active, struct poly_t *polygon, int code);
/* table.c */
struct table_base *build_table(struct Map_info *cutter, struct Map_info *data);
int do_vertex_intersection(void);
int intersect_table(struct Map_info *cutter, struct Map_info *data,
                    struct line_pnts *cutter_points, struct line_pnts *data_points,
                    plus_t cutter_line, plus_t data_line, struct table_base *table);
int do_colinear_intersection(void);
int destroy_table(struct table_base *table);
int draw_tribble(struct tribble *shape, const char *color);
/* theta.c */
double theta(struct point_t first, struct point_t second);
/* tools.c */
int seg_bboxes_cross(struct line_t *first, struct line_t *second);
int vertices_touch(struct line_t *first, struct line_t *second);
/* vertex.c */
int inter_to_poly_vert(struct t_data *T, struct poly_t *Poly, int poly_code, struct
    poly_vert_info *Vert);
int node_to_poly_vert(struct poly_t *Poly, struct poly_vert_info *Oldvert, struct
    poly_vert_info *Vert);
int add_point(struct poly_vert_info *P, struct line_pnts *LPoints, struct line_pnts *PPoints,
    int area_too);
int add_points_till_eol(struct poly_t *Poly, struct poly_vert_info *Vert, struct line_pnts
    *LPoints, struct line_pnts *PPoints);
int add_points_till_inter(struct poly_t *Poly, struct poly_vert_info *Vert, struct
    poly_vert_info *Vert2, struct line_pnts *LPoints, struct line_pnts *PPoints);
int sub_poly_line_start_pos(struct sub_poly *P, int line);
int dump_poly(struct poly_t *P);
int dump_vert(struct poly_vert_info *Vert);
int inter_to_line_vert(struct t_data *T, int poly_code, struct poly_vert_info *Vert);
int add_line_points_till_eol(struct poly_vert_info *Vert, struct line_pnts *LPoints, struct
    line_pnts *Points, int dir);
int add_line_points_till_inter(struct poly_vert_info *Vert, struct poly_vert_info *Vert2,
    struct line_pnts *LPoints, struct line_pnts *Points, int dir);
/* write.c */
int write_cur_line(struct Map_info Maps[2], struct Map_info *Out, struct line_pnts *Points,
    int mode, plus_t line);
/* xlines.c */
int lines_intersect(long, long, long, long, long, long, long, long, long *, long *);
