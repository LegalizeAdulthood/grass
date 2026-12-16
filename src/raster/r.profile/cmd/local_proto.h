int do_profile(double east1, double east2, double north1, double north2,
               char *name, int coords, double resolution, int fd,
               RASTER_MAP_TYPE type, FILE *output, char *null_value);
int read_rast(double east, double north, double distance, int fd, int coords,
              RASTER_MAP_TYPE type, FILE *output, char *null_value);
