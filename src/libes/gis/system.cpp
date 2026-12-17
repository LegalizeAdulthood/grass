#include <errno.h>
#include <stdlib.h>
#include "config.h"
#ifdef HAVE_FORK_EXECL_WAIT
#include <unistd.h>
#include <sys/wait.h>
#endif
#include "gis.h"
#include "glocale.h"
/****************************************************************
 * G_system (command)
 *     char *command;
 *
 * This is essentially the UNIX system() call, except for the signal
 * handling. During the call, user generated signals (intr, quit)
 * for the parent are ignored, but allowed for the child. Parent
 * signals are reset upon completion.
 *
 * This routine is useful for menu type programs that need to run
 * external commands and allow these commands to be interrupted by
 * the user without killing the menu itself.
 *
 * Note: if you want the signal settings to be the same for the
 * parent and the command being run, set them yourself and use
 * the UNIX system() call instead.
 ****************************************************************/

#include <gis/gis_signal.h>
#include <stdio.h>


/*!
 * \brief run a shell level command
 *
 * The shell level
 * <b>command</b> is executed. Interrupt signals for the parent module are
 * ignored during the call. Interrupt signals for the <b>command</b> are
 * enabled. The interrupt signals for the parent are restored to their previous
 * settings upon return.
 * G_system(~) returns the same value as system(~), which is essentially the
 * exit status of the <b>command.</b> See UNIX manual system(1) for details.
 *
 *  \param command
 *  \return int
 */

int G_system(char *command)
{
    if (!command)
        return system(nullptr);

#ifdef HAVE_FORK_EXECL_WAIT
    const GisIgnoredSignal interrupt(SIGINT);
#ifdef SIGQUIT
    const GisIgnoredSignal quit(SIGQUIT);
#endif

    fflush(stdout);
    fflush(stderr);

    const pid_t child = fork();
    if (child == 0) {
        signal(SIGINT, SIG_DFL);
#ifdef SIGQUIT
        signal(SIGQUIT, SIG_DFL);
#endif
        execl("/bin/sh", "sh", "-c", command, static_cast<char *>(nullptr));
        _exit(127);
    }

    int status = -1;
    if (child < 0)
        fprintf(stderr, "%s", _("WARNING: can not create a new process\n"));
    else {
        pid_t waited;
        do {
            waited = waitpid(child, &status, 0);
        } while (waited < 0 && errno == EINTR);
        if (waited < 0)
            status = -1;
    }

    return status;
#else
    return system(command);
#endif
}
