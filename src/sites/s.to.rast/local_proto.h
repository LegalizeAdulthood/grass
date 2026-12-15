#include <fstream>

/* write_cell.cpp */
int write_temp(std::fstream &temporary, struct Cell_head *window, double east,
               double north, int radius, void *cell, RASTER_MAP_TYPE type);
int close_temp(std::fstream &temporary, char *name, char *temp_name,
               int rows, int columns, RASTER_MAP_TYPE type);
