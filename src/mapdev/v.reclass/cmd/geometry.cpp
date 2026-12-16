static const char rcsid[] = "$Header$";

/* @(#)rclas_area.c 1.1.2.1 1/14/93 */
/*  @(#)select_area.c     1.0  9/29/89
 *  @(#)                  1.1  2/15/90
 *  @(#)                  1.2  3/15/90
 *  @(#)                  1.3  1/30/91  for 4.0
 *  From preliminary work (pull.vect) by Dave Gerdes - CERL
 *  created by:         R.L.Glenn, SCS
 *
 * Program will read vector area records, outputting area lines
 * for any areas which match the conversion list.
 * For lines whose adjoining areas have the same new category,
 * the -d flag optionally removes their common boundary.
 * The resulting map attribute is set to the appropriate category
 * of the conversion list.
 */

/* @(#)rclas_lines.c 1.1.2.1 1/14/93 */
/*  @(#)rclas_lines.c    1.0  9/29/89
 *  created by:         R.L.Glenn, SCS
 *
 * Program will read vector line records, outputting lines
 * whose attribute appears in the conversion file, with the
 * line attribute is re-set to the conversion category value.
 */

#include <numeric>

#include "Vect.h"
#include "dig_atts.h"
#include "geometry.h"

static int adjoining_area(const Map_info &map, int side)
{
    if (side < 0)
        side = side >= -map.n_isles ? map.Isle[-side].area : 0;
    return side >= 0 && side <= map.n_areas ? side : 0;
}

static int find_component(std::vector<int> &parents, int area)
{
    while (parents[area] != area) {
        parents[area] = parents[parents[area]];
        area = parents[area];
    }
    return area;
}

/* Read and write line geometry. */
static bool copy_feature(Map_info &source, Map_info &output, line_pnts *points,
                         const P_LINE &feature)
{
    return V1_read_line(&source, points, feature.offset) >= 0 &&
           Vect_write_line(&output, feature.type, points) >= 0;
}

/* Put out the attribute info for this feature. */
static bool write_category(FILE *attributes, const P_ATT &attribute, CELL category)
{
    return write_att(attributes, dig_new_to_old_type(attribute.type),
                     attribute.x, attribute.y, category) >= 0;
}

struct ReclassAreas
{
    std::vector<CELL> categories;
    std::vector<int> parents;
};

static ReclassAreas classify_areas(const Map_info &source,
                                   const std::function<CELL(CELL)> &lookup,
                                   const ReclassGeometryOptions &options)
{
    ReclassAreas areas;
    if (!(options.types & AREA))
        return areas;

    const std::size_t count = static_cast<std::size_t>(source.n_areas) + 1;
    areas.categories.resize(count);
    areas.parents.resize(count);
    std::iota(areas.parents.begin(), areas.parents.end(), 0);

    /* Compare the category of each labeled area to the conversion list. */
    for (int area = 1; area <= source.n_areas; ++area) {
        const P_AREA &polygon = source.Area[area];
        if (polygon.alive && polygon.att > 0)
            areas.categories[area] = lookup(source.Att[polygon.att].cat);
    }
    return areas;
}

static bool keep_boundary(const Map_info &source, const P_LINE &line,
                          ReclassAreas &areas, const ReclassGeometryOptions &options)
{
    /* Get the areas and mapped categories to the left and right. */
    const int left = adjoining_area(source, line.left);
    const int right = adjoining_area(source, line.right);
    const CELL left_category = areas.categories[left];
    const CELL right_category = areas.categories[right];

    if (!options.keep_unmapped_boundaries && !left_category && !right_category)
        return false;

    if (options.dissolve && left_category == right_category) {
        const int left_root = find_component(areas.parents, left);
        const int right_root = find_component(areas.parents, right);
        areas.parents[left_root] = right_root;
        return false;
    }
    return true;
}

static int write_features(Map_info &source, Map_info &output, FILE *attributes,
                          line_pnts *points, const std::function<CELL(CELL)> &lookup,
                          const ReclassGeometryOptions &options)
{
    ReclassAreas areas = classify_areas(source, lookup, options);
    int written = 0;

    /* --------------------- Lines Section ------------------------------- */
    /* Cycle through all lines, keeping the requested feature types. */
    for (int index = 1; index <= source.n_lines; ++index) {
        G_percent(index, source.n_lines, 10);
        const P_LINE &line = source.Line[index];
        if (!(line.type & options.types))
            continue;

        if (line.type == AREA) {
            if (!keep_boundary(source, line, areas, options))
                continue;

            /* Create this line. */
            if (!copy_feature(source, output, points, line))
                return -1;
            continue;
        }

        if (line.att <= 0)
            continue;

        /* Get the category and compare to the conversion list. */
        const P_ATT &attribute = source.Att[line.att];
        const CELL category = lookup(attribute.cat);
        if (!category)
            continue;
        if (!copy_feature(source, output, points, line) ||
            !write_category(attributes, attribute, category))
            return -1;
        ++written;
    }

    /* --------------------- Attributes Section -------------------------- */
    /* Cycle through all areas, keeping one label per dissolved region. */
    const int area_count = areas.categories.empty() ? 0 : source.n_areas;
    for (int area = 1; area <= area_count; ++area) {
        const CELL category = areas.categories[area];
        if (!category || find_component(areas.parents, area) != area)
            continue;
        if (!write_category(attributes, source.Att[source.Area[area].att], category))
            return -1;
        ++written;
    }
    return written;
}

int write_reclassified_geometry(char *input, char *mapset, char *output,
                                const std::function<CELL(CELL)> &lookup,
                                const ReclassGeometryOptions &options)
{
    Map_info source = {}, result = {};

    fprintf(stderr, "\nLoading vector information for <%s>.\n", input);

    /* Do initial read of input DIGIT file. */
    const int level = Vect_open_old(&source, input, mapset);
    if (level < 0)
        G_fatal_error("Unable to read input vector <%s>", input);
    if (level < 2)
        G_fatal_error("You must run v.support on <%s>", input);

    /* Open output "dig" and "dig_att" files, creating the directories if needed. */
    if (Vect_open_new(&result, output) < 0)
        G_fatal_error("Can't create output vector file <%s>", output);
    FILE *attributes = G_fopen_new("dig_att", output);
    if (!attributes)
        G_fatal_error("Can't create output attribute file <%s>", output);

    /* Initialize the point structure once. */
    line_pnts *points = Vect_new_line_struct();

    /* Read and write header info. */
    Vect_copy_head_data(&source.head, &result.head);
    char month[4];
    int day, year;
    if (sscanf(G_date(), "%*s%3s%d%*s%d", month, &day, &year) == 3)
        snprintf(result.head.date, sizeof(result.head.date), "%s %d %d", month, day, year % 100);
    G_strncpy(result.head.your_name, output, sizeof(result.head.your_name) - 1);
    G_strncpy(result.head.map_name, "Created by v.reclass", sizeof(result.head.map_name) - 1);

    fprintf(stderr, "\n\tProcessing ");
    const int written = write_features(source, result, attributes, points, lookup, options);

    Vect_destroy_line_struct(points);
    const bool attributes_closed = fclose(attributes) == 0;
    const bool geometry_closed = Vect_close(&result) == 0;
    Vect_close(&source);
    return attributes_closed && geometry_closed ? written : -1;
}

bool write_reclassified_vector(char *input, char *mapset, char *output,
                               const std::vector<ReclassRule> &rules,
                               bool area, bool dissolve)
{
    const ReclassGeometryOptions options = {area ? AREA : LINE | DOT, dissolve, true};
    const std::function<CELL(CELL)> lookup = [&rules](CELL category) {
        return reclass_category(rules, category);
    };
    return write_reclassified_geometry(input, mapset, output, lookup, options) >= 0;
}
