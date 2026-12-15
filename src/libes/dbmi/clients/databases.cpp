#include <stdlib.h>
#include "client_session.h"
#include "gis.h"
#include "codes.h"
#include <climits>
#include <string>
#include <vector>

static void parse_command_line(int argc, char *argv[]);
static int get_locations(dbString **locations, int *count);

struct {
	char *driver;
	char **locations;
	int l;
} parms;

int
main (int argc, char *argv[])
{
    dbHandle *handles;
    dbString *locations;
    int nlocs;
    int count, i;

    parse_command_line(argc, argv);

    ClientDriver driver(db_start_driver(parms.driver), db_shutdown_driver);
    if (driver == NULL)
    {
	fprintf (stderr, "Can't run driver %s\n", parms.driver ? parms.driver : "");
	return ERROR;
    }
    int status = get_locations(&locations, &nlocs);
    if (status != DB_OK)
        return ERROR;
    status = db_list_databases(driver.get(), locations, nlocs, &handles, &count);
    db_free_string_array(locations, nlocs);
    if (status != DB_OK)
        return ERROR;
    driver.reset();

    for (i = 0; i < count; i++)
    {
	fprintf (stdout,"%s", db_get_handle_dbname(&handles[i]));
	if(parms.l)
	    fprintf (stdout," %s", db_get_handle_dbpath(&handles[i]));
	fprintf (stdout,"\n");
    }
    db_free_handle_array(handles, count);
    return OK;
}

static void parse_command_line(int argc, char *argv[])
{
    struct Option *driver, *location;
    struct Flag *l;
    struct GModule *module;

    driver 		= G_define_option();
    driver->key 	= "driver";
    driver->type 	= TYPE_STRING;
    driver->required 	= NO;               /* changed yo NO by RB, 4/2000 */
    driver->description = "driver name";

    location 		= G_define_option();
    location->key 	= "location";
    location->type 	= TYPE_STRING;
    location->required 	= NO;
    location->multiple 	= YES;
    location->description= "database location(s)";

    l 			= G_define_flag();
    l->key 		= 'l';
    l->description	= "output database location also";

    G_disable_interactive();

    /* Set description */
    module              = G_define_module();
    module->description = ""\
    "List all databases for a given driver.";

    if (argc > 1) {
	if (G_parser(argc, argv)) exit(ERROR);
    }

    parms.driver     = driver->answer;
    parms.l          = l->answer;
    parms.locations  = location->answers; /* NOTE THE PLURAL 'answers' HERE */
}

static int get_locations(dbString **locations, int *count)
{
    *locations = nullptr;
    *count = 0;
    if (!parms.locations)
        return DB_OK;

    /* Each locations argument may contain a colon-separated list. */
    std::vector<std::string> paths;
    for (char **argument = parms.locations; *argument; ++argument)
    {
        const std::string input(*argument);
        for (std::size_t begin = 0; begin < input.size();)
        {
            std::size_t end = input.find(':', begin);
            /* A drive specifier is part of the location, not a separator. */
            if (end == begin + 1 && end + 1 < input.size() &&
                (input[end + 1] == '/' || input[end + 1] == '\\'))
                end = input.find(':', end + 1);
            if (end != begin)
                paths.push_back(input.substr(begin, end - begin));
            if (end == std::string::npos)
                break;
            begin = end + 1;
        }
    }

    if (paths.size() > INT_MAX)
    {
        db_memory_error();
        return DB_MEMORY_ERR;
    }
    const int size = static_cast<int>(paths.size());
    dbString *list = db_alloc_string_array(size);
    if (!list)
        return DB_MEMORY_ERR;
    for (int index = 0; index < size; ++index)
    {
        const int status = db_set_string(&list[index], paths[index].c_str());
        if (status != DB_OK)
        {
            db_free_string_array(list, size);
            return status;
        }
    }
    *locations = list;
    *count = size;
    return DB_OK;
}
