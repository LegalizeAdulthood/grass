/* Select a camera reference file for the imagery group. */
#include <cstdio>
#include <cstdlib>

#include "orthophoto.h"

bool edit_camera(bool existing, Ortho_Camera_File_Ref *camera);

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s group\n", argv[0]);
        return EXIT_FAILURE;
    }
    G_gisinit(argv[0]);
    char *group = argv[1];
    if (G_legal_filename(group) < 0 || !I_find_group(group))
    {
        G_warning("Imagery group [%s] does not exist", group);
        return EXIT_FAILURE;
    }

    char camera[30];
    if (!I_ask_camera_any("Enter a camera reference file to be used with this imagery group", camera))
        return EXIT_SUCCESS;
    Ortho_Camera_File_Ref metadata{};
    const bool exists = I_find_camera(camera);
    if (exists && !I_get_cam_info(camera, &metadata))
        return EXIT_FAILURE;
    if (!edit_camera(exists, &metadata))
        return EXIT_SUCCESS;

    /* Save the camera before linking the imagery group to it. */
    if (!I_put_cam_info(camera, &metadata) || !I_put_group_camera(group, camera))
    {
        G_warning("Cannot save camera [%s] for group [%s]", camera, group);
        return EXIT_FAILURE;
    }
    fprintf(stderr, "Group [%s] in location [%s] mapset [%s] uses camera [%s]\n",
            group, G_location(), G_mapset(), camera);
    return EXIT_SUCCESS;
}
