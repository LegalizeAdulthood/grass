/**************************************************************
 * db.execute driver=name database=name [location=name] [input=filename]
 *
 *
 *   process one non-select sql statement.
 *   errors cause an error message to be printed to stderr and exit(1)
 *   successful execution results in exit(0)
 ****************************************************************/

#include <stdlib.h>
#include "gis.h"
#include "client_session.h"
#include "statement.h"
#include "codes.h"

struct {
	char *driver, *database, *location, *input;
} parms;

static void parse_command_line(int argc, char *argv[]);


int main(int argc, char *argv[])
{
    parse_command_line(argc, argv);

    std::unique_ptr<FILE, decltype(&fclose)> opened(
        parms.input ? fopen(parms.input, "r") : nullptr, fclose);
    if (parms.input && !opened)
    {
        perror(parms.input);
        return ERROR;
    }
    FILE *input = opened ? opened.get() : stdin;

    ClientDriver driver(db_start_driver(parms.driver), db_shutdown_driver);
    if (!driver || open_client_database(driver.get(), parms.database, parms.location) != DB_OK)
        return ERROR;

    dbString statement;
    db_init_string(&statement);
    int status = read_statement(input, &statement) == DB_OK ? OK : ERROR;
    if (status == OK && has_statement(&statement))
        status = db_execute_immediate(driver.get(), &statement) == DB_OK ? OK : ERROR;
    db_free_string(&statement);
    if (db_close_database(driver.get()) != DB_OK)
        status = ERROR;
    return status;
}
static void parse_command_line(int argc, char *argv[])
{
    struct Option *driver, *database, *location, *input;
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

    input 		= G_define_option();
    input->key 		= "input";
    input->key_desc 	= "filename";
    input->type 	= TYPE_STRING;
    input->required 	= NO;
    input->description 	= "filename with sql statement";

    G_disable_interactive();
    
    /* Set description */
    module              = G_define_module();
    module->description = ""\
    "Execute any SQL statement.";
    
    if (argc > 1) {
	if(G_parser(argc, argv)) exit(ERROR);
    }

    parms.driver	= driver->answer;
    parms.database	= database->answer;
    parms.location	= location->answer;
    parms.input		= input->answer;
}
