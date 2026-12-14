#ifndef GRASS_LOCK_H
#define GRASS_LOCK_H

#ifdef __cplusplus
extern "C" {
#endif

int lock_file(char *file, int lock_pid);
int unlock_file(char *file);

#ifdef __cplusplus
}
#endif

#endif
