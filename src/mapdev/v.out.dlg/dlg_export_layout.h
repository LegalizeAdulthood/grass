#pragma once

#include "Vect.h"

/* area_one.c */
int build_area_one(struct Map_info *map);
int fill_univ_info(struct Map_info *map, double north, double south,
                   double east, double west);
int get_univ_bbox(struct Map_info *map, double *north, double *south,
                  double *east, double *west);
/* shuffle_dots.c */
int shuffle_dots(struct Map_info *map);
/* struct_swap.c */
int line_swap(struct Map_info *map, int first, int second);
/* write.c */
int start_ints(void);
int write_ints(FILE *output, int count, plus_t *indices);
int end_ints(FILE *output);
int start_att(void);
int write_dlg_att(FILE *output, int major, int minor);
int end_att(FILE *output);
int start_coords(void);
int write_coords(FILE *output, int count, double *x, double *y);
int end_coords(FILE *output);
/* write_nodes.c */
int write_dlg_nodes(struct Map_info *map, FILE *output);

int debugf(const char *format, ...);
