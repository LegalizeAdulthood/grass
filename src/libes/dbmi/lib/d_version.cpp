#include "dbmi.h"
#include <dbmi/macros.h>

int
db_d_version(void)
{
/* no arg(s) */

/* send the return code */
    DB_SEND_SUCCESS();

/* send version */
    DB_SEND_C_STRING (DB_VERSION);
    return DB_OK;
}
