#include "gis.h"
#include "config.h"
#if defined(HAVE_UNISTD_H)
#include <unistd.h>
#elif defined(HAVE_IO_H)
#include <io.h>
#endif
#include <stdlib.h>

int get_cats (char *name)
{
    char *mapset ;
    struct Categories cats ;
    CELL cat;
    FILE *fd;
    static char *tempfile = NULL;


    char element[] = "cell";
    char any_mapset[] = "";
    mapset = G_find_file(element, name, any_mapset);
    if (!mapset)
    {
	fprintf (stderr, "Cell file [%s] not found\n", name) ;
	return -1 ;
    }

/* read the category data */
    if(G_read_cats(name, mapset, &cats) < 0)
	return 0;

/* run this thru "more" if input is the keyboard */
    fd = NULL;
    #if defined(HAVE_UNISTD_H)
    const bool terminal = isatty(fileno(stdin)) != 0;
#elif defined(HAVE_IO_H)
    const bool terminal = _isatty(_fileno(stdin)) != 0;
#else
    const bool terminal = false;
#endif
    const char *pager = getenv("GRASS_PAGER");
    if (terminal && pager && *pager)
    {
	if (tempfile == NULL)
	    tempfile = G_tempfile();
	fd = fopen (tempfile, "w");
	if (fd == NULL)
	    G_warning ("No temp files available");
    }
    if (fd == NULL)
	fd = stdout;

/* write the cat data structure */
    fprintf (fd, "Categories for raster file [%s in %s]\n", name, mapset) ;

    fprintf (fd, "TITLE: %s\n", G_get_cats_title (&cats));

    for (cat = 0; cat <= cats.num; cat++)
	fprintf (fd, "%4ld %s\n", (long)cat, G_get_cat (cat, &cats));

    G_free_cats (&cats);

    if (fd != stdout)
    {
	char command[1024];

	fclose (fd);
	snprintf(command, sizeof(command), "%s \"%s\"", pager, tempfile);
	system(command);
	remove(tempfile);
    }

/* everything went okay if it got this far */
    return 1 ;
}
