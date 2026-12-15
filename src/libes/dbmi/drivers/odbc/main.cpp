#include <dbmi.h>
#include "odbc.h"
#include "globals.h"

SQLHENV ODenvi = SQL_NULL_HENV;
SQLHDBC ODconn = SQL_NULL_HDBC;

int main(int argc, char *argv[])
{
    return db_driver(argc, argv);
}
