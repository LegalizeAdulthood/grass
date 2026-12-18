#include <stdlib.h>
#include "config.h"
#if defined(HAVE_UNISTD_H)
#include <unistd.h>
#elif defined(HAVE_IO_H)
#include <io.h>
#endif
#include <string.h>
#include "rule.h"

bool reclass_stdin_is_terminal(void)
{
#if defined(HAVE_UNISTD_H)
    return isatty(fileno(stdin)) != 0;
#elif defined(HAVE_IO_H)
    return _isatty(_fileno(stdin)) != 0;
#else
    return false;
#endif
}

int main (int argc, char *argv[])
{
    struct Categories cats;
    struct FPRange range;
    DCELL min, max;
    int fp;
    char *title;
    char buf[1024];
    RULE *rules, *tail;
    int any;
    char *old_name, *old_mapset;
    char *new_name;
	struct GModule *module;
    struct
    {
	struct Option *input, *output, *title, *rules;
    } parm;

    G_gisinit (argv[0]);

	module = G_define_module();
    static char module_description[] = "Creates a new map layer whose category values "
		"are based upon the user's reclassification of categories in an "
		"existing raster map layer.";
    module->description = module_description;

    parm.input = G_define_option();
    static char input_key[] = "input";
    parm.input->key = input_key;
    parm.input->required = YES;
    parm.input->type = TYPE_STRING;
	static char input_gisprompt[] = "old,cell,raster";
	parm.input->gisprompt = input_gisprompt;
    static char input_description[] = "Raster map to be reclassified";
    parm.input->description = input_description;

    parm.output = G_define_option();
    static char output_key[] = "output";
    parm.output->key = output_key;
    parm.output->required = YES;
    parm.output->type = TYPE_STRING;
	static char output_gisprompt[] = "new,cell,raster";
	parm.output->gisprompt = output_gisprompt;
    static char output_description[] = "Name for the resulting raster map";
    parm.output->description = output_description;

    parm.title = G_define_option();
    static char title_key[] = "title";
    parm.title->key = title_key;
    parm.title->required = NO;
    parm.title->type = TYPE_STRING;
    static char title_description[] = "Title for the resulting raster map";
    parm.title->description = title_description;

    parm.rules = G_define_option();
    static char rules_key[] = "rules";
    static char rules_description[] = "Read reclassification rules from this file";
    parm.rules->key = rules_key;
    parm.rules->required = NO;
    parm.rules->type = TYPE_STRING;
    parm.rules->description = rules_description;

    if (G_parser(argc, argv))
	exit(1);
    if (parm.rules->answer && !freopen(parm.rules->answer, "r", stdin))
        G_fatal_error("Cannot read reclassification rules from [%s]", parm.rules->answer);
    old_name = parm.input->answer;
    new_name = parm.output->answer;
    title    = parm.title->answer;

    char any_mapset[] = "";
    old_mapset = G_find_cell2(old_name, any_mapset);
    if (old_mapset == NULL)
    {
	sprintf (buf, "%s - not found", old_name);
	G_fatal_error("%s", buf);
	exit(1);
    }
    if (G_legal_filename(new_name) < 0)
    {
	sprintf (buf, "%s - illegal name", new_name);
	G_fatal_error("%s", buf);
	exit(1);
    }
    if (strcmp(old_name,new_name)==0 && strcmp(old_mapset,G_mapset())== 0)
    {
	G_fatal_error ("input map can NOT be the same as output map");
	exit(1);
    }

    char empty_title[] = "";
    G_init_cats(0, empty_title, &cats);
    fp = G_raster_map_is_fp(old_name, old_mapset);
    G_read_fp_range (old_name, old_mapset, &range);
    G_get_fp_range_min_max (&range, &min, &max);
    rules = tail = NULL;
    any = 0;

    if(reclass_stdin_is_terminal())
	{ 
	  fprintf (stdout, "Enter rule(s), \"end\" when done, \"help\" if you need it\n");
	  if (fp)
	    fprintf (stdout, "fp: Data range is %.25f to %.25f\n", (double)min, (double)max);
	  else
	    fprintf (stdout, "Data range is %ld to %ld\n", (long)min, (long)max);
	}

    while (input(buf))
    {
	switch (parse (buf, &rules, &tail, &cats))
	{
	case -1:
	    if (reclass_stdin_is_terminal())
	    {
		fprintf (stderr, "illegal reclass rule.");
		fprintf (stderr, " ignored\n");
	    }
	    else
	    {
		G_fatal_error("%s - invalid reclass rule", buf);
		exit(1);
	    }
	    break;

	case 0: break;

	default: any = 1; break;
	}
    }

    if (!any)
    {
	if (reclass_stdin_is_terminal())
	    fprintf (stderr, "no rules specified. %s not created\n", new_name);
	else
	    G_fatal_error ("no rules specified");
	exit(1);
    }

    reclass (old_name, old_mapset, new_name, rules, &cats, title);

    exit(0);
}
