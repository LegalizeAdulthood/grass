/***********************************************************
* I_fopen_group_init_new (group)
* I_fopen_group_init_old (group)
*
* fopen() the imagery group reference file (containing the number
* of files and the names of the cell files which comprise
* the group)
**********************************************************/
#include "imagery.h"

FILE *
I_fopen_group_init_new (char *group)
{
    char element[] = "INIT_EXP";
    return I_fopen_group_file_new(group, element);
}

FILE *
I_fopen_group_init_old (char *group)
{
    char element[] = "INIT_EXP";
    return I_fopen_group_file_old(group, element);
}
