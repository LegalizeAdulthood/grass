/**********************************************************
* I_get_group_camera (group, &Cam_Ref);
* I_put_group_camera (group, &Cam_Ref);
**********************************************************/
#include "orthophoto.h"
#include "ortholib.h"

/* Put the "camera" name into the group file "CAMERA" */
int I_put_group_camera (char *group, char *camera)
{
    FILE *fd;

    G_suppress_warnings(1);
    fd = I_fopen_group_camera_new(group) ;
    G_suppress_warnings(0);
    if (!fd) return 0;

    const int status = fprintf(fd, "%s\n", camera);
    return fclose(fd) == 0 && status >= 0;
}

/* Return the camera name from the group file CAMERA */
int I_get_group_camera (char *group, char *camera)
{
    char buf[200];
    FILE *fd;

    G_suppress_warnings(1);
    fd = I_fopen_group_camera_old(group) ;
    G_suppress_warnings(0);
    if (!fd)
      {
        G_warning("Unable to open camera file for group [%s] in mapset [%s]", group, G_mapset());
        return 0;
      }
    char stored[30], extra;
    const bool valid = fgets(buf, sizeof(buf), fd) &&
        sscanf(buf, "%29s %c", stored, &extra) == 1;
    fclose(fd);
    if (!valid)
        return 0;
    G_strncpy(camera, stored, sizeof(stored) - 1);
    return 1;
}
