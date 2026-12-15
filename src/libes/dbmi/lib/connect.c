#include "gis.h"
#include "dbmi.h"

int
db_set_connection( connection )
    dbConnection   *connection;
{
    if ( connection->driverName )
	G_setenv("DB_DRIVER", connection->driverName);
	
    if ( connection->driverName )
	G_setenv("DB_DRIVER", connection->driverName);

    if ( connection->databaseName )
	G_setenv("DB_DATABASE", connection->databaseName);

    if ( connection->location )
	G_setenv("DB_LOCATION", connection->location);

    if ( connection->user )
	G_setenv("DB_USER", connection->user);

    if ( connection->password )
	G_setenv("DB_PASSWORD", connection->password);

    if ( connection->keycol )
	G_setenv("DB_KEYCOL", connection->keycol);

    return DB_OK;
}

int
db_get_connection( connection )
    dbConnection   *connection;
{
    connection->driverName = G_getenv_optional("DB_DRIVER");
    connection->databaseName = G_getenv_optional("DB_DATABASE");
    connection->location = G_getenv_optional("DB_LOCATION");
    connection->user = G_getenv_optional("DB_USER");
    connection->password = G_getenv_optional("DB_PASSWORD");
    connection->keycol = G_getenv_optional("DB_KEYCOL");

    return DB_OK;
}
