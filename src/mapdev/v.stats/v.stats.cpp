#include <cstdio>

#include "gis.h"
#include "Vect.h"

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Print information about a binary vector map.";

    Option *map = G_define_option();
    map->key = "map";
    map->type = TYPE_STRING;
    map->required = YES;
    map->gisprompt = "old,dig,vector";
    map->description = "Vector map to inspect";

    Flag *header = G_define_flag();
    header->key = 'h';
    header->description = "Display header information";

    if (G_parser(argc, argv))
        return 1;

    char search_mapsets[] = "";
    char *mapset = G_find_vector(map->answer, search_mapsets);
    if (!mapset)
    {
        G_fatal_error("Could not find vector map <%s>", map->answer);
        return 1;
    }
    Map_info vector{};
    const int level = Vect_open_old(&vector, map->answer, mapset);
    if (level < 1)
    {
        G_fatal_error("Unable to open vector map <%s>", map->answer);
        return 1;
    }

    if (level < 2)
        std::puts("\nv.support has not been run.  Only Level 1 data available.\n");

    std::printf("\nFormat: Version %d.%d  (Level %d access)",
                vector.head.Version_Major, vector.head.Version_Minor, level);
    if (vector.head.Version_Major >= 4)
        std::puts(vector.head.portable ? "  (Portable)" :
                                         "  (Machine Dependant, Non-portable)");
    else
#ifdef PORTABLE_3
        std::puts("\n   (Portability Unknown, Assume 3.0 Portable Format)");
#else
        std::puts("\n   (Portability Unknown, Assume Non-portable Format)");
#endif
    std::putchar('\n');

    // Display header information, if requested.
    if (header->answer)
        dig_write_head_ascii(stdout, &vector.head);

    if (level >= 2)
    {
        std::printf("\nNumber of Lines: %5d\n", vector.n_lines);
        std::printf("Number of Nodes: %5d\n", vector.n_nodes);
        std::printf("Number of Areas: %5d   (%s)\n", vector.n_areas,
                    vector.all_areas ? "complete" : "incomplete");
        std::printf("Number of Isles: %5d   (%s)\n", vector.n_isles,
                    vector.all_isles ? "complete" : "incomplete");
        std::printf("Number of Atts : %5d\n", vector.n_atts);
    }
    else
    {
        line_pnts *points = Vect_new_line_struct();
        if (!points)
        {
            Vect_close(&vector);
            G_fatal_error("Unable to allocate vector geometry");
            return 1;
        }
        int count = 0;
        int type = Vect_read_next_line(&vector, points);
        while (type >= 0)
        {
            ++count;
            type = Vect_read_next_line(&vector, points);
        }
        Vect_destroy_line_struct(points);
        if (type != -2)
        {
            Vect_close(&vector);
            G_fatal_error("Unable to read vector geometry");
            return 1;
        }
        std::printf("\nNumber of Lines: %5d\n", count);
    }

    return Vect_close(&vector) != 0 || std::fflush(stdout) != 0;
}
