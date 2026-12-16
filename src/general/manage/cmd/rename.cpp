#define MAIN
#include <stdlib.h>
#include <string.h>
#include <string>
#include "list.h"
#include "local_proto.h"

int
main (int argc, char *argv[])
{
    int i,n;
    struct GModule *module;
    struct Option **parm, *p;
    struct Flag *overwr;
    char *old, *replacement;
    int result = 0;
    char *mapset;

    init (argv[0]);

	module = G_define_module();
	module->description =
		"To rename data base element files in "
		"the user's current mapset.";

    parm = static_cast<struct Option **>(G_calloc(nlist, sizeof(struct Option *)));

    for (n = 0; n < nlist; n++)
    {
	p = parm[n] = G_define_option();
	p->key = list[n].alias;
	p->key_desc="old,new";
	p->type = TYPE_STRING;
	p->required = NO;
	p->multiple = NO;
	const std::string description = std::string(list[n].alias) + " file(s) to be renamed";
	p->description = G_store(description.c_str());
    }

    overwr		= G_define_flag();
    overwr->key		= 'o';
    overwr->description	= "Overwrite <new> file(s)";

    if (G_parser(argc, argv))
	exit(1);

/* check for even number of names for each element */
    for (n = 0; n < nlist; n++)
    {
	i = 0;
	if (parm[n]->answers)
	    while (parm[n]->answers[i])
		i++;
	if (i%2) /* must be even number of names */
	{
	    G_usage();
	    G_fatal_error("must be even number of names");
	}
    }

    mapset = G_mapset();

    for (n = 0; n < nlist; n++)
    {
	if (parm[n]->answers == NULL)
	    continue;
	i = 0;
	while (parm[n]->answers[i])
	{
	    old = parm[n]->answers[i++];
	    replacement = parm[n]->answers[i++];
	    const char *owner = find(n, old, mapset);
	    if (!owner || strcmp(owner, mapset) != 0)
	    {
		fprintf (stderr, "<%s> not found\n", old);
		continue;
	    }
	    if (!overwr->answer && G_find_file2(list[n].element[0], replacement, nullptr))
	    {
		fprintf (stderr, "<%s> already exists in the mapset search path\n", replacement);
		continue;
	    }
	    if (G_legal_filename (replacement) < 0)
	    {
		fprintf (stderr, "<%s> illegal name\n", replacement);
		continue;
	    }
	    if (strcmp (old, replacement) == 0)
	    {
		fprintf (stderr, "%s=%s,%s: files are the same, no rename required\n",
		    parm[n]->key,old,replacement);
		continue;
	    }

	    if (do_rename(n, old, replacement) != 0)
		result = 1;
	}
    }
    return result;
}
