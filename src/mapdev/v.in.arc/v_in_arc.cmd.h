/* A_labs_cmd.c */
int GenToDigAreaLabels(FILE *points, FILE *text, FILE *attributes,
                       char *name, int id_column, int category_column,
                       int attribute_column);
/* Build_cmd.c */
int BuildDig(int coverage, int neatline, FILE *lines, FILE *points,
             FILE *text, FILE *attributes, struct Map_info *map, char *name,
             int id_column, int category_column, int attribute_column);
/* L_labs_cmd.c */
int GenToLabelledDigLines(FILE *lines, FILE *text, FILE *attributes,
                          struct Map_info *map, char *name, int id_column,
                          int category_column, int attribute_column);

#include "v_in_arc.h"
