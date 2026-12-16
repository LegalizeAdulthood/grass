#define MAIN
#include <stdio.h>
#include <stdlib.h>
#include <gis/gis_terminal.h>
#include <string.h>
#include "global.h"

int
main (int argc, char *argv[])
{
	struct GModule *module;
    struct Option *input, *basemap, *fprange, *range;
    struct Flag *trunc, *rnd;
    int truncate;
    int round;
    CELL new_min, new_max;
    DCELL new_dmin, new_dmax;
    char *basename, *basemapset;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"This routine produces the quantization file for a floating-point map.";

    basemap = G_define_option();
    basemap->key = "basemap";
    basemap->required = NO;
    basemap->type = TYPE_STRING;
    char no_basemap[] = "NONE";
    basemap->answer = no_basemap;
    basemap->gisprompt  = "old,cell,raster" ;
    basemap->description = "Base map to take quant rules from";

    input = G_define_option();
    input->key = "input";
    input->required = YES;
    input->multiple = YES ;
    input->type = TYPE_STRING;
    input->gisprompt  = "old,cell,raster" ;
    input->description =  "Raster map(s) to be quantized";

    fprange = G_define_option();
    fprange->key = "fprange";
    fprange->key_desc = "dmin,dmax";
    fprange->description = "Floating point range: dmin,dmax";
    fprange->type = TYPE_STRING;
    fprange->required = NO;

    range = G_define_option();
    range->key = "range";
    range->key_desc = "min,max";
    range->description = "Integer range: min,max";
    range->type = TYPE_STRING;
    char default_range[] = "1,255";
    range->answer = default_range;
    range->required = YES;

    trunc = G_define_flag();
    trunc->key = 't';
    trunc->description	= "truncate floating point data";

    rnd = G_define_flag();
    rnd->key = 'r';
    rnd->description	= "round floating point data";

    if (G_parser(argc, argv))
	exit(1);
    truncate = trunc->answer;
    round = rnd->answer;
    G_quant_init(&quant_struct);

    /* Read and check inputs. */
    char any_mapset[] = "";
    for (char **answer = input->answers; *answer; ++answer) {
        name.emplace_back(*answer);
        char *raster = name.back().data();
        char *owner = G_find_cell2(raster, any_mapset);
        if (!owner)
            G_fatal_error("Raster <%s> not found", raster);
        if (G_raster_map_type(raster, owner) == CELL_TYPE)
            G_fatal_error("<%s> is an integer map and cannot be quantized", raster);
        mapset.emplace_back(owner);
    }

    basename = basemap->answer;

    /* now figure out what new quant rules to write */
    if(truncate)
    {
	fprintf (stdout,"truncating...\n");
	G_quant_truncate (&quant_struct);
    }

    else if(round)
    {
	fprintf (stdout,"rounding...\n");
	G_quant_round (&quant_struct);
    }

    else if(strcmp(basename, no_basemap) != 0)
    /* set the quant to that of basemap */
    {
        basemapset = G_find_cell2(basename, any_mapset);
        if (!basemapset)
            G_fatal_error("Raster <%s> not found", basename);
        if (G_raster_map_type(basename, basemapset) == CELL_TYPE)
            G_fatal_error("<%s> is an integer map and cannot be used as a basemap", basename);
        if (G_read_quant(basename, basemapset, &quant_struct) <= 0)
            G_fatal_error("Cannot read quantization rules for <%s>", basename);
     }

     else if(fprange->answer && (sscanf(fprange->answer, "%lf,%lf", &new_dmin, &new_dmax)==2)
          && (sscanf(range->answer, "%d,%d", &new_min, &new_max)==2))
     {
       fprintf (stdout,"Setting quant rules for input map[s] to (%f %f) -> (%d,%d)\n",
	       new_dmin, new_dmax, new_min, new_max);
       G_quant_add_rule(&quant_struct, new_dmin,new_dmax, new_min,new_max);
     }

     else /* ask user for quant rules */
     {

        if (!read_rules())
        {
	    if (gis_isatty(0))
	        fprintf (stderr, "No rules specified. Quant table[s] not changed.\n");
	    else
	        G_fatal_error ("no rules specified");
	    exit(1);
        }

    } /* use rules */


    int status = 0;
    for (size_t i = 0; i < name.size(); ++i) {
        if (G_write_quant(name[i].data(), mapset[i].data(), &quant_struct) < 0) {
            fprintf(stdout, "Quant table not changed for %s\n", name[i].c_str());
            status = 1;
        }
        else
            fprintf(stdout, "New quant table created for %s\n", name[i].c_str());
    }
    G_quant_free(&quant_struct);
    return status;
}
