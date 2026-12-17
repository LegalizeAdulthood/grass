/***********************************************************
* I_fopen_group_elev_new (group)
* I_fopen_group_elev_old (group)
*
* fopen() the imagery group elev reference file "ELEVATION"
* (containing the name of the elev associated with the block)
**********************************************************/
#include "imagery.h"
#include "orthophoto.h"

FILE *I_fopen_group_elev_new (char *group)
{
    char element[] = "ELEVATION";
    return I_fopen_group_file_new(group, element);
}

FILE *I_fopen_group_elev_old (char *group)
{
    char element[] = "ELEVATION";
    return I_fopen_group_file_old(group, element);
}

int I_find_group_elev_file (char *group)
{
    char element[] = "ELEVATION";
    return I_find_group_file(group, element);
}
