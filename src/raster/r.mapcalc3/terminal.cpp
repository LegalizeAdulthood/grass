#include "mapcalc.h"

#if defined(HAVE_UNISTD_H)
#include <unistd.h>
#elif defined(HAVE_IO_H)
#include <io.h>
#endif

bool mapcalc_stream_is_terminal(FILE *stream)
{
#if defined(HAVE_UNISTD_H)
    return isatty(fileno(stream)) != 0;
#elif defined(HAVE_IO_H)
    return _isatty(_fileno(stream)) != 0;
#else
    (void)stream;
    return false;
#endif
}
