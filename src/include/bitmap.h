#ifndef __GRASS_BITMAP__
#define __GRASS_BITMAP__

#define BM_MAGIC  2

#define BM_TEXT      "BITMAP"
#define BM_TEXT_LEN  6

#define BM_FLAT      0
#define BM_NOTSPARSE 0
#define BM_SPARSE    1

#ifndef GRASS_LINKM_H
#include "linkm.h"
#endif

struct BM {
    int rows;
    int cols;
    int bytes;
    unsigned char *data;
    int sparse;
    /* char *token; */
    struct link_head *token;
};


struct BMlink {
    short count;
    char val;
    struct BMlink *next;
};

#ifndef _STDIO_H
#include <stdio.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* bitmap.cpp */
struct BM *BM_create(int x, int y);
int BM_destroy(struct BM *map);
int BM_set_mode(int mode, int size);
int BM_set(struct BM *map, int x, int y, int val);
int BM_get(struct BM *map, int x, int y);
int BM_get_map_size(struct BM *map);
int BM_file_write(FILE *fp, struct BM *map);
struct BM *BM_file_read(FILE *fp);
/* sparse.cpp */
struct BM *BM_create_sparse(int x, int y);
int BM_destroy_sparse(struct BM *map);
int BM_set_sparse(struct BM *map, int x, int y, int val);
int BM_get_sparse(struct BM *map, int x, int y);
int BM_get_map_size_sparse(struct BM *map);
int BM_dump_map_sparse(struct BM *map);
int BM_dump_map_row_sparse(struct BM *map, int y);
int BM_file_write_sparse(FILE *fp, struct BM *map);

#ifdef __cplusplus
}
#endif

#endif  /*  __GRASS_BITMAP__  */
