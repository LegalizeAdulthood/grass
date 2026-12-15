#include <dbmi/xdr.h>
#include <dbmi/macros.h>

/******** client only ***************/

int db_start_procedure_call(int procnum)
{
    int reply;
    DB_SEND_INT(procnum);
    DB_RECV_INT(&reply);
    if (reply == procnum)
        return DB_OK;
    if (reply == 0)
    {
        db_noproc_error(procnum);
        return DB_PROTOCOL_ERR;
    }
    return grass_dbmi::protocol_error();
}

/***** driver only *******************/

/* Return DB_OK for a procedure number and DB_EOF at the end of input. */
int db_recv_procnum(int *n)
{
    FILE *stream = grass_dbmi::receive_stream();
    return stream && grass_dbmi::read_integral(stream, *n) ? DB_OK : DB_EOF;
}

int db_send_procedure_ok(int n)
{
    return db_send_int(n);
}

int db_send_procedure_not_implemented(int n)
{
    return db_send_int(n ? 0 : -1);
}
