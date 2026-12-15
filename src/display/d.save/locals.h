/* main.c */
struct list_struct {
    char *string;
    struct list_struct *ptr;
};

int in_frame_list(struct Option *option, char *padname);
int init_globals(void);
int which_item(char *item);
int set_item(char *item, char **list);
int process_list(char *item, char **list, int count);
int process_items(char **items, int count);
int process_pad(char ***items, int *count);
int list_alloc(int count, struct list_struct *list, char *text);
