/* @(#)v.export_gef.c   1.1   03/08/91 GRASS4.0 */
/* @(#)Vexport_gef.c   1.0   02/90 GRASS3.1 */
/*
**  Written by  R.L.Glenn
**  USDA, Soil Conservation Service, CGIS Division
*/
#include <cstdio>

#include "gis.h"
#include "scs_gef.h"

/*
USAGE:  v.out.gef input=vector file output=gef file
*/

int main(int argc, char **argv)
{
    /* Show advertising */
    G_gisinit(argv[0]);
    G_define_module()->description = "Exports a vector map as SCS Geographic Export Format.";

    struct Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->gisprompt = "old,dig,vector";
    input->description = "Vector input map";

    struct Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->gisprompt = "new,gef,gef";
    output->description = "SCS GEF output map";

    if (G_parser(argc, argv))
        return 1;

    char *name = input->answer;
    char *mapset = G_find_vector2(name, "");
    if (!mapset)
        G_fatal_error("Could not find vector map <%s>", name);

    /* Do initial read of input DIGIT file */
    struct Map_info map = {};
    if (Vect_open_old(&map, name, mapset) < 2)
        G_fatal_error("Vector map <%s> needs topology. Run v.support first.", name);

    /* Get projection information for the input location. */
    const int projection_code = G_projection();
    const bool projected = projection_code != PROJECTION_XY && projection_code != PROJECTION_LL;
    struct Key_Value *keys = projected ? G_get_projinfo() : nullptr;
    if (projected && !keys)
        G_fatal_error("Unable to read PROJ_INFO for the current location");
    ScsExportProjection projection(keys);

    GefHeader header = {};
    if (!get_head_info(map.head, header)) {
        if (keys)
            G_free_key_value(keys);
        Vect_close(&map);
        return 1;
    }

    FILE *output_file = G_fopen_new("gef", output->answer);
    if (!output_file)
        G_fatal_error("Unable to write GEF output <%s>", output->answer);

    struct Categories cats = {};
    if (G_read_vector_cats(name, mapset, &cats) < 0)
        G_init_cats(0, "", &cats);
    /* Initialize the Point structure, ONCE */
    struct line_pnts *points = Vect_new_line_struct();

    write_gef_head(map, header, keys, projection, output_file);
    write_gef_lines(map, points, &cats, projection, output_file);
    write_gef_points(map, points, &cats, projection, output_file);
    /* Write Feature information (if any) */
    write_gef_featrs(map, points, &cats, projection, output_file);
    std::fputs("-end\n", output_file);
    const bool write_error = std::ferror(output_file) != 0;
    if (std::fclose(output_file) != 0 || write_error)
        G_fatal_error("Unable to finish GEF output <%s>", output->answer);

    if (keys)
        G_free_key_value(keys);
    G_free_cats(&cats);
    Vect_destroy_line_struct(points);
    Vect_close(&map);
    return 0;
}
