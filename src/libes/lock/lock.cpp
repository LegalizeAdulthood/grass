/******************************************************************
* lock_file (file,pid)
*   char *file
*
*   this routine "locks" the file for process pid as follows:
*
*   1. if file exists, the old pid is read out of the file.
*
*      if the old pid and the new pid are the same, then
*      nothing more is done and the request is successful.
*
*      if this the old pid process is still running, the file is
*      considered locked.
*
*   2. if file does not exist, or if file exists but process is not
*      running (ie, lock was not removed), the file is locked for
*      process pid by writing pid into the file.
*
*
* note: since file is created by this routine, it shouldn't be
*       a file that is used for any other purpose.
*
*       also, this lock mechanism is advisory. programs must call this
*       routine and check the return status.
*
* returns:
*       1 ok lock is in place.
*       0 could not lock because another process has the file locked already
*      -1 error. could not create the lock file
*      -2 error. could not read the lock file.
*      -3 error. could not write the lock file.
******************************************************************/
#define OK 1
#define ALREADY_LOCKED 0
#define CANT_CREATE -1
#define CANT_READ -2
#define CANT_WRITE -3

#include "lock.h"
#include "lock_platform.h"

#include <cerrno>
#include <cstdio>

#ifdef _WIN32
#include <windows.h>
#else
#include <signal.h>
#include <sys/stat.h>
#endif

static bool get_pid(const char *file, int *old_pid);
static bool find_process(int pid);
static std::FILE *create_lock_file(const char *file);

/*!
 * \brief create a lock
 *
 * This routine
 * decides if the lock can be set and, if so, sets the lock. If <b>file</b>
 * does not exist, the lock is set by creating the file and writing the
 * <b>pid</b> (process id) into the <b>file.</b> If <b>file</b> exists, the
 * lock may still be active, or it may have been abandoned. To determine this, an
 * integer is read out of the file. This integer is taken to be the process id
 * for the process which created the lock. If this process is still running, the
 * lock is still active and the lock request is denied. Otherwise the lock is
 * considered to have been abandoned, and the lock is set by writing the
 * <b>pid</b> into the <b>file.</b>
 * Return codes:
 * 1 ok, lock request was successful
 * 0 sorry, another process already has the file locked
 * -1 error. could not create the file
 * -2 error. could not read the file
 * -3 error. could not write the file

 *
 *  \param file
 *  \param pid
 *  \return int
 */

int lock_file(char *file, int lock_pid)
{
    if (lock_file_exists(file)) /* file exists */
    {
        int old_pid;
        for (int attempt = 0; attempt < 2; ++attempt)
        {
            if (get_pid(file, &old_pid))
            {
                if (lock_pid == old_pid)
                    return OK;
                if (find_process(old_pid))
                    return ALREADY_LOCKED;
                break;
            }
            if (attempt == 0)
            {
                /* allow time for file creator to write its pid */
#ifdef _WIN32
                Sleep(2000);
#else
                sleep(2);
#endif
            }
        }
    }

    std::FILE *lock = create_lock_file(file);
    if (lock == nullptr)
        return CANT_CREATE;
    const bool written = std::fwrite(&lock_pid, sizeof lock_pid, 1, lock) == 1;
    const int close_status = std::fclose(lock);
    return written && close_status == 0 ? OK : CANT_WRITE;
}

static bool get_pid(const char *file, int *old_pid)
{
    std::FILE *lock = std::fopen(file, "rb");
    if (lock == nullptr)
        return false;
    const bool read_pid = std::fread(old_pid, sizeof *old_pid, 1, lock) == 1;
    std::fclose(lock);
    return read_pid;
}

static bool find_process(int pid)
{
    if (pid <= 0)
        return false;

#ifdef _WIN32
    /* The old MinGW branch skipped locking as a temporary workaround. */
    HANDLE process = OpenProcess(SYNCHRONIZE, FALSE, static_cast<DWORD>(pid));
    if (process == nullptr)
        return GetLastError() != ERROR_INVALID_PARAMETER;
    const DWORD status = WaitForSingleObject(process, 0);
    CloseHandle(process);
    return status != WAIT_OBJECT_0;
#else
    /* attempt to kill pid with NULL signal. if success, then
       process pid is still running. otherwise, must check if
       kill failed because no such process, or because user is
       not owner of process
    */
    if (kill(pid, 0) == 0)
        return true;
    return errno != ESRCH;
#endif
}

static std::FILE *create_lock_file(const char *file)
{
#ifndef _WIN32
    const mode_t previous_mask = umask(0);
#endif
    std::remove(file);
    std::FILE *lock = std::fopen(file, "wb");
#ifndef _WIN32
    umask(previous_mask);
#endif
    return lock;
}
