#include <algorithm>
#include <string.h>
#include "externs.h"
#include "gis.h"
#include "local_proto.h"

int display_mapset_path(int verbose)
{
    int n;
    std::size_t map = 0;	/* pointer into list of available mapsets */
    int offset = 6;	/* accounts for " <x>, " */
    char *name;
    int len;
    int nleft;

    if (verbose)
    {
    	/* account for largest mapset number in offset value */
        for (std::size_t count = mapset_name.size(); count /= 10; ++offset)
            ;

	fprintf (stdout,"Your mapset search list:\n");
	curr_mapset.clear();
    }

    nleft = 78;
    for (n = 0; (name = G_mapset_name(n)); ++n)
    {
        /* match each mapset to its numeric equivalent */
        if (verbose) 
	{
	    const std::vector<std::string>::const_iterator found =
	        std::find(mapset_name.cbegin(), mapset_name.cend(), name);
	    if (found == mapset_name.cend())
	        G_fatal_error("%s not found in mapset list", name);
	    map = static_cast<std::size_t>(found - mapset_name.cbegin());
	}

        len = static_cast<int>(strlen(name));
        if (len > nleft)
        {
            fprintf (stdout,"\n");
            nleft = 78;
        }

	if (verbose)
	{
	    if (n)
		fprintf (stdout,", ");
            fprintf(stdout, "%s <%zu>", name, map + 1);
            nleft -= (len + offset);
	    curr_mapset.push_back(map);
	}
	else
	{
            fprintf (stdout,"%s ", name);
            nleft -= (len + 1);
	}
    }
    fprintf (stdout,"\n");
    if (verbose)
	fprintf (stdout,"\n");

    return 0;
}
