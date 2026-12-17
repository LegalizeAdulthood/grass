#include <filesystem>
#include <string.h>
#include "imagery.h"
#include "globals.h"
/* read the target for the group and cast it into the alternate GRASS env */

static int which_env;
static char buf[1024];

int get_target (void)
{
    char location[40];
    char mapset[40];
    int stat;

    if (!I_get_target(group.name, location, mapset))
    {
	sprintf(buf, "Target information for group [%s] missing\n", group.name);
	goto error;
    }

    if (!std::filesystem::is_directory(std::filesystem::path(G_gisdbase()) / location))
    {
	sprintf (buf,"Target location [%s] not found\n", location);
	goto error;
    }
    G_create_alt_env();
    G_setenv_in_memory ("LOCATION_NAME", location);
    stat = G_mapset_permissions(mapset);
    if (stat > 0)
    {
	G_setenv_in_memory ("MAPSET", mapset);
	G_create_alt_search_path();
	G_switch_env();
	G_switch_search_path();
	which_env = 0;
	return 1;
    }
    sprintf (buf, "Mapset [%s] in target location [%s] - ",
		mapset, location);
    strcat (buf, stat == 0 ? "permission denied\n" : "not found\n");
error:
    strcat (buf, "Please run i.target for group ");
    strcat (buf, group.name);
    G_fatal_error("%s", buf);
}

int select_current_env (void)
{
    if (which_env != 0)
    {
	G_switch_env();
	G_switch_search_path();
	which_env = 0;
    }

    return 0;
}

int select_target_env (void)
{
    if (which_env != 1)
    {
	G_switch_env();
	G_switch_search_path();
	which_env = 1;
    }

    return 0;
}
