#ifndef GRASS_D_H
#define GRASS_D_H

#ifdef __cplusplus
extern "C" {
#endif

int Dcell(char *name, char *mapset, int overlay);
int Dchoose(char *name);
int Dclearscreen(void);
int Derase(char *color);
int Dnew(char *name, float bottom, float top, float left, float right);
int Dremove(char *name);
int Dscreen(void);

#ifdef __cplusplus
}
#endif

#endif
