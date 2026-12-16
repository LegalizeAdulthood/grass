#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "gis.h"
#include "local_proto.h"
#include "../../private/rescale_rules.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

int main (int argc, char *argv[])
{
	struct GModule *module;
	struct
	    {
		struct Option *input, *from, *output, *to, *title;
	} parm;
	struct
	    {
		struct Flag *quiet;
	} flag;

	G_gisinit (argv[0]);

	module = G_define_module();
    module->description =
		"Rescales the range of category values "
		"in a raster map layer.";

	/* Define the different options */

	parm.input = G_define_option() ;
	parm.input->key        = "input";
	parm.input->type       = TYPE_STRING;
	parm.input->required   = YES;
	parm.input->gisprompt  = "old,cell,raster" ;
	parm.input->description= "The name of the raster map to be rescaled" ;

	parm.from = G_define_option() ;
	parm.from->key        = "from";
	parm.from->key_desc   = "min,max";
	parm.from->type       = TYPE_INTEGER;
	parm.from->required   = NO;
	parm.from->description= "The input data range to be rescaled (default: full range of input map)";

	parm.output = G_define_option() ;
	parm.output->key        = "output";
	parm.output->type       = TYPE_STRING;
	parm.output->required   = YES;
	parm.output->gisprompt  = "new,cell,raster" ;
	parm.output->description= "The resulting raster map name";

	parm.to = G_define_option() ;
	parm.to->key        = "to";
	parm.to->key_desc   = "min,max";
	parm.to->type       = TYPE_INTEGER;
	parm.to->required   = YES;
	parm.to->description= "The output data range";

	parm.title = G_define_option() ;
	parm.title->key        = "title";
	parm.title->key_desc   = "\"phrase\"";
	parm.title->type       = TYPE_STRING;
	parm.title->required   = NO;
	parm.title->description= "Title for new raster map" ;

	flag.quiet = G_define_flag();
	flag.quiet->key = 'q';
	flag.quiet->description = "Quietly";

	if (G_parser(argc, argv))
		exit(-1);

    char *old_name = parm.input->answer;
    char *new_name = parm.output->answer;
    char any_mapset[] = "";
    char *mapset = G_find_cell(old_name, any_mapset);
    if (!mapset)
        G_fatal_error("Raster <%s> not found", old_name);
    if (G_legal_filename(new_name) < 0)
        G_fatal_error("Illegal output name <%s>", new_name);

    long old_min, old_max;
    if (parm.from->answer) {
        old_min = rescale_category(parm.from->answers[0]);
        old_max = rescale_category(parm.from->answers[1]);
    }
    else
        get_range(old_name, mapset, &old_min, &old_max, flag.quiet->answer);
    if (old_min > old_max)
        std::swap(old_min, old_max);

    CELL new_min = rescale_category(parm.to->answers[0]);
    CELL new_max = rescale_category(parm.to->answers[1]);
    if (new_min > new_max)
        std::swap(new_min, new_max);
    if (!flag.quiet->answer)
        fprintf(stderr, "Rescale %s[%ld,%ld] to %s[%d,%d]\n",
                old_name, old_min, old_max, new_name, new_min, new_max);

    FILE *rules = tmpfile();
    if (!rules)
        G_fatal_error("Unable to create rescale rules file");
    const int64_t old_delta = static_cast<int64_t>(old_max) - old_min;
    const double scale = old_delta ? (static_cast<int64_t>(new_max) - new_min) /
                                     static_cast<double>(old_delta) : 0.0;
    const auto mapped = [scale, old_min, new_min](int64_t value) {
        return static_cast<CELL>(std::floor(scale * (value - old_min) + new_min + 0.5));
    };

    for (int64_t first = old_min; first <= old_max; ) {
        const CELL value = mapped(first);
        int64_t last = first, high = old_max;
        /* Find the longest consecutive category interval sharing this value. */
        while (last < high) {
            const int64_t middle = last + (high - last + 1) / 2;
            if (mapped(middle) == value)
                last = middle;
            else
                high = middle - 1;
        }
        write_rescale_rule(rules, static_cast<CELL>(first), static_cast<CELL>(last), value);
        first = last + 1;
    }
    std::string title = parm.title->answer ? parm.title->answer :
        std::string("rescale of ") + old_name;
    return apply_rescale_rules(rules, old_name, mapset, new_name, title.data());
}
