/* mask.c */
int init_d_mask_rules(d_Mask *mask);
int add_d_mask_rule(d_Mask *mask, double first, double last, int infinite);
int mask_raster_array(void *cells, int cols, int replace_null, RASTER_MAP_TYPE type);
int mask_d_select(DCELL *value, d_Mask *mask);
int mask_match_d_interval(DCELL value, d_Interval *interval);
/* null.c */
int main(int argc, char *argv[]);
int parse_d_mask_rule(char *rule, d_Mask *mask, char *source);
int process(char *name, char *mapset, int replace_null, RASTER_MAP_TYPE type);
int doit(char *name, char *mapset, int replace_null, RASTER_MAP_TYPE type);
