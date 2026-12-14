/******************************************************************
 *
 *  char *
 *  G_whoami()
 *
 *  Returns a string containing the name of the current user.
 *
 *  Try getlogin() first, then go to paswd file
 *  However, some masscomp getlogin() fails in ucb universe
 *  This is because the ttyname(0) rotuine fails in ucb universe.
 *  So check for this too.
 *
 *****************************************************************/
#ifdef _WIN32
#include <stdlib.h>
#else
#include <unistd.h>
#include <pwd.h>
#endif

#include "gis.h"


/*!
 * \brief user's name
 *
 * Returns a pointer to a string which is
 * the user's login name.
 *
 *  \param ~
 *  \return char * 
 */

char *G_whoami(void)
{
    static char *name = NULL;
#ifdef _WIN32
    if (!name)
    {
        const char *user = getenv("USERNAME");
        if (user && *user)
            name = G_store(user);
    }
#else
#ifdef COMMENTED_OUT

    if (name == NULL)
    {
	char *x;
	x = ttyname(0);
	if (x && *x)
	{
	    x = getlogin();
	    if (x && *x)
		name = G_store (x);
	}
    }
#endif /* COMMENTED_OUT */

    if (name == NULL)
    {
	struct passwd *p;
	if((p = getpwuid (getuid())))
	    name = G_store (p->pw_name);
    }
#endif
    if (name == NULL)
        name = G_store("?");
    return name;
}
