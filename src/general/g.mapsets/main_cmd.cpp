/*  g.mapsets   set current mapset path
 *
 */
#define MAIN
#include "gis.h"
#include "local_proto.h"
#include <stdlib.h>
#include "externs.h"

int
main (int argc, char *argv[])
{
    struct GModule *module;
    struct Option *opt1, *opt2;
    struct Flag *print;
    struct Flag *list;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Modifies the user's current mapset "
		"search path, affecting the user's access to data existing "
		"under the other GRASS mapsets in the current location.";

    opt1 = G_define_option() ;
    opt1->key        = "mapset" ;
    opt1->type       = TYPE_STRING ;
    opt1->required   = NO ;
    opt1->multiple   = YES ;
    opt1->description= "Name(s) of existing mapset(s)" ;

    opt2 = G_define_option() ;
    opt2->key        = "addmapset" ;
    opt2->type       = TYPE_STRING ;
    opt2->required   = NO ;
    opt2->multiple   = YES ;
    opt2->description= "Name(s) of existing mapset(s) to add to search list" ;

    list = G_define_flag();
    list->key = 'l';
    list->description = "list all available mapsets";

    print = G_define_flag();
    print->key = 'p';
    print->description = "print current mapset search path";

    if (G_parser(argc, argv))
        return 1;

    if (list->answer)
    {
        if (get_available_mapsets() != 0)
            return 1;
        display_available_mapsets(0);
    }

    /* Add to the existing search path when addmapset is supplied. */
    std::vector<std::string> names;
    if (opt2->answer)
        for (int n = 0; char *name = G_mapset_name(n); ++n)
            names.emplace_back(name);

    char **requested = opt2->answer ? opt2->answers : opt1->answers;
    if (requested)
    {
        for (char **name = requested; *name; ++name)
        {
            if (G_legal_filename(*name) < 0 || G_mapset_permissions(*name) < 0)
            {
                fprintf(stderr, "ERROR: [%s] - no such mapset\n\nAvailable mapsets:\n", *name);
                if (get_available_mapsets() == 0)
                    display_available_mapsets(0, stderr);
                return 1;
            }
            names.emplace_back(*name);
        }
        if (write_mapset_path(names) != 0)
            return 1;
    }

    if (print->answer)
        display_mapset_path(0);
    return 0;
}
