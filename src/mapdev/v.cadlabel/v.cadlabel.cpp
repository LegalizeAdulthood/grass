/*
**  Written by Dave Gerdes  6/89
**  US Army Construction Engineering Research Lab
*/
#include <string>
#include <vector>

#include "dig_atts.h"
#include "local_proto.h"
#include "vector_interchange.h"

struct ContourLabel
{
    int category;
    double x;
    double y;
};

/* C is the contour map. T is the text outline map. */
static std::vector<ContourLabel> attach_labels(Map_info &contours, Map_info &texts)
{
    line_pnts *points = Vect_new_line_struct();
    std::vector<int> categories(static_cast<std::size_t>(contours.n_lines) + 1);
    for (int index = 1; index <= contours.n_lines; ++index)
        categories[index] = V2_line_att(&contours, index);

    for (int index = 1; index <= texts.n_lines; ++index) {
        const P_LINE &outline = texts.Line[index];
        const int category = V2_line_att(&texts, index);
        if (!category) {
            G_warning("Textfile line %d has no label", index);
            continue;
        }

        /* Read the label outline. */
        if (V1_read_line(&texts, points, outline.offset) < 0)
            G_fatal_error("Unable to read label outline %d", index);
        if (points->n_points < 5) {
            G_warning("Textfile line %d is too short for a DXF label outline", index);
            continue;
        }

        const LabelEndpoints endpoints = contour_endpoints(contours, outline, *points,
                                                            categories, category);
        if (!endpoints.first || !endpoints.second) {
            G_warning("Unable to find two contour endpoints for label %d", index);
            continue;
        }

        /* Both endpoints have lines belonging to this label. */
        label_lines(contours, contours.Node[endpoints.first].lines[0], category, categories);
        label_lines(contours, contours.Node[endpoints.second].lines[0], category, categories);
    }

    std::vector<ContourLabel> labels;
    for (int index = 1; index <= contours.n_lines; ++index) {
        if (!categories[index] || contours.Line[index].att)
            continue;
        ContourLabel label = {categories[index], 0, 0};
        if (V2_read_line(&contours, points, index) <= 0 ||
            get_line_center(&label.x, &label.y, points) != 0)
            G_fatal_error("Unable to locate a label on contour line %d", index);
        labels.push_back(label);
    }
    Vect_destroy_line_struct(points);
    return labels;
}

static int write_labels(std::string &name, const std::vector<ContourLabel> &labels)
{
    if (labels.empty())
        return 0;

    /* Open the attribute file to append the new labels. */
    FILE *attributes = G_fopen_append("dig_att", name.data());
    if (!attributes)
        G_fatal_error("Unable to open contour attributes for <%s>", name.c_str());
    if (G_remove("dig_plus", name.data()) < 0) {
        fclose(attributes);
        G_fatal_error("Unable to remove outdated topology for <%s>", name.c_str());
    }

    /* Area edges and line segments both receive line attributes. */
    for (const ContourLabel &label : labels) {
        if (write_att(attributes, 'L', label.x, label.y, label.category) < 0) {
            fclose(attributes);
            G_fatal_error("Unable to write contour attributes for <%s>", name.c_str());
        }
    }
    if (fclose(attributes) != 0)
        G_fatal_error("Unable to finish contour attributes for <%s>", name.c_str());

    return run_vector_interchange("v.support", {"map=" + name});
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Attaches labels to (binary) vector contour lines "
        "that have been imported to GRASS from DXF format.";

    Option *lines = G_define_option();
    lines->key = "lines";
    lines->type = TYPE_STRING;
    lines->required = YES;
    lines->gisprompt = "old,dig,vector";
    lines->description = "Name of file containing index contour lines";

    Option *texts = G_define_option();
    texts->key = "labels";
    texts->type = TYPE_STRING;
    texts->required = YES;
    texts->gisprompt = "old,dig,vector";
    texts->description = "Name of file containing index contour line labels";

    if (G_parser(argc, argv))
        return 1;

    /* Show the contour operation heading. */
    puts("\n\n   Contours:\n");
    const char *found = G_find_vector2(lines->answer, G_mapset());
    if (!found)
        G_fatal_error("Could not find contour vector <%s>", lines->answer);
    std::string local_mapset = found;
    if (local_mapset != G_mapset())
        G_fatal_error("The contour vector must be in the current mapset");

    char search_mapset[] = "";
    char *label_mapset = G_find_vector2(texts->answer, search_mapset);
    if (!label_mapset)
        G_fatal_error("Could not find label vector <%s>", texts->answer);

    std::string contour_name = lines->answer;
    const std::string::size_type qualifier = contour_name.find('@');
    if (qualifier != std::string::npos)
        contour_name.resize(qualifier);

    Map_info contours = {}, outlines = {};
    if (Vect_open_old(&outlines, texts->answer, label_mapset) < 2)
        G_fatal_error("You must first run v.support on <%s>", texts->answer);
    if (Vect_open_old(&contours, contour_name.data(), local_mapset.data()) < 2)
        G_fatal_error("You must first run v.support on <%s>", lines->answer);

    /* The unsupported contour interval fill is separate from explicit labels. */
    puts("Attaching Labels to contour map:");
    const std::vector<ContourLabel> labels = attach_labels(contours, outlines);
    Vect_close(&outlines);
    Vect_close(&contours);

    return write_labels(contour_name, labels);
}
