/*
 * Modified for the new Grass 5.0 floating point and
 * null values raster file format.
 * Pierre de Mouveaux - 20 april 2000.
 */


struct line_hdr
{
  struct COOR *left;
  struct COOR *right;
  struct COOR *center;
};

struct COOR
{
  struct COOR *bptr, *fptr;		/* pointers to neighboring points */
  int row, col, node;			/* row, column of point; node flag */
/*    CELL right, left;		 */	/* areas to right and left of line */

};
/* extr_lines.cpp */
int join_lines(struct COOR *first, struct COOR *second);
int extend_line(struct COOR *first, struct COOR *second);
int stop_line(struct COOR *first, struct COOR *second);
struct COOR *get_ptr(void);
int extract_lines(void);
int alloc_bufs(int length);
/* io.cpp */
int write_line(struct COOR *line);
int syntax(int argc, char *argv[], char **input, char **output);
int read_row(void *buffer);
int open_file(char *raster, char *vector);
int close_file(void);
int fill_head(void);
void *xmalloc(int size, const char *label);
int xfree(void *buffer, const char *label);
void *xrealloc(char *buffer, int size, const char *label);
