/****************************************************************/
/*								*/
/*	point.h		in	~/src/Glos			*/
/*								*/
/*	This header file defines the data structure of a 	*/
/*	point (structure containing various attributes of	*/
/*	a grid cell).						*/
/*								*/
/****************************************************************/

	struct point {

        double orientation;
	/* horizontal angle(degrees) measured from +ve x-axis	*/

        double inclination;
	/* vertical angle(degrees) from the viewing point	*/

        int x;	/* x-coor measured from viewing point location	*/
        int y;	/* y-coor measured from viewing point location  */

        struct point *next;	/* pointer to next point in list*/
        struct point *previous; /* ptr to previous pt. in list	*/

        };

/* make_point.cpp */
struct point *make_point(double orientation, double inclination, int x, int y);

#ifdef GRASS_SEGMENT_H
/* delete.cpp */
struct point *delete_point(struct point *node, struct point *head,
                           SEGMENT *output, int row, int col);
/* make_list.cpp */
struct point *make_list(struct point *head, int row, int col, SEGMENT *input,
                        int x_limit, int y_limit, int sign_x, int sign_y);
/* mark_pts.cpp */
int mark_visible_points(struct point *head, SEGMENT *output, int row,
                        int col, double east_resolution, double north_resolution);
/* pts_elim.cpp */
struct point *hidden_point_elimination(struct point *head, int segment_number,
    SEGMENT *input, SEGMENT *output, SEGMENT *mask, int row, int col,
    int sign_x, int sign_y, int mask_enabled, int flip);
/* segment.cpp */
struct point *segment(int number, int sign_x, int sign_y, double slope1, double slope2,
    int xmin, int xmax, int ymin, int ymax, SEGMENT *input, SEGMENT *output,
    SEGMENT *mask, int row, int col, int flip);
#endif
/****************************************************************/
