#include "dbmi.h"
#include "prototypes.h"
#include <dbmi/macros.h>

int
db_d_close_database(void)
{
    int stat;

/* no arg(s) */

/* see if a database is open */
    if (!db_test_database_open())
    {
	db_error ("no database is open");
	DB_SEND_FAILURE();
	return DB_OK;
    };
/* make sure all cursors are closed */
    db_close_all_cursors();

/* call the procedure */
    stat = db_driver_close_database();

/* send the return code */
    if (stat != DB_OK)
    {
	DB_SEND_FAILURE();
	return DB_OK;
    }
    DB_SEND_SUCCESS();

/* clear the driver state */
    db_mark_database_closed ();
    db_init_driver_state();

/* no results */
    return DB_OK;
}
