#include <chrono>
#include <thread>
#include <stdlib.h>
#include <cstdint>
#include <limits>
#include <vector>
#include "gis.h"
#include "edit.h"
#include "r.reclass.h"



int main( int argc, char *argv[] )
{
    int i ;
    int ncats;
    char old_name[256], *old_mapset ;
    char new_name[256], *new_mapset ;
    char real_name[256], real_mapset[256];
    int reclassed;

    struct Categories cats;
    struct Categories new_cats;
    struct Range range;
    CELL min, max, max_cat;

/* Initialize GIS routines ****************************************************/
    G_gisinit(argv[0]) ;

/* Dump the advertising *******************************************************/
    G_clear_screen() ;
    fprintf(stderr,"\n\nRECLASS:  Program for reassigning category codes") ;

/* Get names for old and new files ********************************************/
    char input_prompt[] = "Enter name of data layer to be reclassified";
    old_mapset = G_ask_cell_old(input_prompt, old_name);
    if (old_mapset == NULL)
	exit(0);
    reclassed = G_is_reclass (old_name, old_mapset, real_name, real_mapset);
    if (reclassed < 0)
	exit(1);

    char output_prompt[] = "Enter name of NEW RECLASSIFIED map";
    new_mapset = G_ask_cell_new(output_prompt, new_name);
    if (new_mapset == NULL)
	exit(0);

/* Establish conversion table *************************************************/
    if(G_read_cats(old_name, old_mapset, &cats) < 0)
	exit(1);
    if(G_read_range(old_name, old_mapset, &range) < 0)
	exit(1);
    G_get_range_min_max(&range, &min, &max);

/* allocate the reclass table */
/* make sure that an int can hold the number of cats.
 * if cats.num is a long with a very large number
 * we won't be able to malloc a table big enough since
 * malloc only can handle ints
 */
    if (G_is_c_null_value(&min) || G_is_c_null_value(&max))
        G_fatal_error("The source raster has no categories");
    const std::int64_t count = static_cast<std::int64_t>(max) - min + 1;
    if (count >= std::numeric_limits<int>::max() || max == std::numeric_limits<CELL>::max())
	G_fatal_error ("Too many categories");
    std::vector<CELL> table(static_cast<size_t>(count));

/* let the user build reclass table */
    if (maketable(&cats, table.data(), min, max, 0))
        return 0;
    ncats = 0;
    i = min;

    while (!ncats && i <= max) {
	if (table[i-min] != i)
	    ncats = 1;
	i++;
	}

    if (!ncats)
    {
	fprintf (stdout,"No new categories specified. [%s] not created\n", new_name);
	std::this_thread::sleep_for(std::chrono::seconds(3));
	exit(1);
    }

/* prepare the new category labels */
    char title[] = "";
    G_init_cats(0, title, &new_cats);
    max_cat = set_new_cats(&cats, &new_cats, table.data(), min, max);
    if(!G_is_c_null_value(&max_cat))
        E_edit_cats (new_name, &new_cats, -1);

/* run reclass now */
    const int status = do_reclass(old_name, old_mapset, new_name, &new_cats, table.data(), min, max);
    G_free_cats(&cats);
    if (status)
        return status;

/* Tell the user what they have just done *************************************/
    fprintf (stdout,"\n\nYou have just reclassified map [%s in %s]\n", old_name, old_mapset) ;
    fprintf (stdout,"into new map [%s in %s]\n", new_name, new_mapset) ;
    if (reclassed)
    {
	fprintf (stdout,"\nNOTE:\n\n");
	fprintf (stdout,"Map [%s in %s] is itself a reclassification of [%s in %s]\n",
	    old_name, old_mapset, real_name, real_mapset) ;
	fprintf (stdout,"Therefore, the new map [%s] is actually a reclassification of\n", new_name) ;
	fprintf (stdout,"the original map [%s in %s]\n", real_name, real_mapset) ;
    }
    fprintf (stdout,"\n");
    exit(0);
}
