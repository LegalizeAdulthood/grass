#include <cstdint>
#include <limits>
#include <vector>
#include "gis.h"
#include "r.reclass.h"

int makemask (void)
{
    int i ;
    int ncats;
    char old_name[256], *old_mapset ;
    char real_name[256], real_mapset[256];
    int reclassed;

    struct Categories cats;
    struct Categories new_cats;


/* Get names for old and new files ********************************************/
    char prompt[] = "Enter name of data layer to be used for mask";
    old_mapset = G_ask_cell_old(prompt, old_name);
    if (old_mapset == NULL)
	return 0;

    reclassed = G_is_reclass (old_name, old_mapset, real_name, real_mapset);
    if (reclassed < 0)
	return 0;

/* Read category labels */
    if(G_read_cats(old_name, old_mapset, &cats) < 0)
	return 0;

/* allocate the reclass table */
    if (cats.num < 0 || cats.num == std::numeric_limits<CELL>::max())
	G_fatal_error ("Too many categories");

    std::vector<CELL> table(static_cast<size_t>(cats.num) + 1);

/* let the user build reclass table */
    if (maketable(&cats, table.data(), 0, cats.num, 1)) {
        G_free_cats(&cats);
        return 0;
    }
    ncats = -1;
    for (i=0; i <= cats.num; i++)
	if (table[i])
	{
	    table[i] = 1;
	    ncats = 0;
	}
    if (ncats < 0)
    {
	G_free_cats (&cats);
	fprintf (stdout,"No new categories specified. Mask not created\n");
	fflush(stdout);
	hitreturn();
	return 0;
    }

/* prepare the new category labels */
    char title[] = "";
    char label[] = "Mask data";
    G_init_cats(1, title, &new_cats);
    G_set_cat(1, label, &new_cats);

/* run reclass now */
    char target[] = "MASK";
    const int status = do_reclass(old_name, old_mapset, target, &new_cats, table.data(), 0, cats.num);
    G_free_cats (&cats);
    if (status)
        return 0;

/* Tell the user what they have just done *************************************/
    if (reclassed)
    {
	fprintf (stdout,"\nNOTE:\n\n");
	fprintf (stdout,"Map [%s in %s] is a reclassification of [%s in %s]\n",
	    old_name, old_mapset, real_name, real_mapset) ;
	fprintf (stdout,"Therefore, the mask is actually based on the\n") ;
	fprintf (stdout,"original map [%s in %s]\n", real_name, real_mapset) ;
	fflush(stdout);
	hitreturn();
    }
    return 1;
}

int
hitreturn (void)
{
    char buf[128];
    fprintf (stdout,"\nhit RETURN to continue -->");
    fflush(stdout);
    G_gets(buf);

    return 0;
}
