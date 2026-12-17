#include "config.h"
#include "gis.h"

#ifdef HAVE_FORK_AND_SETPGID
#include <unistd.h>
#endif

/*
 * Fork a child with its own process group so background commands are
 * independent of terminal-generated signals sent to the parent group.
 * Return -1 on failure, 0 in the child, and its process ID in the parent.
 */
int G_fork(void)
{
#ifdef HAVE_FORK_AND_SETPGID
    const pid_t child = fork();
    if (child == 0)
        setpgid(0, 0);
    return static_cast<int>(child);
#else
    return -1;
#endif
}
