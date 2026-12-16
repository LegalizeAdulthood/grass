/* v.out.dxf.c */
int dxf_open(const char *filename);
int dxf_limits(double top, double bottom, double right, double left);
int dxf_solidline();
int dxf_layer0();
int dxf_layer(const char *name, int color, const char *linetype, int frozen);
int dxf_polyline(const char *layer);
int dxf_vertex(const char *layer, double x, double y, double z);
int dxf_text(const char *layer, double x, double y, double z, double size,
             int justification, const char *text);
int init_vars(char *argv[]);
double do_limits();
int make_layername(const char *filename);
int add_plines();
int add_text(double size);
int do_eof();
