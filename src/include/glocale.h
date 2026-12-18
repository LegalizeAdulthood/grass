#ifndef GRASS_GLOCALE_H
#define GRASS_GLOCALE_H

#ifndef USE_NLS
#include "config.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

char *G_gettext(const char *package, const char *msgid);

#ifdef __cplusplus
}
#endif

#if defined(USE_NLS) && USE_NLS
#define _(str) G_gettext(PACKAGE, (str))
#else
#define _(str) (str)
#endif

#endif
