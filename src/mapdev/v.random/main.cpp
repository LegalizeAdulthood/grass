/* %W% %G% */
/* main.vect    1.0   4/01/91
* created from fortran program RLG,
* to direct DOT MAP processes
*
*  ------Rev 3.+ arguements --------------------------------------
*    Input arguements:
*             Vdot         in=      input vector file to read
*                          out=     output site_list file to create
*                          dot=     label to dot count file
*
*
*  ------Rev 4.+ arguements --------------------------------------
*    Input arguements:
*             v.random map=  vector file to read
*                      site= output site_list file
*                      dot=  label to dot count file
*
*    flags:
*         -n      : use category numbers, NOT names
*         -s      : determine optimum dot size, no dot processing
*         -v      : verbose mode
*
*/

#include <charconv>
#include <cmath>
#include <fstream>
#include <limits>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "gis.h"
#include "dots.h"

struct DotRule
{
    std::string label;
    CELL category;
    int count;
};

struct DotSize
{
    double ratio = std::numeric_limits<double>::infinity();
    double area = 0.0;
    int count = 0;
};

static std::string_view trim(std::string_view text)
{
    const std::string_view::size_type first = text.find_first_not_of(" \t\r");
    if (first == std::string_view::npos)
        return {};
    return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
}

static bool read_number(std::string_view text, int &value)
{
    if (text.empty())
        return false;
    const std::from_chars_result parsed = std::from_chars(text.data(), text.data() + text.size(), value);
    return parsed.ec == std::errc() && parsed.ptr == text.data() + text.size() && value >= 0;
}

static std::vector<DotRule> read_dot_rules(const char *filename, bool use_names)
{
    std::ifstream file(filename);
    if (!file)
        G_fatal_error("Unable to open dot file <%s>", filename);

    std::vector<DotRule> rules;
    std::string line;
    unsigned long number = 0;
    while (std::getline(file, line)) {
        ++number;
        const std::string_view entry = trim(line);
        if (entry.empty() || entry.front() == '#')
            continue;

        /* Separate the polygon name or number from its dot count. */
        const std::string_view::size_type separator = entry.find(':');
        if (separator == std::string_view::npos)
            G_fatal_error("Dot file line %lu must contain a category and dot count", number);
        const std::string_view label = trim(entry.substr(0, separator));
        DotRule rule = {std::string(label), 0, 0};
        if (label.empty() || (!use_names && !read_number(label, rule.category)))
            G_fatal_error("Dot file line %lu has an invalid category", number);
        if (!read_number(trim(entry.substr(separator + 1)), rule.count))
            G_fatal_error("Dot file line %lu has an invalid dot count", number);
        rules.push_back(rule);
    }

    if (file.bad())
        G_fatal_error("Unable to read dot file <%s>", filename);
    return rules;
}

static int dot_count(const std::vector<DotRule> &rules, CELL category,
                     Categories &categories, bool use_names)
{
    std::string_view name;
    if (use_names) {
        /* Separate the name from optional colon-delimited SCS fields. */
        name = G_get_cat(category, &categories);
        name = trim(name.substr(0, name.find(':')));
    }
    for (const DotRule &rule : rules) {
        if (use_names ? name.substr(0, rule.label.size()) == rule.label : rule.category == category)
            return rule.count;
    }
    return 0;
}

static DotSize process_areas(Map_info &map, Categories &categories, const std::vector<DotRule> &rules,
                             bool use_names, bool verbose, FILE *points)
{
    G_begin_polygon_area_calculations();
    DotSize smallest;
    for (int area = 1; area <= map.n_areas; ++area) {
        if (verbose)
            G_percent(area, map.n_areas, 5);

        /* Get the area's category before looking up its requested dot count. */
        if (!map.Area[area].alive || map.Area[area].att <= 0)
            continue;
        const CELL category = V2_area_att(&map, area);
        const int requested = dot_count(rules, category, categories, use_names);
        if (!requested)
            continue;

        const DotAreaResult result = plot_area_dots(map, area, requested, points);
        const double ratio = result.square_meters / requested;
        if (ratio > 0 && ratio < smallest.ratio)
            smallest = {ratio, result.square_meters, requested};
        if (points && verbose && result.points_written < requested)
            fprintf(stderr, "\nArea %d, category %d, needs %d additional dots\n",
                    area, category, requested - result.points_written);
    }
    return smallest;
}

static void write_sites(char *name, FILE *points, const DotSize &smallest)
{
    if (fflush(points) != 0 || fseek(points, 0, SEEK_SET) != 0)
        G_fatal_error("Unable to read staged dot positions");

    FILE *sites = G_fopen_sites_new(name);
    if (!sites)
        G_fatal_error("Unable to create sites file <%s>", name);

    fprintf(sites, "#smallest area %.2f with dot count of %d\n", smallest.area, smallest.count);
    char buffer[4096];
    while (const std::size_t length = fread(buffer, 1, sizeof(buffer), points)) {
        if (fwrite(buffer, 1, length, sites) != length) {
            fclose(sites);
            G_fatal_error("Unable to write sites file <%s>", name);
        }
    }
    const bool wrote = !ferror(sites);
    const int closed = fclose(sites);
    if (ferror(points) || !wrote || closed != 0)
        G_fatal_error("Unable to finish sites file <%s>", name);
}

static void report_size(const DotSize &smallest, bool verbose)
{
    if (!std::isfinite(smallest.ratio)) {
        if (verbose)
            fputs("Nothing processed. Check the dot file.\n", stderr);
        return;
    }

    if (verbose)
        fprintf(stderr, "\nSmallest area %.2f with dot count of %d\n",
                smallest.area, smallest.count);
    printf("\t%f\n", smallest.ratio);
    if (verbose)
        fprintf(stderr, "%f square meters per dot\n%f acres per dot\n%f hectares per dot\n",
                smallest.ratio, smallest.ratio / 4046.8564224, smallest.ratio / 10000.0);
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Creates a GRASS site list of dots placed within vector areas.";

    /* Define the command-line options and flags. */
    Option *input = G_define_option();
    input->key = "map";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Input vector file name";

    Option *site = G_define_option();
    site->key = "site";
    site->type = TYPE_STRING;
    site->description = "Output site list name";

    Option *dot = G_define_option();
    dot->key = "dot";
    dot->type = TYPE_STRING;
    dot->required = YES;
    dot->description = "File containing labels and dot counts";

    Flag *numeric = G_define_flag();
    numeric->key = 'n';
    numeric->description = "Use category numbers instead of names";

    Flag *size = G_define_flag();
    size->key = 's';
    size->description = "Determine optimum dot size";

    Flag *verbose = G_define_flag();
    verbose->key = 'v';
    verbose->description = "Verbose mode";

    if (G_parser(argc, argv))
        return 1;
    if (!size->answer && (!site->answer || G_legal_filename(site->answer) != 1))
        G_fatal_error("Specify a valid output site list name");

    /* Validate the inputs before opening an output site list. */
    const bool use_names = !numeric->answer;
    const std::vector<DotRule> rules = read_dot_rules(dot->answer, use_names);

    char search_mapset[] = "";
    const char *found = G_find_vector2(input->answer, search_mapset);
    if (!found)
        G_fatal_error("Unable to find vector <%s>", input->answer);
    std::string mapset = found;
    std::string name = input->answer;
    const std::string::size_type qualifier = name.find('@');
    if (qualifier != std::string::npos)
        name.resize(qualifier);

    if (verbose->answer)
        fputs("\nLoading vector information.\n", stderr);
    Map_info map = {};
    if (Vect_open_old(&map, name.data(), mapset.data()) < 2)
        G_fatal_error("You must run v.support on <%s>", name.c_str());

    Categories categories = {};
    if (use_names && G_read_vector_cats(name.data(), mapset.data(), &categories) != 0)
        G_fatal_error("Unable to read vector category names for <%s>", name.c_str());

    /* Stage site positions until the smallest-area header is known. */
    const std::unique_ptr<FILE, decltype(&fclose)> points(size->answer ? nullptr : tmpfile(), fclose);
    if (!size->answer && !points)
        G_fatal_error("Unable to stage dot positions");
    const DotSize result = process_areas(map, categories, rules, use_names,
                                         verbose->answer != 0, points.get());
    if (use_names)
        G_free_cats(&categories);
    Vect_close(&map);

    if (size->answer)
        report_size(result, verbose->answer != 0);
    else
        write_sites(site->answer, points.get(), result);
    return 0;
}
