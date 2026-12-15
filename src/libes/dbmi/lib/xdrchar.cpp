#include <dbmi/xdr.h>

int db_send_char(int value)
{
    return grass_dbmi::send_number(static_cast<char>(value), grass_dbmi::write_integral<char>);
}

int db_recv_char(char *value)
{
    return grass_dbmi::receive_number(*value, grass_dbmi::read_integral<char>);
}
