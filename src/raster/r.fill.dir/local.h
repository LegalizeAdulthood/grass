void filldir(int elevations, int directions, int rows, struct band3 *buffer);
void resolve(int directions, int rows, struct band3 *buffer);
int dopolys(int directions, int basins, int rows, int cols);
void wtrshed(int basins, int directions, int rows, int cols, int capacity);
void ppupdate(int elevations, int basins, int rows, int count,
              struct band3 *elevation_buffer, struct band3 *basin_buffer);
