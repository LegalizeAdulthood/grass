#ifndef GRASS_WINDOW_STATE_H
#define GRASS_WINDOW_STATE_H

#include "gis.h"

#ifdef __cplusplus
extern "C" {
#endif

extern struct Cell_head grass_window; /* Contains the current window */
extern int grass_window_set;         /* Flag: window set? */

#ifdef __cplusplus
}
#endif

#endif
