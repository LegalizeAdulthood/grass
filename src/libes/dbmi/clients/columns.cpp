/**************************************************************
 * db.columns driver=name database=name [location=name] table=name
 *
 *
 *   list the column names for a table
 ****************************************************************/

#include <stdlib.h>
#include "gis.h"
#include "client_session.h"
#include "codes.h"

struct {
	char *driver, *database, *location, *table;
} parms;

static void parse_command_line(int argc, char *argv[]);

int
main (int argc, char *argv[])
{
    dbTable *table;
    dbString table_name;
    int col, ncols;

    parse_command_line (argc, argv);

    ClientDriver driver(db_start_driver(parms.driver), db_shutdown_driver);
    if (driver == NULL)
    {
	return ERROR;
    }
    if (open_client_database(driver.get(), parms.database, parms.location) != DB_OK)
    {
	return ERROR;
    }
    db_init_string(&table_name);
    int status = db_set_string(&table_name, parms.table);
    if (status == DB_OK)
        status = db_describe_table(driver.get(), &table_name, &table);
    db_free_string(&table_name);
    if (status != DB_OK)
        return ERROR;

    db_close_database(driver.get());
    driver.reset();

    ncols = db_get_table_number_of_columns(table);
    for (col = 0; col < ncols; col++)
	fprintf (stdout,"%s\n", db_get_column_name(db_get_table_column(table, col)));
    db_free_table(table);
    return OK;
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
    table->key 		= "table";
    table->type 	= TYPE_STRING;
    table->required 	= YES;
    table->description 	= "table name";

    G_disable_interactive();
    /* Set description */
    module              = G_define_module();
    module->description = ""\
    "list all columns for a given table.";
    if (G_parser(argc, argv))
	exit(ERROR);
    
    parms.driver	= driver->answer;
    parms.database	= database->answer;
    parms.location	= location->answer;
    parms.table		= table->answer;
}
