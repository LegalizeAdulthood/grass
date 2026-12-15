#include "dbmi.h"
#include <dbmi/macros.h>

int db_send_success(void)
{
    return db_send_int(DB_OK);
}

int db_send_failure(void)
{
    DB_SEND_INT(DB_FAILED);
    return db_send_Cstring(db_get_error_msg());
}

int db_recv_return_code(int *ret_code)
{
    /* Get the return code first. */
    DB_RECV_INT(ret_code);
    if (*ret_code == DB_OK)
        return DB_OK;

    /* The only other valid code is DB_FAILED. */
    if (*ret_code != DB_FAILED)
    {
        db_protocol_error();
        return DB_PROTOCOL_ERR;
    }

    /* Get the error message from the driver. */
    dbString message;
    db_init_string(&message);
    const int status = db_recv_string(&message);
    if (status == DB_OK)
        db_error(db_get_string(&message));
    db_free_string(&message);
    return status;
}
