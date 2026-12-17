#include <string>
#include "gis.h"
#include "gis_terminal.h"
#include <string.h>
#include "local_proto.h"

int scan_gis (
    const char *element, const char *desc, const char *key, const char *data,
    char *name, char *mapset, int gobble)
{
    char *ms;
    std::string element_name(element), description(desc);


    *mapset = 0;
    if (sscanf (data, "%99s %49s", name, mapset) < 1)
    {
	error (key,data,"illegal request");
	if (gobble)
	    gobble_input();
	return 0;
    }

    if (strcmp(name,"list") == 0)
    {
	if (gis_isatty(0))
	    G_list_element(element_name.data(), description.data(), mapset, nullptr);
	reject();
	return 0;
    }

    ms = G_find_file2(element_name.data(), name, mapset);
    if (ms == NULL)
    {
	error (key, data, "not found");
	if (gobble)
	    gobble_input();
	return 0;
    }
    strcpy (mapset, ms);
    return 1;
}
