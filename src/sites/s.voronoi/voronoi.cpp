/*
* $Id$
*
****************************************************************************
*
* MODULE:       s.voronoi
* AUTHOR(S):    James Darrell McCauley (mccauley@ecn.purdue.edu)
*               USDA Fellow
*               Department of Agricultural Engineering
*               Purdue University
*               West Lafayette, Indiana 47907-1146 USA
*
*               Aime Andrea
*               Italy - aaime@libero.it
* PURPOSE:      To generate a voronoi diagram starting from a site file
* HISTORY:      09 Apr 92 - James Darrell McCauley <mccauley@ecn.purdue.edu> pieced
*               this together from stuff he found on netlib (see the manpage)
*               22 Apr 01 - Aime Andrea <aaime@libero.it> module rewrite to get good
*               memory management, support GRASS 5 site API, handle some degenerate
*               case (such as horizontal and vertical lines in voronoi diagram) and
*               get a file ready for v.support to build (without the intervention of
*               v.spag). Also removed some silly output that was needed only for
*               debug purposes.
* COPYRIGHT:    (C) 2001 by the GRASS Development Team
*
*               This program is free software under the GNU General Public
*               License (>=v2). Read the file COPYING that comes with GRASS
*               for details.
*
*****************************************************************************/

#include "voronoi_geometry.h"

#include <charconv>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

#include "site.h"
#include "dig_atts.h"
#include "vector_coordinate_output.h"

namespace
{
enum class LabelKind { none, category, text, decimal };

struct LabelField
{
    LabelKind kind;
    int index;
};

LabelField label_field(std::string_view value)
{
    if (value == "no")
        return {LabelKind::none, 0};
    if (value == "cat")
        return {LabelKind::category, 0};
    const std::string_view kind = value.substr(0, 4);
    if (kind != "str," && kind != "dec,")
        throw std::runtime_error("Invalid labels selection");
    value.remove_prefix(4);

    int field = 0;
    const std::from_chars_result parsed =
        std::from_chars(value.data(), value.data() + value.size(), field);
    if (parsed.ec != std::errc{} || parsed.ptr != value.data() + value.size() || field < 1)
        throw std::runtime_error("Labels field index must be a positive integer");
    return {kind == "str," ? LabelKind::text : LabelKind::decimal, field - 1};
}

std::string label_text(const Site &site, LabelField field, int strings, int decimals)
{
    switch (field.kind)
    {
    case LabelKind::category:
        switch (site.cattype)
        {
        case CELL_TYPE: return std::to_string(site.ccat);
        case FCELL_TYPE: return std::to_string(site.fcat);
        case DCELL_TYPE: return std::to_string(site.dcat);
        default: return {};
        }
    case LabelKind::text:
        return field.index < strings ? site.str_att[field.index] : "";
    case LabelKind::decimal:
        return field.index < decimals ? std::to_string(site.dbl_att[field.index]) : "";
    case LabelKind::none:
        return {};
    }
    return {};
}

/* Write a label point for each site in the region. Keep integer site
 * categories or generate serial category numbers as requested. */
void write_labels(std::string name, std::string title, FILE *input,
                  Cell_head &window, bool generate, LabelField field)
{
    int dims = 0, category_type = 0, strings = 0, decimals = 0;
    if (G_site_describe(input, &dims, &category_type, &strings, &decimals) != 0)
        throw std::runtime_error("Cannot determine the format of the sites list");
    if (!generate && category_type != CELL_TYPE)
        throw std::runtime_error("Site categories must be integers when catnum=keep");

    std::unique_ptr<FILE, decltype(&fclose)> attributes(G_fopen_new("dig_att", name.data()), fclose);
    const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(category_type, dims, strings, decimals), G_site_free_struct);
    if (!attributes || !site)
        throw std::runtime_error("Cannot allocate Voronoi labels");

    Categories labels{};
    G_init_cats(0, title.data(), &labels);
    const std::unique_ptr<Categories, decltype(&G_free_cats)> categories(&labels, G_free_cats);
    std::set<std::pair<double, double>> labeled;
    int category = 0, status = 0;
    while ((status = G_site_get(input, site.get())) == 0)
    {
        if (!G_site_in_region(site.get(), &window) ||
            !labeled.emplace(site->east, site->north).second)
            continue;
        if (generate && category == std::numeric_limits<int>::max())
            throw std::runtime_error("Too many Voronoi categories");
        category = generate ? category + 1 : site->ccat;
        std::string label = label_text(*site, field, strings, decimals);
        attribute record{'A', site->east, site->north, category, 0};
        if (write_att_struct(attributes.get(), &record) < 0 ||
            G_set_cat(category, label.data(), &labels) < 0)
            throw std::runtime_error("Cannot write Voronoi attributes");
    }
    if (status != EOF || ferror(input) || G_write_vector_cats(name.data(), &labels) < 0 ||
        fclose(attributes.release()) != 0)
        throw std::runtime_error("Cannot finish Voronoi attributes");
}

void output_diagram(std::string name, const Cell_head &window,
                    const std::vector<VoronoiSegment> &segments)
{
    Map_info map{};
    if (Vect_open_new(&map, name.data()) < 1)
        throw std::runtime_error("Cannot create Voronoi geometry");
    std::unique_ptr<Map_info, decltype(&Vect_close)> geometry(&map, Vect_close);
    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> feature(
        Vect_new_line_struct(), Vect_destroy_line_struct);
    if (!feature)
        throw std::runtime_error("Cannot allocate Voronoi boundary");

    initialize_sweep_header(map.head, window);
    for (const VoronoiSegment &segment : segments)
    {
        double east[] = {segment[0].east, segment[1].east};
        double north[] = {segment[0].north, segment[1].north};
        if (Vect_copy_xy_to_pnts(feature.get(), east, north, 2) < 0 ||
            Vect_write_line(&map, AREA, feature.get()) < 0)
            throw std::runtime_error("Cannot write Voronoi boundary");
    }
    if (Vect_close(geometry.release()) != 0)
        throw std::runtime_error("Cannot finish Voronoi geometry");
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Create Voronoi polygons from a sites list.";

    Option *input = G_define_option();
    input->key = "sites";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Input sites list";
    input->gisprompt = "old,site_lists,sites,input";

    Option *output = G_define_option();
    output->key = "vect";
    output->type = TYPE_STRING;
    output->required = YES;
    output->description = "Output vector map";
    output->gisprompt = "new,dig,binary file,output";

    Option *catnum = G_define_option();
    catnum->key = "catnum";
    catnum->type = TYPE_STRING;
    catnum->options = "no,keep,gen";
    catnum->answer = "keep";
    catnum->description = "Keep, generate or omit area category numbers";

    Option *labels = G_define_option();
    labels->key = "labels";
    labels->type = TYPE_STRING;
    labels->answer = "no";
    labels->description = "Label field (no, cat, str,# or dec,#)";

    Flag *all = G_define_flag();
    all->key = 'a';
    all->description = "Include all sites in the calculation";
    Flag *quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "Quiet";
    if (G_parser(argc, argv))
        return EXIT_FAILURE;

    try
    {
        const LabelField field = label_field(labels->answer);
        const std::string_view category(catnum->answer);
        char *mapset = G_find_file("site_lists", input->answer, "");
        std::unique_ptr<FILE, decltype(&fclose)> sites(
            mapset ? G_sites_open_old(input->answer, mapset) : nullptr, fclose);
        if (!sites)
            throw std::runtime_error("Cannot open input sites list");

        std::string name(output->answer);
        if (G_legal_filename(name.data()) != 1)
            throw std::runtime_error("Invalid output vector name");
        Cell_head window{};
        if (all->answer)
            G_get_default_window(&window);
        else
            G_get_window(&window);
        const std::vector<SweepPoint> points = sweep_points(sites.get(), window, all->answer);
        if (points.empty())
            throw std::runtime_error("No sites for the Voronoi diagram");
        if (!quiet->answer)
            fprintf(stderr, "Calculating Voronoi diagram\n");
        const SweepResult result(points, "-d");
        std::ifstream records(result.path());
        if (!records)
            throw std::runtime_error("Cannot open sweep output");
        const std::vector<VoronoiSegment> segments = voronoi_segments(records, window);
        VectorCoordinateOutput staged(name);
        output_diagram(staged.staged_name(), window, segments);
        if (category != "no")
        {
            if (!quiet->answer)
                fprintf(stderr, "Generating Voronoi labels\n");
            write_labels(staged.staged_name(), name, sites.get(), window, category == "gen", field);
        }
        staged.publish();
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
