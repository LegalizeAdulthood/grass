/* colors.c */
char *color_list(void);
int get_rgb(char *color, int *red, int *green, int *blue);
/* display.c */
int display(char *name, char *mapset, int overlay, char *background,
            RASTER_MAP_TYPE type, int invert);
int mask_raster_array(void *cells, int columns, int invert, RASTER_MAP_TYPE type);
/* main.c */
int parse_mask_rule(char *rule, Mask *mask, char *name);
int parse_d_mask_rule(char *rule, d_Mask *mask, char *name);
/* mask.c */
int init_mask_rules(Mask *mask);
int init_d_mask_rules(d_Mask *mask);
int add_mask_rule(Mask *mask, long minimum, long maximum, int infinite);
int add_d_mask_rule(d_Mask *mask, double minimum, double maximum, int infinite);
int mask_cell_array(CELL *cells, int columns, Mask *mask, int invert);
int mask_d_cell_array(DCELL *cells, int columns, d_Mask *mask, int invert);
int mask_select(long *value, Mask *mask, int invert);
int mask_d_select(DCELL *value, d_Mask *mask, int invert);
int mask_match_interval(long value, Interval *interval);
int mask_match_d_interval(DCELL value, d_Interval *interval);
