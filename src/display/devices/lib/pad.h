
#ifndef _PAD_H_
#define _PAD_H_

typedef struct _list {
    char *value;
    struct _list *next;
} LIST;

typedef struct _item_ {
    char *name;
    LIST *list;
    struct _item_ *next, *prev;
} ITEM;

typedef struct _pad_ {
    char *name;
    ITEM *items;
    struct _pad_ *next, *prev;
} PAD;

PAD *current_pad(void);
PAD *select_pad(const char *name);
PAD *pad_list(void);
PAD *find_pad(const char *name);
int delete_pad(PAD *pad);
int create_pad(const char *name);
int append_item(PAD *pad, const char *name, const char *value, int replace);
int invent_pad(char *name);
int delete_item(PAD *pad, const char *name);
ITEM *find_item(PAD *pad, const char *name);

#endif /* _PAD_H_ */
