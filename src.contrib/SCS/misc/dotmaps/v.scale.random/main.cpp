/* main.c */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <vector>
#include "gis_terminal.h"
#include "run_command.h"
#include <cmath>
#include  "gis.h"
#define MAIN
#define UNIT_FILE "PROJ_UNITS"
#define CONVCM  100.0
#define DEFSIZE 0.2
#define COVER 0.75

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Creates a site list of scaled dots within GRASS vector areas.";
    struct Option *siteopt, *mapopt, *dotopt, *scaleopt;
    struct Option *odotopt, *sizeopt, *covopt;
    struct Flag *n_flag;

	 /* set up the options and flags for the command line parser */

    mapopt = G_define_option();
    mapopt->key             = "map";
    mapopt->type            =  TYPE_STRING;
    mapopt->required        =  YES;
    mapopt->description     = "input vector file name";

    siteopt = G_define_option();
    siteopt->key             = "site";
    siteopt->type            =  TYPE_STRING;
    siteopt->required        =  YES;
    siteopt->description     = "output site_list file name";

    dotopt = G_define_option();
    dotopt->key             = "dot";
    dotopt->type            =  TYPE_STRING;
    dotopt->required        =  YES;
    dotopt->description     = "name of file containing labels and counts";

    odotopt = G_define_option();
    odotopt->key             = "outdot";
    odotopt->type            =  TYPE_STRING;
    odotopt->required        =  NO;
    odotopt->description     = "name of new file to contain scaled counts";

    scaleopt = G_define_option();
    scaleopt->key             = "scale";
    scaleopt->type            =  TYPE_DOUBLE;
    scaleopt->required        =  YES;
	scaleopt->options		  = "1-999999999999";
    scaleopt->description     = "The denominator of the map scale";

    covopt = G_define_option();
    covopt->key             = "cover";
    covopt->type            =  TYPE_DOUBLE;
    covopt->required        =  NO;
	covopt->options		  = "0-1";
    covopt->description     = "The fraction of the most dense area to cover with dots";

    sizeopt = G_define_option();
    sizeopt->key             = "size";
    sizeopt->type            =  TYPE_DOUBLE;
    sizeopt->required        =  NO;
	sizeopt->options		  = "0-100";
    sizeopt->description     = "The size of each dot in cm";

    n_flag = G_define_flag();
    n_flag->key              = 'n';
    n_flag->description      = "Use category numbers NOT names ";



    if (G_parser (argc, argv))
	    exit (-1);

    /* Check the input vector, count file, and output sites name. */
    if (!G_find_vector(mapopt->answer, ""))
        G_fatal_error("Vector file <%s> not found", mapopt->answer);
    std::ifstream counts(dotopt->answer);
    if (!counts)
        G_fatal_error("Cannot read dot file <%s>", dotopt->answer);
    if (G_legal_filename(siteopt->answer) < 0)
        return EXIT_FAILURE;
    if (G_find_file2("site_lists", siteopt->answer, G_mapset()))
        G_fatal_error("Site file <%s> already exists", siteopt->answer);

    /* Get projected map units and calculate the target coverage. */
    const double factor = G_database_units_to_meters_factor() * CONVCM;
    const double scale = std::atof(scaleopt->answer);
    const double target_size = sizeopt->answer ? std::atof(sizeopt->answer) : DEFSIZE;
    const double coverage = covopt->answer ? std::atof(covopt->answer) : COVER;
    if (!(factor > 0 && scale > 0 && target_size > 0 && coverage > 0))
        G_fatal_error("Map units, scale, dot size, and coverage must be positive");

    /* Do the initial run of the SCS sampler to find the limiting area. */
    const std::string program = (std::filesystem::path(G_gisbase()) /
        GRASS_DOT_COMMAND_DIRECTORY / ("v.random.scs" GRASS_EXECUTABLE_SUFFIX)).string();
    const std::string map_option = std::string("map=") + mapopt->answer;
    std::vector<std::string> arguments{program, "-s", map_option,
        std::string("dot=") + dotopt->answer};
    if (n_flag->answer)
        arguments.emplace_back("-n");
    FILE *sample = tmpfile();
    if (!sample)
        G_fatal_error("Cannot open temporary dot statistics file");
    const int statistics_status = run_command(program, arguments, sample);
    rewind(sample);
    double area_per_dot = 0;
    const int scanned = fscanf(sample, "%lf", &area_per_dot);
    fclose(sample);
    if (statistics_status != 0 || scanned != 1 || !(area_per_dot > 0))
        G_fatal_error("Cannot compute dot density for <%s>", mapopt->answer);

    /* Calculate the display size and how many units a dot represents. */
    double size = std::sqrt(area_per_dot) * factor / scale;
    double units_per_dot = (target_size / coverage) / size;
    if (units_per_dot < 1) {
        size /= units_per_dot;
        units_per_dot = 1;
    }
    else {
        units_per_dot = std::floor(units_per_dot + 0.5);
        size = target_size;
    }

    fprintf(stderr, "\nOne dot representing %.0f unit(s) allows a %.2f cm dot\n"
                    "covering %.2f of the most dense area.\n",
            units_per_dot, size, coverage);
    double selected_units = units_per_dot;
    if (units_per_dot > 1) {
        fprintf(stderr, "How many units should one dot represent [%.0f]? ", units_per_dot);
        char value[128];
        double parsed;
        if (fgets(value, sizeof(value), stdin) && sscanf(value, "%lf", &parsed) == 1)
            selected_units = parsed;
        if (!std::isfinite(selected_units) || selected_units <= 0)
            G_fatal_error("Units per dot must be positive");
    }

    size *= selected_units / units_per_dot;
    fprintf(stderr, "\nOne dot represents %.0f unit(s)\n", selected_units);
    if (gis_isatty(1))
        fprintf(stdout, "Your dot size is %.2f cm\n", size);
    else
        fprintf(stdout, "%.2f", size);

    /* Process the dot file and write scaled counts. */
    const std::string scaled = odotopt->answer ? odotopt->answer : G_tempfile();
    std::ofstream output(scaled);
    if (!output)
        G_fatal_error("Cannot create dot file <%s>", scaled.c_str());
    std::string line;
    while (std::getline(counts, line)) {
        const std::string::size_type colon = line.find(':');
        if (colon == std::string::npos)
            continue;
        char *end;
        const char *number = line.c_str() + colon + 1;
        const double count = strtod(number, &end);
        if (end == number || !std::isfinite(count))
            continue;
        const double dots = std::floor(count / selected_units + 0.5);
        if (dots > std::numeric_limits<int>::max())
            G_fatal_error("Scaled dot count is too large");
        if (dots > 0)
            output << line.substr(0, colon) << ':' << static_cast<int>(dots) << '\n';
    }
    output.close();
    if (!counts.eof() || !output)
        G_fatal_error("Cannot finish the scaled dot file <%s>", scaled.c_str());

    arguments = {program, "-v", map_option, "dot=" + scaled,
                 std::string("site=") + siteopt->answer};
    if (n_flag->answer)
        arguments.emplace_back("-n");
    const int status = run_command(program, arguments);
    if (!odotopt->answer)
        remove(scaled.c_str());
    return status < 0 ? EXIT_FAILURE : status;
}
