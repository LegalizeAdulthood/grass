/* bufs.cpp */
int allocate_bufs(void);
int rotate_bufs(void);
/* c_var.cpp */
double d_var(DCELL *values, int count, RASTER_MAP_TYPE type);
/* gather.cpp */
int gather(DCELL *values, int offset);
/* readcell.cpp */
int readcell(int fd, int row, int rows, int cols);
/* sort_cell.cpp */
int sort_cell(DCELL *values, int count, int order);
