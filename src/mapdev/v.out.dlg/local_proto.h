#include "dlg_export_layout.h"

/* export_dlg.c */
int main(int argc, char *argv[]);
/* v.export_dlg.c */
int main(int argc, char **argv);
int export_dlg(char *name, char *mapset, char *output);
/* write_areas.c */
int write_dlg_areas ( struct Map_info *, FILE *);
/* write_head.c */
int write_dlg_head(struct Map_info *, struct dig_head *, FILE *);
int line1(struct Map_info *, struct dig_head *, FILE *);
int line2(struct Map_info *, struct dig_head *, FILE *);
int line3(struct Map_info *, struct dig_head *, FILE *);
int line4(struct Map_info *, struct dig_head *, FILE *);
int line5_9(struct Map_info *, struct dig_head *, FILE *);
int line10(struct Map_info *, struct dig_head *, FILE *);
int line11_14(struct Map_info *, struct dig_head *, FILE *);
int line15(struct Map_info *, struct dig_head *, FILE *);
char *dtype(double, int, int);
/* write_lines.c */
int write_dlg_lines ( struct Map_info *, FILE *);
