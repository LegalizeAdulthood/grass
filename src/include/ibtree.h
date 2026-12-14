#ifndef GRASS_IBTREE_H
#define GRASS_IBTREE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef int (*IBTREE_COMPARE)(int left, int right);

typedef struct
{
    int key;
    int data;
    int left;
    int right;
} IBTREE_NODE;

typedef struct
{
    IBTREE_NODE *node ;  /* tree of values */
    int tlen ;          /* allocated tree size */
    int N;              /* number of actual nodes in tree */
    int incr;		/* number of nodes to add at a time */
    int cur;
    IBTREE_COMPARE cmp;	/* routine to compare keys */
} IBTREE ;

int ibtree_create(IBTREE *tree, IBTREE_COMPARE cmp, int incr);
int ibtree_find(IBTREE *tree, int key, int *data);
int ibtree_free(IBTREE *tree);
int ibtree_next(IBTREE *tree, int *key, int *data);
int ibtree_rewind(IBTREE *tree);
int Btree_init(void);
int Btree_add(int key);
int Btree_report(void);
int ibtree_update(IBTREE *tree, int key, int data);

#ifdef __cplusplus
}
#endif

#endif
