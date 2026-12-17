#include <string>

#include "imagery.h"
#include "ortholib.h"
#include "gis.h"
/******************************************************
* I_open_cam_file_new()
* I_open_cam_file_old()
*
* open new and old imagery group files in the current mapset
*******************************************************/
static void camera_error(const char *camera, const char *file,
                         const char *prefix, const char *suffix);

int
I_open_cam_file_new (char *camera, char *file)
{
    int fd;

/* get group element name */
    char element[] = "camera";

    fd = G_open_new (element, camera);
    if (fd < 0)
        camera_error (camera, file, "can't create ", "");
    return fd;
}

int
I_open_cam_file_old (char *camera, char *file)
{
    int fd;

/* find the file first */
    if (!I_find_camera_file (camera, file))
    {
        camera_error (camera, file, "", " not found");
        return -1;
    }

/* get group element name */
    std::string element = std::string("camera/") + camera;

    fd = G_open_old(element.data(), camera, G_mapset());
    if (fd < 0)
        camera_error (camera, file, "can't open ", "");
    return fd;
}

static void camera_error(const char *camera, const char *file,
                         const char *prefix, const char *suffix)
{
    G_warning("%sfile [%s] of group [%s in %s]%s", prefix, file, camera, G_mapset(), suffix);
}
