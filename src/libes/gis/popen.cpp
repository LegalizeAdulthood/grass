#include "config.h"
#include "gis.h"

#include <gis/gis_signal.h>
#include <string.h>

FILE *G_popen(const char *command, const char *mode)
{
    fflush(stdout);
    fflush(stderr);

    /* setvbuf(stdout, NULL, _IONBF, 0); */

    /* The library gives the child the opposite end of the pipe. */
#ifdef HAVE_CRT_POPEN
    return _popen(command, mode);
#elif defined(HAVE_POSIX_POPEN)
    /* POSIX pipes are already binary. Keep the modes accepted by fdopen. */
    if (strcmp(mode, "rb") == 0)
        mode = "r";
    else if (strcmp(mode, "wb") == 0)
        mode = "w";
    return popen(command, mode);
#endif
}

int G_pclose(FILE *stream)
{
    const GisIgnoredSignal interrupt(SIGINT);
#ifdef SIGHUP
    const GisIgnoredSignal hangup(SIGHUP);
#endif
#ifdef SIGQUIT
    const GisIgnoredSignal quit(SIGQUIT);
#endif

#ifdef HAVE_CRT_POPEN
    const int status = _pclose(stream);
#elif defined(HAVE_POSIX_POPEN)
    const int status = pclose(stream);
#endif

    return status;
}
