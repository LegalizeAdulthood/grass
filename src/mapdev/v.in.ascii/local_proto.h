/* asc_to_bin.c */
int asc_to_bin(FILE *stream, struct Map_info *map);
/* bin_to_asc.c */
int bin_to_asc(FILE *stream, struct Map_info *map);

int debugf(const char *format, ...);
int cp_file(char *source, char *destination);
