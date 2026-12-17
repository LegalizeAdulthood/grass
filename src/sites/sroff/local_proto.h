/* block.c */
int begin_block(void);
int add_block(char *buffer);
int begin_block_title(void);
int add_block_title(char *buffer);
int end_block(void);
/* center.c */
int center(char *buffer, int width);
/* column.c */
int setcols(char *buffer);
int setcolsep(char *buffer);
int columns(char *buffer);
/* divider.c */
int begin_divider(void);
int add_divider(char *buffer);
/* eject.c */
int eject(void);
/* output.c */
int output(char *buffer);
/* parse.c */
int parse(char *buffer, char *items[], int limit, const char *delimiters);
/* title.c */
int begin_title(void);
int add_title(char *buffer);
/* top_page.c */
int top_of_page(void);
/* xalloc.c */
char *xalloc(int size);
