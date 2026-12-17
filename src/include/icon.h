#ifndef GRASS_ICON_H
#define GRASS_ICON_H

#include <stdio.h>

#define ICON struct _icon
struct _icon
{
    int nrows;
    int ncols;
    int xref;
    int yref;
    char **map;
};

char *ask_icon_any(char *prompt, char *name, int warn);
char *ask_icon_new(char *prompt, char *name);
char *ask_icon_old(char *prompt, char *name);
int get_icon(char *name, char *mapset, ICON *icon);
int get_default_icon(ICON *icon);
int put_icon(char *name, ICON *icon);
int read_icon(FILE *file, ICON *icon);
int release_icon(ICON *icon);
int scale_icon(ICON *original, ICON *scaled, float scale);
int write_icon(FILE *file, ICON *icon, int with_comments);
#endif
