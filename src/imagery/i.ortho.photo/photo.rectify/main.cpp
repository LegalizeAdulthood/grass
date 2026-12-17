#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <stdexcept>

#include "ortho_raster.h"
#include "rectification_menu.h"

namespace
{
struct Orthophoto
{
    Ortho_Image_Group group{};

    ~Orthophoto()
    {
        I_free_group_ref(&group.group_ref);
        Ortho_Photo_Points &fiducials = group.photo_points;
        G_free(fiducials.e1);
        G_free(fiducials.n1);
        G_free(fiducials.e2);
        G_free(fiducials.n2);
        G_free(fiducials.status);
        Ortho_Control_Points &terrain = group.control_points;
        G_free(terrain.e1);
        G_free(terrain.n1);
        G_free(terrain.z1);
        G_free(terrain.e2);
        G_free(terrain.n2);
        G_free(terrain.z2);
        G_free(terrain.status);
    }
};

void read_camera(char *name, Ortho_Image_Group &group)
{
    char camera[30];
    if (!I_get_group_camera(name, camera) || !I_get_cam_info(camera, &group.camera_ref))
        throw std::runtime_error("Select a readable camera record for the imagery group");
    if (I_find_initial(name) && !I_get_init_info(name, &group.camera_exp))
        throw std::runtime_error("Cannot read the initial camera exposure record");

    /* Fit the image-to-camera transform from fiducial reference points. */
    if (!I_get_ref_points(name, &group.photo_points) ||
        I_compute_ref_equations(&group.photo_points, group.E12, group.N12, group.E21, group.N21) != 1)
        throw std::runtime_error("The fiducial points do not determine an image transform");

    /* The ground control file already contains photo coordinates. */
    if (!I_get_con_points(name, &group.control_points) ||
        I_compute_ortho_equations(&group.control_points, &group.camera_ref, &group.camera_exp,
                                   &group.XC, &group.YC, &group.ZC,
                                   &group.omega, &group.phi, &group.kappa) != 1)
        throw std::runtime_error("The ground control points do not determine camera orientation");
}

void select_window(TargetLocation &target, Ortho_Image_Group &group,
                   const std::vector<RectificationOutput> &outputs)
{
    const int choice = choose_rectification_number(
        "1. Use the current target region\n"
        "2. Derive and edit the smallest region covering a reference image\n> ", 2);
    if (choice == 1)
        return;

    for (std::size_t index = 0; index < outputs.size(); index++)
    {
        const Ref_Files &entry = group.group_ref.file[outputs[index].raster];
        fprintf(stderr, "%zu. %s@%s\n", index + 1, entry.name, entry.mapset);
    }
    const int index = choose_rectification_number("Select the reference image: ",
                                                   static_cast<int>(outputs.size()));
    Ref_Files &reference = group.group_ref.file[outputs[index - 1].raster];
    Cell_head image{};
    if (G_get_cellhd(reference.name, reference.mapset, &image) < 0)
        throw std::runtime_error("Cannot read the reference image dimensions");

    ortho_window(target.window, image, group, active_mean_elevation(group.control_points));
    if (ask_window(&target.window) != 0)
        throw std::runtime_error("Cannot set the orthophoto target region");

    /* Keep the adjusted target region for the remaining imagery operations. */
    target.select(true);
    if (G_put_window(&target.window) < 0)
        throw std::runtime_error("Cannot save the orthophoto target region");
    target.select(false);
    fprintf(stderr, "Saved the orthophoto target region\n");
}
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s group\n", argv[0]);
        return EXIT_FAILURE;
    }
    G_gisinit(argv[0]);

    try
    {
        char *name = argv[1];
        Orthophoto session;
        I_init_group_ref(&session.group.group_ref);
        if (G_legal_filename(name) < 0 || !I_get_group_ref(name, &session.group.group_ref) ||
            session.group.group_ref.nfiles < 1)
            throw std::runtime_error("Imagery group has no input rasters");

        TargetLocation target(name);
        const std::vector<RectificationOutput> outputs =
            choose_rectification_rasters(session.group.group_ref, target);
        if (outputs.empty())
            return EXIT_SUCCESS;

        char elevation[40], elevation_mapset[40], elevation_location[80];
        char expression[80], units[80], null_value[80];
        if (!I_get_group_elev(name, elevation, elevation_mapset, elevation_location,
                              expression, units, null_value))
            throw std::runtime_error("Select an elevation raster with photo.elev");
        target.select(true);
        const bool elevation_matches = strcmp(elevation_location, G_location()) == 0;
        target.select(false);
        if (!elevation_matches)
            throw std::runtime_error("The elevation raster is from a different target location");

        read_camera(name, session.group);
        select_window(target, session.group, outputs);
        ortho_rasters(target, session.group, outputs, elevation, elevation_mapset);
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
