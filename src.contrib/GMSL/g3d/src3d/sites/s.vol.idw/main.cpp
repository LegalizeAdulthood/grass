/************************************************************************/
/*If necessary, please contact the author at hofierka@geomodel.sk.

 (c) Copyright Jaroslav Hofierka, GeoModel, s.r.o. Bratislava 1999, 2000

 This program is based on s.surf.idw grass command.
 --------------------------------------------------------------------------

 s.vol.idw - inverse distance - weighted interpolation program
 for generation of 3d raster (voxel) from GRASS site file
 in x,y,z,w format. Output is in G3D data format.

 v. 2.0.0 - 3/2000 -
			input: x|y|z|%w
			output: G3D file

 - change site format due to datetime.lib specs
 - added field selection, add file exist test MN 1/2001
*************************************************************************/

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include "gis.h"
#include "G3d.h"
#include "volume_sites.h"

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Interpolates a 3D raster using inverse squared distance";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Name of input 3D sites file";
    input->gisprompt = "old,site_lists,sites";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->description = "Name of output 3D raster";
    output->gisprompt = "new,grid3,3d raster";

    Option *field = G_define_option();
    field->key = "field";
    field->type = TYPE_INTEGER;
    field->description = "Numeric attribute field to use";
    static char first_field[] = "1";
    field->answer = first_field;
    Option *neighbors = G_define_option();
    neighbors->key = "npoints";
    neighbors->type = TYPE_INTEGER;
    neighbors->description = "Maximum number of neighboring sites";
    static char default_neighbors[] = "12";
    neighbors->answer = default_neighbors;

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    if (G_legal_filename(output->answer) < 0)
        return EXIT_FAILURE;

    G3D_Region region;
    G3d_initDefaults();
    G3d_getWindow(&region);
    const std::vector<VolumeSite> sites = read_volume_sites(input->answer, atoi(field->answer));

    G3D_Map *map = static_cast<G3D_Map *>(
        G3d_openCellNew(output->answer, G3D_FLOAT, G3D_USE_CACHE_DEFAULT, &region));
    if (!map)
        G3d_fatalError("Cannot create output volume");

    const int requested = atoi(neighbors->answer);
    if (requested <= 0)
        G_fatal_error("The number of points must be positive");
    const std::size_t used = std::min(sites.size(), static_cast<std::size_t>(requested));
    std::vector<std::array<double, 2>> distances(sites.size());
    const int mask_fd = G_maskfd();
    struct Cell_head mask_region{};
    CELL *mask = nullptr;
    if (mask_fd >= 0) {
        G_get_set_window(&mask_region);
        mask = G_allocate_c_raster_buf();
    }
    for (int z = 0; z < region.depths; ++z) {
        const double elevation = region.bottom + (z + 0.5) * region.tb_res;
        for (int y = 0; y < region.rows; ++y) {
            const double north = region.south + (y + 0.5) * region.ns_res;
            if (mask) {
                const int row = static_cast<int>(std::floor(G_northing_to_row(north, &mask_region)));
                if (row < 0 || row >= mask_region.rows)
                    continue;
                if (G_get_c_raster_row(mask_fd, mask, row) < 0)
                    G_fatal_error("Cannot read 2D raster mask");
            }
            for (int x = 0; x < region.cols; ++x) {
                const double east = region.west + (x + 0.5) * region.ew_res;
                if (mask) {
                    const int col = static_cast<int>(std::floor(G_easting_to_col(east, &mask_region)));
                    if (col < 0 || col >= mask_region.cols || !mask[col] ||
                        G_is_c_null_value(&mask[col]))
                        continue;
                }
                for (std::size_t index = 0; index < sites.size(); ++index) {
                    const VolumeSite &site = sites[index];
                    const double dx = site.east - east;
                    const double dy = site.north - north;
                    const double dz = site.elevation - elevation;
                    distances[index] = {dx * dx + dy * dy + dz * dz, site.value};
                }
                std::partial_sort(distances.begin(), distances.begin() + used,
                                  distances.end(), [](const std::array<double, 2> &a,
                                                       const std::array<double, 2> &b) {
                                      return a[0] < b[0];
                                  });
                /* An exact match takes precedence over weighted neighbors. */
                double output_value = distances.front()[1];
                if (distances.front()[0] > 0) {
                    double numerator = 0.0, denominator = 0.0;
                    for (std::size_t index = 0; index < used; ++index) {
                        const double weight = distances.front()[0] / distances[index][0];
                        numerator += weight * distances[index][1];
                        denominator += weight;
                    }
                    output_value = numerator / denominator;
                }
                if (!G3d_putFloat(map, x, y, z, static_cast<float>(output_value)))
                    G3d_fatalError("Cannot write interpolated voxel");
            }
        }
        G_percent(z + 1, region.depths, 2);
    }
    G_free(mask);
    return G3d_closeCell(map) ? EXIT_SUCCESS : EXIT_FAILURE;
}
