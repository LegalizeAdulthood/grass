/***********************************************************
* I_fopen_group_ref_new (group)
* I_fopen_group_ref_old (group)
*
* fopen() the imagery group reference file (containing the number
* of files and the names of the cell files which comprise
* the group)
**********************************************************/
#include "imagery.h"

FILE *
I_fopen_group_ref_new (
    char *group)
{
    char filename[] = "REF";
    return I_fopen_group_file_new (group, filename);
}

FILE *
I_fopen_group_ref_old (
    char *group)
{
    char filename[] = "REF";
    return I_fopen_group_file_old (group, filename);
}

/*
FILE *
I_fopen_group_ref_append (
    char *group)
{
    char filename[] = "REF";
    return I_fopen_group_file_append (group, filename);
}
*/

FILE *
I_fopen_subgroup_ref_new (
    char *group,
    char *subgroup)
{
    char filename[] = "REF";
    return I_fopen_subgroup_file_new (group, subgroup, filename);
}

FILE *
I_fopen_subgroup_ref_old (
    char *group,
    char *subgroup)
{
    FILE *fd;

    char filename[] = "REF";
    fd = I_fopen_subgroup_file_old (group, subgroup, filename);
    return fd;
}
