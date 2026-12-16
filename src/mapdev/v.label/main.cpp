/* ****************************************************************************
 *
 * MODULE:       v.label
 * AUTHOR(S):    Philip Verhagen (original s.label), Radim Blazek
 * PURPOSE:      Create paint labels
 * COPYRIGHT:    (C) 2000 by the GRASS Development Team
 *
 *               This program is free software under the GNU General Public
 *   	    	 License (>=v2). Read the file COPYING that comes with GRASS
 *   	    	 for details.
 *
 *****************************************************************************/
#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "gis.h"
#include "Vect.h"

struct LabelSegment
{
    double begin;
    double end;
    double x;
    double y;
    double dx;
    double dy;
    double angle;
};

struct LabelPosition
{
    double x;
    double y;
    double angle;
};

struct LabelStyle
{
    const char *xoffset;
    const char *yoffset;
    const char *reference;
    const char *font;
    const char *color;
    const char *size;
    const char *width;
    const char *highlight;
    const char *highlight_width;
    const char *background;
    const char *border;
    const char *opaque;
};

static std::vector<LabelSegment> measure_line(const line_pnts &points)
{
    const double degrees_per_radian = 180 / std::acos(-1.0);
    double length = 0;
    std::vector<LabelSegment> segments;
    for (int i = 1; i < points.n_points; ++i) {
        const double x = points.x[i - 1], y = points.y[i - 1];
        const double distance = G_distance(x, y, points.x[i], points.y[i]);
        if (distance <= 0 || !std::isfinite(distance))
            continue;
        const double dx = points.x[i] - x, dy = points.y[i] - y;
        /* Calculate the angle for the letter's segment. */
        segments.push_back({length, length + distance, x, y, dx, dy,
                            std::atan2(dy, dx) * degrees_per_radian});
        length += distance;
    }
    return segments;
}

static LabelPosition letter_position(const std::vector<LabelSegment> &segments, double offset)
{
    offset = std::clamp(offset, 0.0, segments.back().end);
    /* Find the segment containing the letter and use the remaining distance. */
    const std::vector<LabelSegment>::const_iterator segment =
        std::lower_bound(segments.begin(), segments.end(), offset,
            [](const LabelSegment &part, double distance) { return part.end < distance; });
    const double ratio = (offset - segment->begin) / (segment->end - segment->begin);
    return {segment->x + ratio * segment->dx, segment->y + ratio * segment->dy, segment->angle};
}

static void write_label(FILE *output, const LabelStyle &style, LabelPosition position,
                        char letter)
{
    fprintf(output,
            "east: %f\nnorth: %f\nxoffset: %s\nyoffset: %s\nref: %s\nfont: %s\n"
            "color: %s\nsize: %s\nwidth: %s\nhcolor: %s\nhwidth: %s\nbackground: %s\n"
            "border: %s\nopaque: %s\nrotate: %f\n\ntext: %c\n\n",
            position.x, position.y, style.xoffset, style.yoffset, style.reference, style.font,
            style.color, style.size, style.width, style.highlight, style.highlight_width,
            style.background, style.border, style.opaque, position.angle, letter);
}

static bool label_line(FILE *output, const LabelStyle &style, const line_pnts &points,
                       std::string_view text, double spacing)
{
    const std::vector<LabelSegment> segments = measure_line(points);
    if (segments.empty())
        return false;

    /* Find the orientation in which most of the letters will be upright. */
    const double start = (segments.back().end - text.size() * spacing) / 2;
    long long orientation = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        /* Distance of the letter from the beginning of the line. */
        const LabelPosition position = letter_position(segments, start + i * spacing);
        orientation += std::abs(position.angle) > 90 ? -1 : 1;
    }

    for (std::size_t i = 0; i < text.size(); ++i) {
        LabelPosition position = letter_position(segments, start + i * spacing);
        const std::size_t letter = orientation >= 0 ? i : text.size() - i - 1;
        if (orientation < 0)
            position.angle += 180;
        write_label(output, style, position, text[letter]);
    }
    return true;
}

static bool parse_text(std::string_view row, CELL &category, std::string_view &text)
{
    const std::string_view::size_type first = row.find_first_not_of(" \t");
    if (first == std::string_view::npos)
        return false;
    row.remove_prefix(first);
    if (row.front() == '+')
        row.remove_prefix(1);

    const std::from_chars_result value = std::from_chars(row.data(), row.data() + row.size(), category);
    if (value.ec != std::errc() || category < 1 || value.ptr == row.data() + row.size() ||
        (*value.ptr != ' ' && *value.ptr != '\t'))
        return false;

    const std::string_view::size_type content =
        row.find_first_not_of(" \t", static_cast<std::size_t>(value.ptr - row.data()));
    if (content == std::string_view::npos)
        return false;
    text = row.substr(content);
    return true;
}

int main(int argc, char **argv)
{
    Option *Vectfile, *Typopt, *Textfile, *Labelfile, *Xoffset, *Yoffset, *Reference;
    Option *Font, *Color, *Size, *Width, *Hcolor, *Hwidth, *Bcolor, *Border, *Opaque, *Space;

    G_gisinit(argv[0]);
    G_define_module()->description = "Create paint labels for binary GRASS vector file.";

    Vectfile = G_define_option();
    Vectfile->key       = "map";
    Vectfile->type      = TYPE_STRING;
    Vectfile->required      = YES;
    Vectfile->multiple      = NO;
    Vectfile->gisprompt     = "old,dig,Vector";
    Vectfile->description   = "vector file";

    Typopt = G_define_option();
    Typopt->key              = "type";
    Typopt->type             =  TYPE_STRING;
    Typopt->required         =  NO;
    Typopt->answer           =  "line";
    Typopt->options          =  "line";
    Typopt->description      =  "Select line features";

    Textfile = G_define_option();
    Textfile->key = "text";
    Textfile->description = "Full path to file containing label texts in format: category text";
    Textfile->type = TYPE_STRING;
    Textfile->required = YES;

    Labelfile = G_define_option();
    Labelfile->key = "label";
    Labelfile->description = "Name of a paint-label file";
    Labelfile->type = TYPE_STRING;
    Labelfile->required = YES;

    Xoffset = G_define_option();
    Xoffset->key = "xoffset";
    Xoffset->description = "Offset label in x-direction";
    Xoffset->type = TYPE_INTEGER;
    Xoffset->answer = "";

    Yoffset = G_define_option();
    Yoffset->key = "yoffset";
    Yoffset->description = "Offset label in y-direction";
    Yoffset->type = TYPE_INTEGER;
    Yoffset->answer = "";

    Reference = G_define_option();
    Reference->key = "reference";
    Reference->description = "Reference position";
    Reference->type = TYPE_STRING;
    Reference->answer = "center";
    Reference->options = "center,left,right,upper,lower";

    Font = G_define_option();
    Font->key = "font";
    Font->description = "Font";
    Font->type = TYPE_STRING;
    Font->answer = "standard";

    Size = G_define_option();
    Size->key = "size";
    Size->description = "Label size (in map-units)";
    Size->type = TYPE_INTEGER;
    Size->answer = "100";
    Size->options = "1-1000";

    Color = G_define_option();
    Color->key = "color";
    Color->description = "Text color";
    Color->type = TYPE_STRING;
    Color->answer = "black";
    Color->options = "aqua,black,blue,brown,cyan,gray,green,grey,indigo,magenta, orange,purple,red,violet,white,yellow";

    Width = G_define_option();
    Width->key = "width";
    Width->description = "Line width of text (only for p.map output)";
    Width->type = TYPE_INTEGER;
    Width->answer = "1";
    Width->options = "1-100";

    Hcolor = G_define_option();
    Hcolor->key = "hcolor";
    Hcolor->description = "Highlight color for text (only for p.map output)";
    Hcolor->type = TYPE_STRING;
    Hcolor->answer = "none";
    Hcolor->options = "none,aqua,black,blue,brown,cyan,gray,green,grey,indigo,magenta, orange,purple,red,violet,white,yellow";

    Hwidth = G_define_option();
    Hwidth->key = "hwidth";
    Hwidth->description = "Line width of highlight color (only for p.map output)";
    Hwidth->type = TYPE_INTEGER;
    Hwidth->answer = "0";
    Hwidth->options = "0-100";

    Bcolor = G_define_option();
    Bcolor->key = "background";
    Bcolor->description = "Background color";
    Bcolor->type = TYPE_STRING;
    Bcolor->answer = "none";
    Bcolor->options = "none,aqua,black,blue,brown,cyan,gray,green,grey,indigo,magenta, orange,purple,red,violet,white,yellow";

    Border = G_define_option();
    Border->key = "border";
    Border->description = "Border color";
    Border->type = TYPE_STRING;
    Border->answer = "none";
    Border->options = "none,aqua,black,blue,brown,cyan,gray,green,grey,indigo,magenta, orange,purple,red,violet,white,yellow";

    Opaque = G_define_option();
    Opaque->key = "opaque";
    Opaque->description = "Opaque to vector (only relevant if background color is selected)";
    Opaque->type = TYPE_STRING;
    Opaque->answer = "yes";
    Opaque->options = "yes,no";

    Space = G_define_option();
    Space->key = "space";
    Space->description = "Space between letters (in map-units)";
    Space->type = TYPE_DOUBLE;
    Space->answer = "100";
    Space->options = "1-100000";

    if (G_parser(argc, argv))
        return 1;


    /* Preserve fractional distances between letters. */
    const double spacing = std::strtod(Space->answer, nullptr);
    if (spacing <= 0 || !std::isfinite(spacing))
        G_fatal_error("Invalid spacing <%s>", Space->answer);

    /* Open the vector and prepare distance calculations for its projection. */
    char search_mapset[] = "";
    char *mapset = G_find_vector2(Vectfile->answer, search_mapset);
    if (!mapset)
        G_fatal_error("Could not find vector <%s>", Vectfile->answer);
    Map_info map = {};
    const int level = Vect_open_old(&map, Vectfile->answer, mapset);
    if (level < 1)
        G_fatal_error("Unable to open vector <%s>", Vectfile->answer);
    if (level < 2)
        G_fatal_error("You must run v.support on <%s>", Vectfile->answer);
    G_begin_distance_calculations();

    /* Open the input texts and the paint-label output. */
    std::ifstream texts(Textfile->answer);
    if (!texts)
        G_fatal_error("Unable to open text file <%s>", Textfile->answer);
    FILE *labels = G_fopen_new("paint/labels", Labelfile->answer);
    if (!labels)
        G_fatal_error("Unable to create paint label file <%s>", Labelfile->answer);
    const LabelStyle style = {Xoffset->answer ? Xoffset->answer : "", Yoffset->answer ? Yoffset->answer : "",
                              Reference->answer, Font->answer, Color->answer, Size->answer, Width->answer,
                              Hcolor->answer, Hwidth->answer, Bcolor->answer, Border->answer, Opaque->answer};

    /* Find the lines for each category before writing labels. */
    std::map<CELL, std::vector<int>> by_category;
    for (int line = 1; line <= V2_num_lines(&map); ++line) {
        if (map.Line[line].type != LINE)
            continue;
        const CELL category = V2_line_att(&map, line);
        if (category > 0)
            by_category[category].push_back(line);
    }

    /* Write the paint label records. */
    line_pnts *points = Vect_new_line_struct();
    std::string row;
    unsigned long number = 0;
    std::size_t written = 0;
    while (std::getline(texts, row)) {
        ++number;
        if (!row.empty() && row.back() == '\r')
            row.pop_back();
        CELL category;
        std::string_view text;
        if (!parse_text(row, category, text)) {
            G_warning("Row %lu has an invalid category or label: <%s>", number, row.c_str());
            continue;
        }

        const std::map<CELL, std::vector<int>>::const_iterator lines = by_category.find(category);
        if (lines == by_category.end())
            continue;
        for (int line : lines->second) {
            if (V2_read_line(&map, points, line) <= 0 || !label_line(labels, style, *points, text, spacing))
                G_warning("Could not label line %d", line);
            else
                ++written;
        }
    }

    Vect_destroy_line_struct(points);
    Vect_close(&map);
    if (fclose(labels) != 0)
        G_fatal_error("Unable to finish paint label file <%s>", Labelfile->answer);
    if (texts.bad())
        G_fatal_error("Unable to read text file <%s>", Textfile->answer);

    fprintf(stderr, "Labeled %zu lines.\n", written);
    return 0;
}
