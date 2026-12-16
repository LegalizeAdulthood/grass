
#include <stdio.h>
#include <stdlib.h>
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
    int status = 0;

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

    for (n = 0; n < nlist; ++n)
        if (parm[n]->answers)
            for (i = 0; parm[n]->answers[i]; ++i)
                if (do_remove(n, parm[n]->answers[i]) != 0)
                    status = 1;

    return status;
}
