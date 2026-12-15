/* do_patch.cpp */
int do_patch(void *result, void *patch, struct Cell_stats *stats, int columns,
             RASTER_MAP_TYPE type, int zero_is_transparent);
/* support.cpp */
int support(char **names, struct Cell_stats *stats, int maps,
            struct Categories *categories, int *categories_ok,
            struct Colors *colors, int *colors_ok, RASTER_MAP_TYPE type);
