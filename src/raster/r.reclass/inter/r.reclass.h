#ifndef GRASS_R_RECLASS_INTER_H
#define GRASS_R_RECLASS_INTER_H

#include "gis.h"

/* do_reclass.cpp */
int do_reclass(char *source, char *mapset, char *target,
               struct Categories *new_categories, const CELL *table,
               CELL min, CELL max);
/* dots.cpp */
int dots(const char *label, char *text, int width);
/* makemask.cpp */
int makemask(void);
int hitreturn(void);
/* maketable.cpp */
int maketable(struct Categories *categories, CELL *table, CELL min, CELL max,
              int mask);
/* maskinfo.cpp */
int maskinfo(void);
int reclass_text(char *text, struct Reclass *rules, int next);
int do_text(char *text, long first, long last);
/* set_cats.cpp */
CELL set_new_cats(struct Categories *categories, struct Categories *new_categories,
                  CELL *table, CELL min, CELL max);

#endif
