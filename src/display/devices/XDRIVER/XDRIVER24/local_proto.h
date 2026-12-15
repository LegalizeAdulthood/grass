/* Box_abs.c */
int Box_abs(int x1, int y1, int x2, int y2);
/* Can_do.c */
int can_do_float(void);
/* Clr_table.c */
int Color_table_float(void);
Colormap InitColorTableFixed(Colormap cmap);
unsigned long find_color(unsigned int red, unsigned int green, unsigned int blue);
int Color_table_fixed(void);
/* Draw_line.c */
int draw_line(int x1, int y1, int x2, int y2);
/* Get_w_box.c */
int Get_location_with_box(int cx, int cy, int *x, int *y, int *button);
/* Get_w_line.c */
int Get_location_with_line(int cx, int cy, int *x, int *y, int *button);
/* Get_w_pnt.c */
int Get_location_with_pointer(int *x, int *y, int *button);
/* Graph_Clse.c */
int Graph_Close(void);
/* Graph_Set.c */
int Graph_Set(int argc, char **argv);
/* Panel.c */
int Panel_save(char *name, int top, int bottom, int left, int right);
int Panel_restore(char *name);
int Panel_delete(char *name);
/* Plylne_abs.c */
int Polyline_abs(int *x, int *y, int count);
int Polyline_rel(int *x, int *y, int count);
/* Polygn_abs.c */
int Polygon_abs(int *x, int *y, int count);
int Polygon_rel(int *x, int *y, int count);
/* Serve_Xevent.c */
int Get_Xevent(long event_mask, XEvent *event);
int Service_Xevent(int blocking);
/* alloc.c */
XPoint *AllocXPoints(int count);
