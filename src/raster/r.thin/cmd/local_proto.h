/* io.cpp */
CELL *get_a_row(int row);
int put_a_row(int row, CELL *buffer);
int read_row(int file, char *buffer, int row, int size);
int write_row(int file, char *buffer, int row, int size);
int open_file(char *name);
int close_file(char *name);
void discard_work_file();
int map_size(int *rows, int *cols, int *padding);
/* thin_lines.cpp */
int thin_lines(void);
unsigned char encode_neighbours(CELL *top, CELL *middle, CELL *bottom,
                                int col, int neg);
int print_bin(int value);
