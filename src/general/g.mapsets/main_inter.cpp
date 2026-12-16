/*  g.mapsets	Allow user to select new mapset path */

#define MAIN
#include "externs.h"
#include "local_proto.h"
#include "gis.h"
int
main (int argc, char **argv)
{
    G_gisinit (argv[0]);
    G_clear_screen () ;
    fprintf (stdout,"MAPSET SEARCH LIST UTILITY");
    fprintf (stdout,"     LOCATION: %s    MAPSET: %s\n\n", G_location(), G_mapset());

    if (get_available_mapsets() != 0)
        return 1;

    std::vector<std::size_t> choices;
    int action;

    do
    {
        display_mapset_path(1);
        display_available_mapsets(1);
    }
    while ((action = get_mapset_path(choices)) < 0);

    return action == 0 || set_mapset_path(choices) == 0 ? 0 : 1;
}
