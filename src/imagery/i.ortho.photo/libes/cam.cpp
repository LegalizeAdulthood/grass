/***********************************************************
* I_fopen_group_camera_new (group)
* I_fopen_group_camera_old (group)
*
* fopen() the imagery group camera reference file "CAMERA"
* (containing the name of the camera associated with the group)
**********************************************************/
#include "imagery.h"
#include "orthophoto.h"
#include "ortholib.h"

FILE *I_fopen_group_camera_new (char *group)
{
    char element[] = "CAMERA";
    return I_fopen_group_file_new(group, element);
}

FILE *I_fopen_group_camera_old (char *group)
{
    char element[] = "CAMERA";
    return I_fopen_group_file_old(group, element);
}
