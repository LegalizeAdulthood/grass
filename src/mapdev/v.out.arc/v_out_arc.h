/* albrll.c */
int albrll(float *latitude, float *longitude, double *north, double *east);
/* utmll.c */
int utmll(float *latitude, float *longitude, double *north, double *east, int *zone);
/* writ_a_lines.c */
int write_area_lines(struct Map_info *map, FILE *lines);
/* write.c */
int start_coords();
int write_coords(FILE *output, int count, double *east, double *north);
int end_coords(FILE *output);
/* write_areas.c */
int write_areas(char *name, char *mapset, struct Map_info *map,
                FILE *lines, FILE *points, FILE *text);
/* write_lines.c */
int write_lines(char *name, char *mapset, struct Map_info *map,
                FILE *lines, FILE *text);
