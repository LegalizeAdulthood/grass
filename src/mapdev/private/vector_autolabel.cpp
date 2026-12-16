#include <charconv>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

#include "Vect.h"
#include "dig_atts.h"
#include "vector_autolabel.h"
#include "vector_interchange.h"

struct LabelPosition
{
    char kind;
    double x;
    double y;
};

static std::vector<LabelPosition> area_positions(Map_info &map)
{
    std::vector<LabelPosition> positions;
    for (int area = 1; area <= map.n_areas; ++area) {
        if (!map.Area[area].alive || map.Area[area].att)
            continue;

        LabelPosition position = {'A', 0, 0};
        if (Vect_get_point_in_area(&map, area, &position.x, &position.y) < 0)
            G_warning("Could not label area %d", area);
        else
            positions.push_back(position);
    }
    return positions;
}

static std::vector<LabelPosition> line_positions(Map_info &map, int types)
{
    Cell_head window = {};
    G_get_default_window(&window);
    window.north = map.head.N;
    window.south = map.head.S;
    window.east = map.head.E;
    window.west = map.head.W;

    std::vector<LabelPosition> positions;
    line_pnts *points = Vect_new_line_struct();
    for (int line = 1; line <= map.n_lines; ++line) {
        if (!(map.Line[line].type & types) || V2_line_att(&map, line))
            continue;

        const int type = V2_read_line(&map, points, line);
        if (type <= 0 || points->n_points < (type == DOT ? 1 : 2)) {
            G_warning("Could not label line %d", line);
            continue;
        }

        if (type == DOT)
            positions.push_back({'P', points->x[0], points->y[0]});
        else if (type == LINE || type == AREA) {
            const double x = points->x[1] + 0.5 * (points->x[0] - points->x[1]);
            const double y = points->y[1] + 0.5 * (points->y[0] - points->y[1]);
            /* Adjust the easting for maps that wrap in longitude. */
            positions.push_back({'L', G_adjust_easting(x, &window), y});
        }
    }
    Vect_destroy_line_struct(points);
    return positions;
}

static void append_labels(std::string &name, std::string &mapset,
                          const std::vector<LabelPosition> &positions, CELL initial,
                          bool increment, char *label)
{
    const long long last = static_cast<long long>(initial) +
                           (increment ? static_cast<long long>(positions.size() - 1) : 0);
    if (last > std::numeric_limits<CELL>::max() || (initial < 0 && last >= 0))
        G_fatal_error("Requested categories are outside the supported nonzero range");

    Categories categories = {};
    if (G_find_file2("dig_cats", name.data(), mapset.data())) {
        if (G_read_vector_cats(name.data(), mapset.data(), &categories) != 0)
            G_fatal_error("Unable to read categories for <%s>", name.c_str());
    }
    else
        G_init_cats(0, name.data(), &categories);

    FILE *attributes = G_fopen_append("dig_att", name.data());
    if (!attributes)
        G_fatal_error("Unable to open attributes for <%s>", name.c_str());

    /* Invalidate the old topology before appending category records. */
    if (G_remove("dig_plus", name.data()) < 0) {
        fclose(attributes);
        G_fatal_error("Unable to remove outdated topology for <%s>", name.c_str());
    }

    char empty[] = "";
    long long category = initial;
    for (const LabelPosition &position : positions) {
        const CELL value = static_cast<CELL>(category);
        if (write_att(attributes, position.kind, position.x, position.y, value) < 0) {
            fclose(attributes);
            G_fatal_error("Unable to write attributes for <%s>", name.c_str());
        }
        if (label || !*G_get_cat(value, &categories))
            G_set_cat(value, label ? label : empty, &categories);
        if (increment)
            ++category;
    }

    if (fclose(attributes) != 0)
        G_fatal_error("Unable to finish writing attributes for <%s>", name.c_str());
    if (G_write_vector_cats(name.data(), &categories) != 1)
        G_fatal_error("Unable to write categories for <%s>", name.c_str());
    G_free_cats(&categories);
}

int autolabel_vector(int argc, char **argv, bool areas)
{
    G_gisinit(argv[0]);
    G_define_module()->description = areas
        ? "Bulk-labels unlabeled area features in a binary GRASS vector file."
        : "Bulk-labels unlabeled lines in a binary GRASS vector file.";

    Option *input = G_define_option();
    input->key = "map";
    input->type = TYPE_STRING;
    input->required = YES;
    input->gisprompt = "old,dig,vector";
    input->description = "Vector file";

    Option *types = nullptr;
    if (!areas) {
        types = G_define_option();
        types->key = "type";
        types->type = TYPE_STRING;
        types->multiple = YES;
        types->answer = "point,line,edge";
        types->options = "point,line,edge";
        types->description = "Select type of arc to label";
    }

    Option *value = G_define_option();
    value->key = "value";
    value->type = TYPE_INTEGER;
    value->answer = "1";
    value->description = "Category number";

    Option *label = G_define_option();
    label->key = "label";
    label->type = TYPE_STRING;
    label->description = "Category label";

    Flag *increment = G_define_flag();
    increment->key = 'i';
    increment->description = "Label incrementally";

    Flag *skip_support = G_define_flag();
    skip_support->key = 'n';
    skip_support->description = "Skip rebuilding topology after labeling";

    if (G_parser(argc, argv))
        return 1;

    std::string name = input->answer;
    const char *found = G_find_vector2(name.data(), G_mapset());
    if (!found)
        G_fatal_error("Could not find vector <%s>", name.c_str());
    std::string mapset = found;
    if (mapset != G_mapset())
        G_fatal_error("Vector must be in the current mapset");
    const std::string::size_type qualifier = name.find('@');
    if (qualifier != std::string::npos)
        name.resize(qualifier);

    const char *begin = value->answer;
    const char *end = begin + std::strlen(begin);
    if (*begin == '+')
        ++begin;
    CELL first;
    const std::from_chars_result scanned = std::from_chars(begin, end, first);
    if (scanned.ec != std::errc() || scanned.ptr != end || !first)
        G_fatal_error("Invalid nonzero category <%s>", value->answer);

    Map_info map = {};
    const int level = Vect_open_old(&map, name.data(), mapset.data());
    if (level < 1)
        G_fatal_error("Unable to open vector <%s>", name.c_str());
    if (level < 2)
        G_fatal_error("You must run v.support on <%s>", name.c_str());

    int selected = 0;
    if (types)
        for (char **type = types->answers; *type; ++type)
            selected |= **type == 'p' ? DOT : **type == 'l' ? LINE : AREA;
    const std::vector<LabelPosition> positions =
        areas ? area_positions(map) : line_positions(map, selected);
    Vect_close(&map);

    if (positions.empty()) {
        fputs("File not changed. v.support does not need to be run.\n", stderr);
        return 1;
    }
    append_labels(name, mapset, positions, first, increment->answer != 0, label->answer);
    fprintf(stderr, "Labeled %zu new %s.\n\n", positions.size(), areas ? "areas" : "lines");

    if (skip_support->answer) {
        fputs("You must run v.support before using this file.\n", stderr);
        return 0;
    }

    fputs("Running support now...\n\n", stderr);
    return run_vector_interchange("v.support", {"map=" + name});
}
