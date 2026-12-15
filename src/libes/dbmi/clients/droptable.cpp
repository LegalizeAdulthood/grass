#include <stdlib.h>
#include "client_session.h"
#include "gis.h"
#include "codes.h"

struct {
	char *driver, *database, *location, *table;
} parms;

static void parse_command_line(int argc, char *argv[]);

int
main (int argc, char *argv[])
{
    dbString table;
    int stat;

    parse_command_line (argc, argv);

    /* driver = db_start_driver (argv[1]); */
    ClientDriver driver(db_start_driver(parms.driver), db_shutdown_driver);
    if (driver == NULL)
    {
	fprintf (stderr, "Can't run driver %s\n", parms.driver ? parms.driver : "");
	return 1;
    }

    db_init_string (&table);
    stat = db_set_string(&table, parms.table);
    if (stat == DB_OK)
        stat = open_client_database(driver.get(), parms.database, parms.location);
    if(stat == DB_OK)
	stat = db_drop_table (driver.get(), &table);
    db_free_string(&table);
    driver.reset();

    return stat == DB_OK ? OK : ERROR;
}

static void parse_command_line(int argc, char *argv[])
{
    struct Option *driver, *database, *location, *table;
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

    table 		= G_define_option();
    table->key	 	= "table";
    table->type 	= TYPE_STRING;
    table->required 	= YES;
    table->description = "table name";

    G_disable_interactive();
    
    /* Set description */
    module              = G_define_module();
    module->description = ""\
    "Remove a table from database.";
    
    if(G_parser(argc, argv))
	exit(ERROR);

    parms.driver	= driver->answer;
    parms.database	= database->answer;
    parms.location	= location->answer;
    parms.table		= table->answer;
}
