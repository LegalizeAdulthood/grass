#pragma once

struct quadruple;
struct octdata;


struct octfunc {
    int (*compare)(quadruple *point, octdata *data);
    octdata **(*divide_data)(octdata *data);
    int (*add_data)(quadruple *point, octdata *data);
    int (*intersect)(double xmin, double xmax, double ymin, double ymax,
                     double zmin, double zmax, octdata *data);
    int (*division_check)(octdata *data);
    int (*get_points)(quadruple *points, octdata *data, double xmin,
                      double xmax, double ymin, double ymax, double zmin,
                      double zmax, int maximum);
};

struct octtree {
  struct octdata *data;
  struct octtree **leafs;
  struct octtree *parent;
  struct octfunc *functions;
  int    octant;
};

struct octfunc *OT_functions_new(decltype(octfunc::compare) compare,
    decltype(octfunc::divide_data) divide_data, decltype(octfunc::add_data) add_data,
    decltype(octfunc::intersect) intersect, decltype(octfunc::division_check) division_check,
    decltype(octfunc::get_points) get_points);
struct octtree *OT_tree_new(struct octdata *data, struct octtree **leafs,
                          struct octtree *parent, struct octfunc *functions, int octant);
int OT_insert_oct(struct quadruple *point, struct octtree *tree);
int OT_divide_oct(struct octtree *tree);
int OT_region_data(struct octtree *tree, double xmin, double xmax,
                   double ymin, double ymax, double zmin, double zmax,
                   struct quadruple *points, int MAX);
