#include <string>

#include "gis.h"
/******************************************************
* I_fopen_cam_file_new()
* I_fopen_cam_file_append()
* I_fopen_cam_file_old()
*
* fopen new camera files in the current mapset
* fopen old camera files anywhere
*******************************************************/
static void camera_error(const char *camera, const char *action);

FILE *I_fopen_cam_file_new (char *camera)
{
    FILE *fd;

/* get group element name */
    char element[] = "camera";

    fd = G_fopen_new (element, camera);
    if (!fd)
        camera_error(camera, "Cannot create");
    return fd;
}

FILE *I_fopen_cam_file_append (char *camera)
{
    FILE *fd;

/* get group element name */
    std::string element = std::string("camera/") + camera;

    fd = G_fopen_append(element.data(), camera);
    if (!fd)
        camera_error(camera, "Cannot append");
    return fd;
}

FILE *I_fopen_cam_file_old (char *camera)
{
    FILE *fd;

/* get group element name */
    char element[] = "camera";

    fd = G_fopen_old (element,camera, G_mapset());
    if (!fd)
        camera_error(camera, "Cannot open");
    return fd;
}

static void camera_error(const char *camera, const char *action)
{
    G_warning("%s camera file [%s] in [%s %s]", action, camera, G_location(), G_mapset());
}
