/* assign_color.cpp */
int assign_color(char *map, char *mapset, int minimum, int maximum,
                 struct ctable *palette, char device[]);
/* command.c */
int stash_away(int position, char *option);
/* range.cpp */
int quick_range(char *map, char *mapset, long *min, long *max);
int slow_range(char *map, char *mapset, long *min, long *max);
/* readfile.cpp */
int readfile(char *device, char *name);
