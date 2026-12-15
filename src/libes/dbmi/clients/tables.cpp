/**************************************************************
 * db.tables driver=name database=name [location=name]
 *
 *
 *  list all tables in a database
 ****************************************************************/

#include <stdlib.h>
#include "gis.h"
#include "client_session.h"
#include "codes.h"

struct {
	char *driver, *database, *location;
	int s;
} parms;

static void parse_command_line(int argc, char *argv[]);

int
main (int argc, char *argv[])
{
    dbString *names;
    int i, count;
    int system_tables;

    parse_command_line (argc, argv);

    ClientDriver driver(db_start_driver(parms.driver), db_shutdown_driver);
    if (driver == NULL)
	return ERROR;

    if (open_client_database(driver.get(), parms.database, parms.location) != DB_OK)
	return ERROR;

    system_tables = parms.s;
    if(db_list_tables (driver.get(), &names, &count, system_tables) != DB_OK)
	return ERROR;
    for (i = 0; i < count; i++)
	fprintf (stdout,"%s\n", db_get_string (&names[i]));

    db_free_string_array(names, count);
    db_close_database(driver.get());
    driver.reset();

    return OK;
}

static void parse_command_line(int argc, char *argv[])
{
    struct Option *driver, *database, *location;
    struct Flag *s;
    struct GModule *module;
    

    driver 		= G_define_option();
    driver->key 	= "driver";
    driver->type 	= TYPE_STRING;
    driver->required 	= NO;
    driver->description = "driver name";

    database 		= G_define_option();
    database->key 	= "database";
    database->type 	= TYPE_STRING;
    database->required 	= NO;
    database->description = "database name";

    location 		= G_define_option();
    location->key 	= "location";
    location->type 	= TYPE_STRING;
    location->required 	= NO;
    location->description = "database location";

    s			= G_define_flag();
    s->key		= 's';
    s->description	= "system tables instead of user tables";

    G_disable_interactive();
    
    /* Set description */
    module              = G_define_module();
    module->description = ""\
    "List all tables for a given database.";
    
    if (argc > 1) {
	if(G_parser(argc, argv)) exit(ERROR);
    }

    parms.driver	= driver->answer;
    parms.database	= database->answer;
    parms.location	= location->answer;
    parms.s		= s->answer;
}
