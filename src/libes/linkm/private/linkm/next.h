#ifndef GRASS_LINKM_NEXT_H
#define GRASS_LINKM_NEXT_H

#include "linkm.h"

#ifdef __cplusplus
extern "C" {
#endif

VOID_T *link_get_next(VOID_T *list);
void link_set_next(VOID_T *list, VOID_T *next);

#ifdef __cplusplus
}
#endif

#endif
