#define MAIN
#include <stdio.h>
#include <cstring>
#include <cstdlib>
#include "global.h"

int
main (int argc, char *argv[])
{
	struct GModule *module;
    struct
    {
	struct Option *input, *output, *title, *rules;
	struct Flag *a, *d;
    } parm;

    G_gisinit (argv[0]);

    module = G_define_module();
    module->description =
		"Recode raster maps.";

    parm.input = G_define_option();
    parm.input->key = "input";
    parm.input->required = YES;
    parm.input->type = TYPE_STRING;
	parm.input->gisprompt  = "old,cell,raster" ;
    parm.input->description =  "Raster map to be recoded";

    parm.output = G_define_option();
    parm.output->key = "output";
    parm.output->required = YES;
    parm.output->type = TYPE_STRING;
	parm.output->gisprompt  = "new,cell,raster" ;
    parm.output->description =  "Name for the resulting raster map";

    parm.title = G_define_option();
    parm.title->key = "title";
    parm.title->required = NO;
    parm.title->type = TYPE_STRING;
    parm.title->description =  "Title for the resulting raster map";

    parm.rules = G_define_option();
    parm.rules->key = "rules";
    parm.rules->type = TYPE_STRING;
    parm.rules->required = NO;
    parm.rules->answer = G_store("-");
    parm.rules->description = "File containing recoding rules (- for standard input)";

    parm.a = G_define_flag() ;
    parm.a->key         = 'a' ;
    parm.a->description = "Align the current region to the input map";

    parm.d = G_define_flag() ;
    parm.d->key         = 'd' ;
    parm.d->description = "Force output to double map type (DCELL)";

    if (G_parser(argc, argv))
	exit(1);
    name = parm.input->answer;
    result     = parm.output->answer;
    title      = parm.title->answer;
    align_wind = (parm.a->answer);
    make_dcell = (parm.d->answer);

    char any_mapset[] = "";
    mapset = G_find_cell2(name, any_mapset);
    if (!mapset)
        G_fatal_error("Raster <%s> not found", name);
    if (G_legal_filename(result) < 0)
        G_fatal_error("Illegal output map name <%s>", result);
    if (strcmp(name, result) == 0 && strcmp(mapset, G_mapset()) == 0)
        G_fatal_error("Input map cannot be the same as output map");

    FILE *source = stdin;
    if (strcmp(parm.rules->answer, "-") != 0) {
        source = fopen(parm.rules->answer, "r");
        if (!source)
            G_fatal_error("Unable to open rule file <%s>", parm.rules->answer);
    }
    const int count = read_rules(source);
    if (source != stdin)
        fclose(source);
    if (count == 0)
        G_fatal_error("No rules specified. <%s> was not created", result);

    const int status = do_recode();
    G_fpreclass_reset(&rcl_struct);
    for (int index = 0; index < nrules; ++index)
        G_free(rules[index]);
    G_free(rules);
    return status;
}
