#include "gis.h"
struct list
{
    char **element;	/* list of related elements */
    char *alias;	/* element alias */
    char **desc;	/* description of elements */
    char *text;		/* menu text */
    int nelem;		/* number of elements */
    char status;
};

#ifdef MAIN
    int nlist;
    struct list *list;
#endif

    extern int nlist;
    extern struct list *list;

#define REMOVE 1
#define RENAME 2
#define COPY   3
#define LIST   4

/* add_elem.c */
int add_element(char *element, char *description);
/* ask.cpp */
char *ask_old(int index, const char *prompt, char *name);
char *ask_new(int index, const char *prompt, char *name);
char *ask_in_mapset(int index, const char *prompt, char *name);
/* copyfile.c */
int copyfile(char *element, char *source, char *mapset, char *target);
/* do_copy.c */
int do_copy(int index, char *source, char *mapset, char *target);
/* do_list.c */
int do_list(int index, char *mapset);
/* do_remove.c */
int do_remove(int index, char *name);
/* do_rename.c */
int do_rename(int index, char *source, char *target);
/* empty.c */
int empty(char *element);
/* find.c */
char *find(int index, char *name, char *mapset);
/* get_len.c */
int get_description_len(int index);
/* menu.cpp */
int menu(int operation);
int build_menu(void);
int free_menu(void);
int display_menu(void);
/* read_list.c */
int read_list(int check_if_empty);
/* show_elem.c */
int show_elements(void);
/* sighold.c */
int hold_signals(int hold);
