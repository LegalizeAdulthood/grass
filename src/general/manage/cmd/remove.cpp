
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#define MAIN
#include "list.h"
#include "local_proto.h"

int
main (int argc, char *argv[])
{
    int i,n;
    struct GModule *module;
    struct Option **parm, *p;
    char *name, *mapset;
    char rname[256], rmapset[256];
    int nrmaps;
    char **rmaps;
    FILE *fp;

    init (argv[0]);

    module = G_define_module();
    module->description =
		"Removes data base element files from "
		"the user's current mapset.";

    parm = static_cast<struct Option **>(G_calloc(nlist, sizeof(struct Option *)));

    for (n = 0; n < nlist; n++)
    {
	p = parm[n] = G_define_option();
	p->key = list[n].alias;
	p->type = TYPE_STRING;
	p->required = NO;
	p->multiple = YES;
	const std::string description = std::string(list[n].alias) + " file(s) to be removed";
	p->description = G_store(description.c_str());
    }

    if (G_parser(argc, argv))
	exit(1);

    mapset = G_mapset();

    for (n = 0; n < nlist; n++)
    {
	if (parm[n]->answers)
	    for (i = 0; (name = parm[n]->answers[i]); i++)
	    {
		if(G_is_reclassed_to(name, mapset, &nrmaps, &rmaps) > 0)
		{
		    fprintf(stderr,
		       "[%s@%s] is a base map. Remove reclassed map%s first:\n",
					name, mapset, (nrmaps > 1 ? "s" : ""));

		    fprintf(stderr, " %s", *rmaps);
		    for(rmaps++; *rmaps; rmaps++)
		        fprintf(stderr, ",%s", *rmaps);
		    fprintf(stderr, "\n");
		    continue;
		}
		if(G_is_reclass(name, mapset, rname, rmapset) > 0 &&
		   G_is_reclassed_to(rname, rmapset, &nrmaps, &rmaps) > 0)
		{
		    char *p = strchr(rname, '@');
		    if (p)
			*p = '\0';
		    const std::string reference = std::string(G_internal_location_path()) +
		        "/" + rmapset + "/cell_misc/" + rname + "/reclassed_to";
		    const std::string qualified = std::string(name) + "@" + mapset;

		    if (nrmaps == 1 && qualified == rmaps[0]) {
		        if (remove(reference.c_str()) != 0)
		            G_fatal_error("Cannot remove raster reference <%s>", reference.c_str());
		    } else {
		        fp = fopen(reference.c_str(), "w");
		        if (fp == NULL)
		            G_fatal_error("Cannot update raster reference <%s>", reference.c_str());
		        for (int map = 0; rmaps[map]; map++)
		            if (qualified != rmaps[map])
		                fprintf(fp, "%s\n", rmaps[map]);
		        if (fclose(fp) != 0)
		            G_fatal_error("Cannot finish raster reference <%s>", reference.c_str());
		    }
		}
		do_remove (n, name);
	    }
    }
    exit(0);
}
