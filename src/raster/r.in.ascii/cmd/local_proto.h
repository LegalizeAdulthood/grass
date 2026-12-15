/* gethead.cpp */
int getgrdhead(FILE *input, struct Cell_head *region);
int gethead(FILE *input, struct Cell_head *region, RASTER_MAP_TYPE *type,
            DCELL *multiplier, char **null_value);
int file_scan(FILE *input);
/* main.cpp */
int file_cpy(FILE *source, FILE *destination);
