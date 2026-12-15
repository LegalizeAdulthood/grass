#ifndef GRASS_EDIT_H
#define GRASS_EDIT_H

#include "gis.h"

#ifdef __cplusplus
extern "C" {
#endif

/* edit_cats.cpp */
int E_edit_cats(char *name, struct Categories *categories, int option);
int E_edit_fp_cats(char *name, struct Categories *categories);

/* edit_cellhd.cpp */
int E_edit_cellhd(struct Cell_head *region, int type);

/* edit_hist.cpp */
int E_edit_history(struct History *history);

#ifdef __cplusplus
}
#endif

#endif
