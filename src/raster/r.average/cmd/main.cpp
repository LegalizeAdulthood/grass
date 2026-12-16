#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include "gis.h"
#include "run_command.h"

static void write_rule(FILE *rules, DCELL low, DCELL high,
                       double weighted_sum, double area);

int
main (int argc, char *argv[])
{
    struct GModule *module;
    struct Option *basemap, *covermap, *outputmap;
    struct Flag *flag_c;
    struct Categories cats;

    G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Finds the average of values in a cover map within "
		"areas assigned the same category value in a "
		"user-specified base map.";

    basemap = G_define_option();
    basemap->key        = "base";
    basemap->type       = TYPE_STRING ;
    basemap->required   = YES ;
    basemap->gisprompt  = "old,cell,raster" ;
    basemap->description = "base raster map";

    covermap = G_define_option();
    covermap->key       = "cover";
    covermap->type      = TYPE_STRING;
    covermap->required  = YES ;
    covermap->gisprompt  = "old,cell,raster" ;
    covermap->description = "cover raster map";

    outputmap = G_define_option();
    outputmap->key       = "output";
    outputmap->type      = TYPE_STRING;
    outputmap->required  = YES ;
    outputmap->gisprompt  = "new,cell,raster" ;
    outputmap->description = "resultant raster map";

    flag_c = G_define_flag();
    flag_c->key = 'c';
    flag_c->description = "cover values extracted from the category labels of the cover map";

    if (G_parser(argc,argv))
	exit(1);

    char any_mapset[] = "";
    if (!G_find_cell(basemap->answer, any_mapset))
        G_fatal_error("Base raster <%s> not found", basemap->answer);
    char *mapset = G_find_cell(covermap->answer, any_mapset);
    if (!mapset)
        G_fatal_error("Cover raster <%s> not found", covermap->answer);
    if (G_legal_filename(outputmap->answer) < 0)
        G_fatal_error("Illegal output name <%s>", outputmap->answer);

    const bool use_categories = flag_c->answer != 0;
    if (use_categories && G_read_cats(covermap->answer, mapset, &cats) < 0)
        G_fatal_error("Unable to read categories for <%s>", covermap->answer);

    char *statistics = G_tempfile();
    char *rules = G_tempfile();
    const std::filesystem::path directory = std::filesystem::path(argv[0]).parent_path();
    const std::string stats_program = (directory / ("r.stats" GRASS_EXECUTABLE_SUFFIX)).string();
    const std::string input = std::string("input=") + basemap->answer + ',' + covermap->answer;
    if (run_command(stats_program, {stats_program, "-anC", input, "fs=space",
                                   std::string("output=") + statistics}) != 0) {
        std::remove(statistics);
        G_fatal_error("Error running r.stats");
    }

    FILE *data = fopen(statistics, "r");
    FILE *recode_rules = fopen(rules, "w");
    if (!data || !recode_rules)
        G_fatal_error("Unable to open temporary statistics or rules file");

    char line[500];
    double base_low = 0, base_high = 0, cover_low, cover_high, area;
    double current_low = 0, current_high = 0, sum = 0, total_area = 0;
    bool have_zone = false;
    bool have_rule = false;
    while (G_getl(line, sizeof(line), data)) {
        double cover_value;
        if (sscanf(line, "%lf-%lf %lf-%lf %lf", &base_low, &base_high,
                   &cover_low, &cover_high, &area) == 5)
            cover_value = (cover_low + cover_high) / 2.0;
        else if (sscanf(line, "%lf %lf-%lf %lf", &base_low,
                        &cover_low, &cover_high, &area) == 4) {
            base_high = base_low;
            cover_value = (cover_low + cover_high) / 2.0;
        }
        else if (sscanf(line, "%lf-%lf %lf %lf", &base_low, &base_high,
                        &cover_value, &area) != 4) {
            if (sscanf(line, "%lf %lf %lf", &base_low, &cover_value, &area) != 3)
                G_fatal_error("Invalid r.stats output <%s>", line);
            base_high = base_low;
        }
        if (!have_zone || current_low != base_low || current_high != base_high) {
            if (have_zone && total_area > 0) {
                have_rule = true;
                write_rule(recode_rules, current_low, current_high, sum, total_area);
            }
            have_zone = true;
            current_low = base_low;
            current_high = base_high;
            sum = 0;
            total_area = 0;
        }
        double value = cover_value;
        if (use_categories &&
            sscanf(G_get_d_raster_cat(&cover_value, &cats), "%lf", &value) != 1)
            continue;
        sum += value * area;
        total_area += area;
    }
    if (have_zone && total_area > 0) {
        have_rule = true;
        write_rule(recode_rules, current_low, current_high, sum, total_area);
    }
    /* Force at least one reclass rule for a completely empty result. */
    if (!have_rule)
        fprintf(recode_rules, "0:0:0\n");
    const bool complete = !ferror(data);
    fclose(data);
    const int close_status = fclose(recode_rules);
    std::remove(statistics);
    G_free(statistics);
    if (use_categories)
        G_free_cats(&cats);
    if (!complete || close_status != 0) {
        std::remove(rules);
        G_fatal_error("Unable to complete zonal average rules");
    }

    /* Run the recoding command with the rules generated for the base map. */
    const std::string recoder = (directory / ("r.recode" GRASS_EXECUTABLE_SUFFIX)).string();
    const int status = run_command(recoder, {recoder,
        std::string("input=") + basemap->answer,
        std::string("output=") + outputmap->answer, std::string("rules=") + rules});
    std::remove(rules);
    G_free(rules);
    if (status != 0)
        G_fatal_error("Error running r.recode");
    return 0;
}

static void write_rule(FILE *rules, DCELL low, DCELL high,
                       double weighted_sum, double area)
{
    if (area == 0 || G_is_d_null_value(&low) || G_is_d_null_value(&high))
        return;
    char lower[80], upper[80];
    snprintf(lower, sizeof(lower), "%.10f", low);
    snprintf(upper, sizeof(upper), "%.10f", high);
    G_trim_decimal(lower);
    G_trim_decimal(upper);
    if (fprintf(rules, "%s:%s:%.10f\n", lower, upper, weighted_sum / area) < 0)
        G_fatal_error("Unable to write zonal average rule");
}
