/*
 ****************************************************************
 * GIS environment routines
 *
 ***************************************************************
 * char *
 * G_getenv (name)
 *
 *   returns char pointer to value for name
 *   dies if name not set
 *
 ***************************************************************
 * G_setenv (name, value)
 *
 *   sets environment name to value
 *     if value is NULL, becomes an G_unsetenv (name)
 *   updates .gisrc
 *
 ***************************************************************
 * G_unsetenv (name)
 *
 *   remove name from environment
 *   updates .gisrc
 *
 ***************************************************************
 * char *
 * G_getenv_optional (name)
 *
 *   returns char pointer to value for name
 *   returns NULL if name not set
 *
 ***************************************************************
 * G_setenv_in_memory (name, value)
 *
 *   sets environment name to value
 *   does NOT update .gisrc
 *
 ***************************************************************
 * G_write_env()
 *
 *   writes current environment to .gisrc
 ***************************************************************
 * char *
 * G_env_name (n)
 *
 *   returns environment variable name n
 *   for eample:
 *     for (n = 0; ; n++)
 *       if ((name = G_env_name(n)) == NULL)
 *          break;
 ***************************************************************/

#include <gis/implementation.h>
#include <fstream>
#include <string>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include "gis.h"
#include "glocale.h"

#define ENV struct env
ENV
{
    char *name;
    char *value;
} ;

static ENV *env = NULL;
static ENV *env2 = NULL;
static int count = 0;
static int count2 = 0;
static int init = 0;
static char *gisrc = NULL;

static int read_env(void);
static int set_env(const char *name, const char *value);
static int unset_env(const char *name);
static char *get_env(const char *name);
static int write_env (void);
static const char *gisrc_path(void);

static int 
read_env (void)
{
    if (init)
        return 1;

    init = 1;
    count = 0;

    const char *path = gisrc_path();
    if (!path)
        return 0;

    std::ifstream session(path);
    std::string line;
    while (std::getline(session, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const std::size_t separator = line.find(':');
        if (separator == std::string::npos)
            continue;

        line[separator] = '\0';
        char *name = line.data();
        char *value = name + separator + 1;
        G_strip(name);
        G_strip(value);
        if (*name && *value)
            set_env(name, value);
    }

    return 0;
}

static int set_env (const char *name, const char *value)
{
    int n;
    int empty;
    char *tv;

/* if value is NULL or empty string, convert into an unsetenv() */
    if(!value || !strlen(value))
    {
	unset_env (name);
	return 0;
    }

    tv = G_store (value);
    G_strip (tv);
    if (*tv == 0)
    {
	free (tv);
	unset_env (name);
	return 1;
    }

/*
* search the array
*   keep track of first empty slot
*   and look for name in the environment
*/
    empty = -1;
    for (n = 0; n < count; n++)
	if (!env[n].name)	/* mark empty slot found */
	    empty = n;
	else if (strcmp (env[n].name, name) == 0)
	{
	    env[n].value = tv;
	    return 1;
	}

/* add name to env: to empty slot if any */
    if (empty >= 0)
    {
	env[empty].name = G_store (name);
	env[empty].value = tv;
	return 0;
    }

/* must increase the env list and add in */
    if ((n = count++))
	env = static_cast<ENV *>(G_realloc(env, count * sizeof (ENV)));
    else
	env = static_cast<ENV *>(G_malloc(sizeof (ENV)));
    env[n].name = G_store (name);
    env[n].value = tv;

    return 0;
}

static int unset_env (const char *name)
{
    int n;

    for (n = 0; n < count; n++)
	if (env[n].name && (strcmp(env[n].name, name)==0))
	{
	    free (env[n].name);
	    env[n].name = 0;
	    return 1;
	}

    return 0;
}

static char *get_env(const char *name)
{
    int n;

    for (n = 0; n < count; n++)
	if (env[n].name && (strcmp(env[n].name, name)==0))
	    return env[n].value;

    return NULL;
}

static int write_env (void)
{
    FILE *fd;
    int n;
    char dummy[2];
    void (*sigint)(int)
#ifdef SIGQUIT
        , (*sigquit)(int)
#endif
;


/*
 * THIS CODE NEEDS TO BE PROTECTED FROM INTERRUPTS
 * If interrupted, it can wipe out the GISRC file
 */
    sigint  = signal (SIGINT,  SIG_IGN);
#ifdef SIGQUIT   
    sigquit = signal (SIGQUIT, SIG_IGN);
#endif
    const char *path = gisrc_path();
    if (path && (fd = fopen(path, "w")))
    {
	for (n = 0; n < count; n++)
	    if (env[n].name && env[n].value
	    && (sscanf (env[n].value,"%1s", dummy) == 1))
		fprintf(fd,"%s: %s\n", env[n].name, env[n].value);
	fclose (fd);
    }

    signal (SIGINT,  sigint);
#ifdef SIGQUIT    
    signal (SIGQUIT, sigquit);
#endif

    return 0;
}

static const char *gisrc_path(void)
{
    if (!gisrc)
	gisrc = getenv ("GISRC");

    if (!gisrc)
    {
	/* fprintf (stderr, "\7ERROR: GISRC - variable not set\n");
	sleep(3);
	exit(-1); */
	/* Roger Bivand 17 June 2000 */
	G_fatal_error(_("GISRC - variable not set"));
	return(NULL);
    }

    return gisrc;
}

char *G_getenv(const char *name)
{
    char *value;

    if ((value = G_getenv_optional(name)))
	return value;

    G_fatal_error(_("%s not set"), name);
    return NULL;
}

char *G_getenv_optional (const char *name)
{
    if (strcmp (name, "GISBASE") == 0)
	return getenv (name);

    read_env();

    return get_env (name);
}


/*!
 * \brief set GRASS environment
 *       variable
 * 
 *  \param name
 *  \param value
 *  \return int
 */

int G_setenv (const char *name, const char *value)
{
    read_env();
    set_env (name, value);
    write_env();
    return 0;
}

int G_setenv_in_memory (const char *name, const char *value)
{
    read_env();
    set_env (name, value);
    return 0;
}

int G_unsetenv (const char *name)
{
    read_env();
    unset_env (name);
    write_env();

    return 0;
}

int 
G_write_env (void)
{
    if (init)
	write_env();

    return 0;
}

char *G_env_name (int n)
{
    int i;

    read_env();
    if (n >= 0)
	for (i = 0; i < count; i++)
	    if (env[i].name && *env[i].name && (n-- == 0))
		return env[i].name;
    return NULL;
}

int G_read_env (void)
{
    init = 0;

    return 0;
}

int G_set_gisrc_file(const char *name)
{
    gisrc = NULL;
    if (name && *name)
	gisrc = G_store(name);

    return 0;
}

char *G_get_gisrc_file (void)
{
    return gisrc;
}

int G_create_alt_env (void)
{
    int i;

    read_env();

/* copy env to env2 */
    env2 = env;
    count2 = count;
    env = NULL;
    count = 0;

    for (i=0; i < count2; i++)
	if (env2[i].name)
	    set_env (env2[i].name, env2[i].value);

    return 0;
}

int G_switch_env (void)
{
    ENV *tmp;
    int n;

    n   = count;
    tmp = env;

    env   = env2;
    count = count2;

    env2   = tmp;
    count2 = n;

    return 0;
}
