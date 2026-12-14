#ifndef GRASS_BTREE_H
#define GRASS_BTREE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef int (*BTREE_COMPARE)(const char *left, const char *right);

typedef struct
{
    char *key;
    char *data;
    int left;
    int right;
} BTREE_NODE;

typedef struct
{
    BTREE_NODE *node ;  /* tree of values */
    int tlen ;          /* allocated tree size */
    int N;              /* number of actual nodes in tree */
    int incr;		/* number of nodes to add at a time */
    int cur;
    BTREE_COMPARE cmp;	/* routine to compare keys */
} BTREE ;

/* create.cpp */
int btree_create(BTREE *tree, BTREE_COMPARE cmp, int incr);
/* find.cpp */
int btree_find(BTREE *tree, char *key, char **data);
/* free.cpp */
int btree_free(BTREE *tree);
/* next.cpp */
int btree_next(BTREE *tree, char **key, char **data);
/* rewind.cpp */
int btree_rewind(BTREE *tree);
/* update.cpp */
int btree_update(BTREE *tree, char *key, int keylen, char *data, int datalen);

#ifdef __cplusplus
}
#endif

#endif
