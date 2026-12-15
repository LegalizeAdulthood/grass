#include <dbmi/xdr.h>

namespace
{
FILE *outgoing;
FILE *incoming;
}

void db_set_protocol_fds(FILE *send, FILE *recv)
{
    outgoing = send;
    incoming = recv;
}

namespace grass_dbmi
{
FILE *send_stream()
{
    return outgoing;
}

FILE *receive_stream()
{
    return incoming;
}

int protocol_error()
{
    db_protocol_error();
    return DB_PROTOCOL_ERR;
}

int finish_send(bool written)
{
    return written && std::fflush(outgoing) == 0 ? DB_OK : protocol_error();
}
}
