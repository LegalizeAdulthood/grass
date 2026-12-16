#ifndef GRASS_ACCESS_LOCAL_PROTO_H
#define GRASS_ACCESS_LOCAL_PROTO_H

int ask_perms(int *group, int *other);
char *explain_perms(int group, int other, int will);
int get_perms(const char *path, int *perms, int *group, int *other);
int set_perms(const char *path, int perms, int group, int other);
int verify_perms(int group, int other);

#endif
