/*
 * $Id$
 *
 ****************************************************************************
 *
 * MODULE:       GRASS 5 gis library, list.cpp
 * AUTHOR(S):    unknown
 * PURPOSE:      list elements
 * COPYRIGHT:    (C) 2000 by the GRASS Development Team
 *
 *               This program is free software under the GNU General Public
 *   	    	 License (>=v2). Read the file COPYING that comes with GRASS
 *   	    	 for details.
 *
 *****************************************************************************/

/**********************************************************************
 *  G_list_element (element, desc, mapset, lister)
 *
 *      char *element    database element (eg, "cell", "cellhd", etc)
 *      char *desc       desc for element (if NULL, element is used)
 *      char *mapset     mapset to be listed.
 *                       "" to list all mapsets in mapset search list
 *                       "." will list current mapset
 *
 *      int (*lister)()  if given will call this routine to get a list
 *                       title. NULL if no titles desired.
 *
 *                       lister (name, mapset, buf)
 *                       char *name, *mapset, *buf
 *
 *                       given file 'name', and 'mapset',
 *                       lister() should copy a string into 'buf'
 *
 *                       when called with name == "", should set buf
 *                       to general title for mapset list.
 *
 *   General purpose list function. Will list files from all mapsets
 *   in the mapset list for a specified database element.
 *
 *   note:
 *      output is to stdout or piped through the configured pager
 *********************************************************************/

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <signal.h>
#include <vector>
#include "gis.h"
#include <gis/gis_paths.h>
#include <gis/gis_terminal.h>
#include "glocale.h"

static volatile sig_atomic_t broken_pipe;
static int hit_return = 0;
static int list_element(FILE *out, const char *element, const char *desc,
                        char *mapset, G_element_lister *lister);

#ifdef SIGPIPE
static void sigpipe_catch(int signal_number)
{
    broken_pipe = 1;
    signal(signal_number, sigpipe_catch);
}
#endif

int G_set_list_hit_return(int flag)
{
    hit_return = flag;
    return 0;
}

int G_list_element(char *element, const char *desc, char *mapset, G_element_lister *lister)
{
/* must catch broken pipe in case "more" quits */
    broken_pipe = 0;
#ifdef SIGPIPE
    void (*sigpipe)(int) = signal(SIGPIPE, sigpipe_catch);
#endif

    if (!desc || !*desc)
        desc = element;

/*
 * G_popen() the configured pager to page the output
 */
    FILE *output = stdout;
    const char *pager = getenv("GRASS_PAGER");
    if (gis_isatty(1) && pager && *pager)
    {
        if (FILE *pipe = G_popen(pager, "w"))
            output = pipe;
    }
    fprintf(output, "----------------------------------------------\n");

/*
 * if no specific mapset is requested, list the mapsets
 * from the mapset search list
 * otherwise just list the specified mapset
 */
    int count = 0;
    if (!mapset || !*mapset)
    {
        for (int index = 0; !broken_pipe && (mapset = G_mapset_name(index)); ++index)
            count += list_element(output, element, desc, mapset, lister);
    }
    else
        count += list_element(output, element, desc, mapset, lister);

    if (!broken_pipe)
    {
        if (count == 0)
            fprintf(output, _("no %s files available\n"), desc);

        fprintf(output, "----------------------------------------------\n");
    }

/*
 * close the pager
 */
    if (output != stdout)
        G_pclose(output);
#ifdef SIGPIPE
    signal(SIGPIPE, sigpipe);
#endif

    if (hit_return && gis_isatty(1))
    {
        fprintf(stderr, _("hit RETURN to continue -->"));
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }
    return 0;
}

static int list_element(FILE *out, const char *element, const char *desc,
                        char *mapset, G_element_lister *lister)
{
/*
 * convert . to current mapset
 */
    if (strcmp(mapset, ".") == 0)
        mapset = G_mapset();

/*
 * get the full name of the GIS directory within the mapset
 * and list its contents (if it exists)
 *
 * pass each filename separately to the optional lister() callback
 */
    const std::string path = gis_file_path(element, nullptr, mapset);
    std::vector<std::string> names;
    std::error_code error;
    const std::filesystem::directory_iterator end;
    for (std::filesystem::directory_iterator entry(path, error);
         !error && entry != end; entry.increment(error))
    {
        const std::string name = entry->path().filename().string();
        if (!name.empty() && name.front() != '.')
            names.push_back(name);
    }
    std::sort(names.begin(), names.end());
    if (names.empty())
        return 0;

    fprintf(out, _("%s files available in mapset %s:\n"), desc, mapset);
/*
 * request a title from lister() before passing it the names
 * otherwise only show the filenames.
 */
    if (lister)
    {
        char title[400] = {};
        char name[30] = {};
        lister(name, mapset, title);
        if (*title)
            fprintf(out, "\n%-18s %-.60s\n", name, title);
    }

    int count = 0;
    for (const std::string &entry : names)
    {
        if (broken_pipe)
            break;
        if (lister)
        {
            char title[400] = {};
            char name[400];
            /* Directory entries already have no listing newline to strip. */
            snprintf(name, sizeof name, "%s", entry.c_str());
            lister(name, mapset, title);
            fprintf(out, "%-18s %-.60s\n", name, title);
        }
        else
            fprintf(out, "%s\n", entry.c_str());
        ++count;
    }
    if (!broken_pipe && count > 0)
        fprintf(out, "\n");
    return count;
}
