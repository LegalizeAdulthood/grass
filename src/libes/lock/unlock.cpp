#include "lock.h"
#include "lock_platform.h"

#include <cstdio>

/*!
 * \brief remove a lock
 *
 * This routine releases the
 * lock by unlinking <b>file.</b> This routine does NOT check to see that the
 * process unlocking the file is the one which created the lock. The file is
 * simply unlinked. Programs should of course unlock the lock if they created it.
 * (Note, however, that the mechanism correctly handles abandoned locks.)
 * Return codes:
 * 1 ok. lock file was removed
 * 0 ok. lock file was never there
 * -1 error. lock file remained after attempt to remove it.

 *
 *  \param file
 *  \return int
 */

int unlock_file(char *file)
{
    if (!lock_file_exists(file))
        return 0;
    std::remove(file);
    if (!lock_file_exists(file))
        return 1;
    return -1;
}
