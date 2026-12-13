#ifndef GRASS_LINKM_H
#define GRASS_LINKM_H

#ifndef FILE
#  include <stdio.h>
#endif

#define VOID_T char

#define PTR_CNT 10

struct link_head {
    VOID_T **ptr_array;		/* array of pointers to chunks */
    int max_ptr;		/* num of chunks alloced */
    int alloced;		/* size of ptr_array */
    int chunk_size;		/* size of alloc chucks in units */
    int unit_size;		/* size of each user defined unit */
    VOID_T *Unused;		/* Unused list pointer */
    int exit_flag;		/* exit on error ? */
};

#ifdef __cplusplus
extern "C" {
#endif

/* destroy.c */
void link_destroy(struct link_head *head, VOID_T *ptr);
/* dispose.cpp */
void link_dispose(struct link_head *head, VOID_T *ptr);
/* init.cpp */
void link_set_chunk_size(int size);
void link_exit_on_error(int flag);
struct link_head *link_init(int size);
void link_cleanup(struct link_head *head);
/* new.cpp */
struct link_head *link_new(struct link_head *head);
/* next.cpp */
VOID_T *link__get_next(VOID_T *list);
void link__set_next(VOID_T *list, VOID_T *next);
/* oom.cpp */
int link_out_of_memory(void);

#ifdef __cplusplus
}
#endif

#endif
