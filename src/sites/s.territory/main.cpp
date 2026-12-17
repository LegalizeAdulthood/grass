/* Written by Bill Brown, UIUC GIS Laboratory
 *
 * Calculates territory consumption for animal based on distributed positions
 */

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "gis.h"
#include "site.h"
#include "local_proto.h"
#include "site_file.h"

namespace
{
std::size_t checked_cell_count(const Cell_head &window)
{
    const std::size_t count = static_cast<std::size_t>(window.rows) * window.cols;
    if (window.rows < 1 || window.cols < 1 ||
        count > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::runtime_error("Region is too large for territory growth");
    return count;
}

void read_incidence(char *name, Cell_head &window, std::vector<FCELL> &incidence)
{
    char *mapset = G_find_cell2(name, "");
    if (!mapset)
        throw std::runtime_error("Territory incidence raster not found");
    const int raster = G_open_cell_old(name, mapset);
    if (raster < 0)
        throw std::runtime_error("Cannot open territory incidence raster");
    G_get_set_window(&window);
    try
    {
        incidence.resize(checked_cell_count(window));
        for (int row = 0; row < window.rows; ++row)
        {
            FCELL *values = incidence.data() + static_cast<std::size_t>(row) * window.cols;
            if (G_get_f_raster_row(raster, values, row) < 0)
                throw std::runtime_error("Cannot read territory incidence row");
            for (int column = 0; column < window.cols; ++column)
                if (G_is_f_null_value(values + column))
                    values[column] = 0.0;
        }
    }
    catch (...)
    {
        G_close_cell(raster);
        throw;
    }
    G_close_cell(raster);
}

class CachedCenters
{
public:
    CachedCenters(FILE *input, Cell_head &window)
    {
        sites = gu_load_cached_sites(input, 0, 1, 1, &window, &count);
        if (!sites || count == 0)
            throw std::runtime_error("No territory sites in the current region");
    }

    ~CachedCenters() { gu_free_cached_sites(sites, count); }
    CachedCenters(const CachedCenters &) = delete;
    CachedCenters &operator=(const CachedCenters &) = delete;

    int count = 0;
    Site **sites = nullptr;
};

void write_claims(FILE *source, int threshold, int increment, char *name,
                  std::vector<FCELL> &incidence, std::vector<FCELL> &claims,
                  Cell_head &window)
{
    CachedCenters centers(source, window);
    for (int index = 0; index < centers.count; ++index)
    {
        Site &site = *centers.sites[index];
        if (site.cattype != CELL_TYPE)
            site.ccat = index + 1;
    }

    calc_simultaneous_territory(centers.sites, centers.count, threshold, increment,
                               incidence.data(), claims.data(), &window, 1);
    const int raster = G_open_raster_new(name, CELL_TYPE);
    if (raster < 0)
        throw std::runtime_error("Cannot open territory claims output");
    if (write_imap_fromf(raster, claims.data(), &window) < 0)
    {
        G_unopen_cell(raster);
        throw std::runtime_error("Cannot write territory claims raster");
    }
    if (G_close_cell(raster) < 0)
        throw std::runtime_error("Cannot close territory claims output");
}

void write_radii(FILE *source, int dimensions, RASTER_MAP_TYPE category, int strings,
                 int numbers, int threshold, int increment, const char *output_name,
                 std::vector<FCELL> &incidence, std::vector<FCELL> &distances, Cell_head &window)
{
    const std::unique_ptr<Site, decltype(&G_site_free_struct)> input(
        G_site_new_struct(category, dimensions, strings, numbers), G_site_free_struct);
    const std::unique_ptr<Site, decltype(&G_site_free_struct)> output(
        G_site_new_struct(category, dimensions, strings, numbers + 1), G_site_free_struct);
    if (!input || !output)
        throw std::runtime_error("Cannot allocate territory sites record");

    std::unique_ptr<SiteFile> list;
    FILE *destination = stdout;
    if (output_name)
    {
        list = std::make_unique<SiteFile>(output_name);
        destination = list->stream();
    }

    int status = 0;
    while ((status = G_site_get(source, input.get())) == 0)
    {
        double radius = 0.0;
        if (G_site_in_region(input.get(), &window))
        {
            const double east = G_adjust_easting(input->east, &window);
            const double step = increment == 0 ? 0.0 : input->dbl_att[increment - 1];
            radius = calc_min_territory(east, input->north, input->dbl_att[threshold - 1],
                                       step, incidence.data(), distances.data(), &window, 1);
        }
        if (list)
        {
            copy_sitedata(output.get(), input.get());
            output->dbl_att[numbers] = radius;
            G_site_put(destination, output.get());
        }
        else
            fprintf(destination, "%f\n", radius);
        if (ferror(destination))
            throw std::runtime_error("Cannot write territory radius");
    }

    if (status != EOF || ferror(source))
        throw std::runtime_error("Cannot read territory sites record");
    if (list)
        list->publish();
    else if (fflush(stdout) == EOF)
        throw std::runtime_error("Cannot flush territory radii");
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Estimate territory consumption from a density raster and sites.";

    Option *raster = G_define_option();
    raster->key = "rast";
    raster->type = TYPE_STRING;
    raster->required = YES;
    raster->description = "Incidence or density raster";
    raster->gisprompt = "old,cell,raster";

    Option *input = G_define_option();
    input->key = "sites";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Input sites with territory thresholds";
    input->gisprompt = "old,site_lists,sites";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->description = "Output sites list containing radii";
    output->gisprompt = "new,site_lists,sites";

    Option *claim = G_define_option();
    claim->key = "claim";
    claim->type = TYPE_STRING;
    claim->description = "Territory claim raster, used when there is no sites output";
    claim->gisprompt = "new,cell,raster";

    Option *threshold = G_define_option();
    threshold->key = "thresh";
    threshold->type = TYPE_INTEGER;
    threshold->description = "Decimal site field containing the resource threshold";
    threshold->answer = "1";

    Option *increment = G_define_option();
    increment->key = "incr";
    increment->type = TYPE_INTEGER;
    increment->description = "Decimal site field containing the radius increment (0 for a cell width)";
    increment->answer = "2";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        char *mapset = G_find_file2("site_lists", input->answer, "");
        if (!mapset)
            throw std::runtime_error("Input territory sites list not found");
        const std::unique_ptr<FILE, decltype(&fclose)> source(
            G_fopen_sites_old(input->answer, mapset), fclose);
        if (!source)
            throw std::runtime_error("Cannot open input territory sites list");

        int dimensions = 0, strings = 0, numbers = 0;
        RASTER_MAP_TYPE category = -1;
        if (G_site_describe(source.get(), &dimensions, &category, &strings, &numbers) != 0)
            throw std::runtime_error("Cannot determine the input sites format");
        const int threshold_field = std::atoi(threshold->answer);
        const int increment_field = std::atoi(increment->answer);
        if (threshold_field < 1 || threshold_field > numbers ||
            increment_field < 0 || increment_field > numbers)
            throw std::runtime_error("Selected territory decimal field is missing");

        Cell_head window{};
        std::vector<FCELL> incidence;
        read_incidence(raster->answer, window, incidence);
        // This buffer contains floating-point distances or cell claims.
        std::vector<FCELL> work(incidence.size());
        if (claim->answer && !output->answer)
            write_claims(source.get(), threshold_field, increment_field, claim->answer,
                         incidence, work, window);
        else
            write_radii(source.get(), dimensions, category, strings, numbers,
                        threshold_field, increment_field, output->answer,
                        incidence, work, window);
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}

int copy_sitedata (Site *to, Site *from)
{
int i;

   to->east = from->east;
   to->north = from->north;

   for (i=0; i<to->dim_alloc && i<from->dim_alloc; i++){
       to->dim[i] = from->dim[i];
   }
   for (i=0; i<to->str_alloc && i<from->str_alloc; i++){
       strcpy(to->str_att[i], from->str_att[i]);
   }
   for (i=0; i<to->dbl_alloc && i<from->dbl_alloc; i++){
       to->dbl_att[i] = from->dbl_att[i];
   }

   if (from->cattype == CELL_TYPE)
       to->ccat = from->ccat;
   else if (from->cattype == FCELL_TYPE)
       to->fcat = from->fcat;
   else if (from->cattype == DCELL_TYPE)
       to->dcat = from->dcat;

   return 0;
}
