/*************************************************************************
 *
 *  G__mapset_name(n)
 *      given the index, return the char string name of the n'th mapset
 *      from the mapset_name[] list. The first call will initialize
 *      the list.
 *
 * Internal routines
 *
 *   get_list_of_mapsets()
 *      sets up the mapset_name[] list from the mapset
 *
 * Data structures
 *   mapset_name[]  list of mapset names
 *   nmapset        number of names in the above list
 *
 *************************************************************************/

#include <climits>
#include <cstring>
#include <fstream>
#include "gis.h"
#include "gis_paths.h"
#include "glocale.h"

static char **mapset_name ;
static char **mapset_name2 ;
static int nmapset = 0;
static int nmapset2 = 0;
static int new_mapset(const char *name);
static int get_list_of_mapsets(void);

char *G__mapset_name (int n)
{
/*
 * first call will detect no mapsets in list
 * and go look up the list
 */
    if (nmapset == 0)
	get_list_of_mapsets();
/*
 * must not run off the bounds of the list
 */
    if (n < 0 || n >= nmapset)
	return ( (char *) NULL);

    return mapset_name[n];
}

static int get_list_of_mapsets(void)
{
    std::string name;

/*
 * the list of mapsets is in SEARCH_PATH file in the mapset
 */
    mapset_name = NULL;
    std::ifstream path(gis_file_path(nullptr, "SEARCH_PATH", G_mapset()));
    while (path >> name)
        if (G__mapset_permissions(name.data()) >= 0)
            new_mapset(name.c_str());
/*
 * if no list, then set the list to the current mapset followed
 * by PERMANENT
 */
    if (!nmapset)
    {
	char perm[] = "PERMANENT";
	char *cur;

	cur = G_mapset();

	new_mapset (cur);
	if (strcmp(perm, cur) != 0 && G__mapset_permissions (perm) >= 0)
	    new_mapset (perm);
    }

    return 0;
}

static int new_mapset(const char *name)
{
/*
 * extend mapset name list and store name
 * note: assumes G_realloc will become G_malloc if mapset_name == NULL
 */
    if (nmapset >= INT_MAX / static_cast<int>(sizeof *mapset_name))
        G_fatal_error(_("Too many mapsets in SEARCH_PATH"));
    ++nmapset;
    mapset_name = static_cast<char **>(
        G_realloc(mapset_name, nmapset * static_cast<int>(sizeof *mapset_name)));
    mapset_name[nmapset-1] = G_store (name);

    return 0;
}


int G__create_alt_search_path(void)
{
    nmapset2 = nmapset;
    mapset_name2 = mapset_name;

    nmapset = 0;

    return 0;
}

int G__switch_search_path(void)
{
    int n;
    char **names;

    n = nmapset2;
    names = mapset_name2;

    nmapset2 = nmapset;
    mapset_name2 = mapset_name;

    nmapset = n;
    mapset_name = names;

    return 0;
}

int G_reset_mapsets(void)
{
    nmapset=0;

    return 0;
}
