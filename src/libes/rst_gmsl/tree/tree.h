/*-
 * Written by H. Mitasova, I. Kosinovsky, D. Gerdes Fall 1993
 * University of Illinois
 * US Army Construction Engineering Research Lab
 * Copyright 1993, H. Mitasova (University of Illinois),
 * I. Kosinovsky, (USA-CERL), and D.Gerdes (USA-CERL)
 *
 * updated by Mitasova Nov. 96, no changes necessary
 */


#ifndef TREE_H

#define TREE_H

#define VOID_T char


struct multfunc {
    int (*compare)(struct triple *point, struct quaddata *region);
    struct quaddata **(*divide_data)(struct quaddata *region, int count, double spacing);
    int (*add_data)(struct triple *point, struct quaddata *region, double spacing);
    int (*intersect)(struct quaddata *query, struct quaddata *region);
    int (*division_check)(struct quaddata *region, int count);
    int (*get_points)(struct quaddata *query, struct quaddata *region, int count);
};

struct tree_info {
  struct multfunc *functions;
  double dmin;
  int kmax;
  struct multtree *root;
};

struct multtree {
  struct quaddata *data;
  struct multtree **leafs;
  struct multtree *parent;
  int    multant;
};

struct multfunc *MT_functions_new(int (*compare)(struct triple *point, struct quaddata *region),
      struct quaddata **(*divide_data)(struct quaddata *region, int count, double spacing),
      int (*add_data)(struct triple *point, struct quaddata *region, double spacing),
      int (*intersect)(struct quaddata *query, struct quaddata *region),
      int (*division_check)(struct quaddata *region, int count),
      int (*get_points)(struct quaddata *query, struct quaddata *region, int count));
struct tree_info * MT_tree_info_new(struct multtree *root,
    struct multfunc *functions, double dmin, int kmax);
struct multtree * MT_tree_new(struct quaddata *data,
    struct multtree **leafs, struct multtree *parent, int multant);
int MT_insert(struct triple *point, struct tree_info *info,
    struct multtree *tree, int n_leafs);
int MT_divide(struct tree_info *info, struct multtree *tree, int n_leafs);
int MT_region_data(struct tree_info *info, struct multtree *tree,
    struct quaddata *data, int MAX, int n_leafs);

#endif
