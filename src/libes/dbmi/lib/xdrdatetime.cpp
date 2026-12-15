#include "dbmi.h"
#include <dbmi/macros.h>

int db_send_datetime(dbDateTime *t)
{
    DB_SEND_CHAR(t->current);
    if (!t->current)
    {
	DB_SEND_INT(t->year);
	DB_SEND_INT(t->month);
	DB_SEND_INT(t->day);
	DB_SEND_INT(t->hour);
	DB_SEND_INT(t->minute);
	DB_SEND_DOUBLE(t->seconds);
    }

    return DB_OK;
}

int db_recv_datetime(dbDateTime *t)
{
    char current;
    DB_RECV_CHAR(&current);
    if (current)
    {
        t->current = current;
        return DB_OK;
    }

    dbDateTime decoded = {};
    DB_RECV_INT(&decoded.year);
    DB_RECV_INT(&decoded.month);
    DB_RECV_INT(&decoded.day);
    DB_RECV_INT(&decoded.hour);
    DB_RECV_INT(&decoded.minute);
    DB_RECV_DOUBLE(&decoded.seconds);
    *t = decoded;
    return DB_OK;
}
