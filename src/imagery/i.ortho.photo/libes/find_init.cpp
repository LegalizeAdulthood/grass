/**************************************************************
* I_find_init (group)
*
* Find the a camera initial file in the current group (if it exists)
**************************************************************/
#include "imagery.h"
#include "ortholib.h"

int I_find_initial(char *group)
{
    char element[] = "INIT_EXP";
    return group && *group && I_find_group_file(group, element);
}
