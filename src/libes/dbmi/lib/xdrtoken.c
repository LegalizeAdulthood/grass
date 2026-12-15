#include "dbmi.h"

int db_send_token (token)
    dbToken *token;
{
    return db_send_int (*token);
}

int db_recv_token (token)
    dbToken *token;
{
    return db_recv_int (token);
}
