/* allocation.c */
char *falloc(int count, int size);
char *frealloc(char *buffer, int count, int element_size, int old_count);
/* do_graph.c */
int set_graph_stuff(void);
int set_text_size(void);
int do_draw(char *line);
int do_move(char *line);
int do_color(char *line);
char *do_poly(char *line, FILE *input);
int do_size(char *line);
int do_text(char *line);
int check_alloc(int count);
int do_icon(char *line);
/* graphics.c */
int graphics(FILE *input);
/* main.c */
int main(int argc, char **argv);
