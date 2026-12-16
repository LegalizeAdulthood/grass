/* A_labs_inter.c */
int GenToDigAreaLabels(FILE *points, FILE *text, FILE *attributes, char *name);
/* Build_inter.c */
int BuildDig(char *coverage, int neatline, FILE *lines, FILE *points,
             FILE *text, FILE *attributes, struct Map_info *map, char *name);
/* L_labs_inter.c */
int GenToLabelledDigLines(FILE *lines, FILE *text, FILE *attributes,
                          struct Map_info *map, char *name);

#include "v_in_arc.h"
