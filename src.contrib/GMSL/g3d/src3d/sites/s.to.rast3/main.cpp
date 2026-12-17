/*
 * s.to.rast3
 *
 * 1/2001: added field parameter Markus Neteler
 * s.to.r3 was developed 2000 from s.vol.idw written
 * by Jaro Hofierka
 *
 * s.to rast3 reads a sites list and writes 3d raster (voxel) maps.
 *
 *			input: x|y|z|%w
 *			output: G3D file
 ************************************************************************/

#include <cstdlib>
#include "gis.h"
#include "G3d.h"
#include "volume_sites.h"

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Writes 3D site values to the corresponding voxels";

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

    /* Place each point in its corresponding voxel. Unused voxels remain null. */
    for (const VolumeSite &site : sites) {
        if (site.east < region.west || site.east >= region.east ||
            site.north < region.south || site.north >= region.north ||
            site.elevation < region.bottom || site.elevation >= region.top)
            continue;
        const int x = static_cast<int>((site.east - region.west) / region.ew_res);
        const int y = static_cast<int>((site.north - region.south) / region.ns_res);
        const int z = static_cast<int>((site.elevation - region.bottom) / region.tb_res);
        if (!G3d_putFloat(map, x, y, z, static_cast<float>(site.value)))
            G3d_fatalError("Cannot write site voxel");
    }
    return G3d_closeCell(map) ? EXIT_SUCCESS : EXIT_FAILURE;
}
