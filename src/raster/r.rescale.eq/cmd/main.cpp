#include <string.h>
#include "gis.h"
#include "local_proto.h"
#include "../../private/rescale_rules.h"
#include <algorithm>
#include <string>

static FILE *fd;
static void capture_rule(CELL first, CELL last, CELL category);

int main (int argc, char *argv[])
{
    CELL old_min, old_max;
    CELL new_min, new_max;
    struct Cell_stats statf;
    char *old_name;
    char *new_name;
    char *mapset;
    struct
        {
        struct Option *input, *from, *output, *to, *title;
    } parm;
    struct
        {
        struct Flag *quiet;
    } flag;
    struct GModule *module;

    G_gisinit (argv[0]);

    /* Set description */
    module              = G_define_module();
    module->description = ""\
    "Rescales histogram equalized the range of category"
    "values in a raster map layer.";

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

    G_disable_interactive();
    if (G_parser(argc, argv))
        exit(-1);

    old_name = parm.input->answer;
    new_name = parm.output->answer;

    char any_mapset[] = "";
    mapset = G_find_cell(old_name, any_mapset);
    if (!mapset)
        G_fatal_error("Raster <%s> not found", old_name);
    if (G_legal_filename(new_name) < 0)
        G_fatal_error("Illegal output name <%s>", new_name);

    get_stats(old_name, mapset, &statf, flag.quiet->answer);
    if (parm.from->answer) {
        old_min = rescale_category(parm.from->answers[0]);
        old_max = rescale_category(parm.from->answers[1]);
    }
    else if (!get_range(&statf, &old_min, &old_max, 0))
        G_fatal_error("No categories to equalize");
    if (old_min > old_max)
        std::swap(old_min, old_max);
    new_min = rescale_category(parm.to->answers[0]);
    new_max = rescale_category(parm.to->answers[1]);
    if (new_min > new_max)
        std::swap(new_min, new_max);
    if (!flag.quiet->answer)
        fprintf(stderr, "Rescale %s[%d,%d] to %s[%d,%d]\n",
                old_name, old_min, old_max, new_name, new_min, new_max);

    fd = tmpfile();
    if (!fd)
        G_fatal_error("Unable to create rescale rules file");
    G_cell_stats_histo_eq(&statf, old_min, old_max, new_min, new_max, 0, capture_rule);
    G_free_cell_stats(&statf);
    std::string title = parm.title->answer ? parm.title->answer :
        std::string("rescale of ") + old_name;
    return apply_rescale_rules(fd, old_name, mapset, new_name, title.data());
}

static void capture_rule(CELL first, CELL last, CELL category)
{
    write_rescale_rule(fd, first, last, category);
}
