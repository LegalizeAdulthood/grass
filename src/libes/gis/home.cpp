/*
 ****************************************************************
 * char *
 * G_home ()
 *
 *   returns char pointer to home directory for user
 *   dies if can't determine
 *
 * char *
 * G_internal_home()
 *
 *   returns char pointer to home directory for user
 *   NULL if can't determine
 *
 ***************************************************************/
#include <stdlib.h>
#include <string.h>
#include "gis.h"
#include "glocale.h"


/*!
 * \brief user's home directory
 *
 * Returns a pointer to a string
 * which is the full path name of the user's home directory.
 *
 *  \param ~
 *  \return char * 
 */

char *
G_home(void)
{
    char *home;
    
/*!
 * \brief user's home directory
 *
 * Returns a pointer to a string
 * which is the full path name of the user's home directory.
 *
 *  \param ~
 *  \return char * 
 */


    if ((home = G_internal_home()))
	return home;
    
    G_fatal_error (_("unable to determine user's home directory"));
    exit(-1);
}

char *
G_internal_home(void)
{
    static char *home = 0;

/* first call must get home
* execute the command "cd; pwd" and read the
* output to get the home directory
*/
    if (!home)
    {
#ifdef _WIN32
        const char *profile = getenv("USERPROFILE");
        if (profile && *profile)
            home = G_store(profile);
#else
        char buf[1024];
        FILE *fd = G_popen("cd; pwd", "r");
        if (fd)
        {
            if (fgets(buf, sizeof buf, fd))
            {
                buf[strcspn(buf, "\n")] = '\0';
                if (*buf)
                    home = G_store(buf);
            }
            G_pclose(fd);
        }
#endif
    }


    return home;
}
