#if !defined(USE_NLS) || USE_NLS
#include "config.h"
#endif

extern char * G_gettext(const char *, const char *);

#if defined(USE_NLS) && USE_NLS && defined(HAVE_LIBINTL_H)
#include <libintl.h>
#define _(str) G_gettext(PACKAGE,(str))
#else
#define _(str) (str)
#endif
