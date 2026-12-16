/* Col.c */
int CountColumns(char *text);
int GetColumn(char *text, int column, char *value);
/* CountCats.c */
int CountCats(FILE *input, int category_column);
/* CountLines.c */
int CountLines(FILE *input);
/* DO_txt_file.c */
int DO_txt_file(char *input, char *output);
/* FindAtt_Cat.c */
int FindAttAndCat(FILE *input, int attribute_column, int category_column,
                  int id_column, int id, char *text, int *category);
/* FindIDColumn.c */
int FindIDColumn(FILE *input);
#ifdef GRASS_VECT_H
/* GenToDig.c */
int GenToDigArea(FILE *input, struct Map_info *map, int neatline, char *name);
int GenToDigLine(FILE *input, struct Map_info *map, int neatline, char *name);
int GenToDig(int type, FILE *input, struct Map_info *map, int neatline, char *name);
#endif
/* process_inp.c */
int process_inp(char *line);
