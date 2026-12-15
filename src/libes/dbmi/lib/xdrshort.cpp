#include <dbmi/xdr.h>

int db_send_short(int value)
{
    return grass_dbmi::send_number(static_cast<short>(value), grass_dbmi::write_integral<short>);
}

int db_recv_short(short *value)
{
    return grass_dbmi::receive_number(*value, grass_dbmi::read_integral<short>);
}

int db_send_short_array(short *values, int count)
{
    return grass_dbmi::send_numbers(values, count, grass_dbmi::write_integral<short>);
}

/* Returns an allocated array of shorts for the caller to free. */
int db_recv_short_array(short **values, int *count)
{
    return grass_dbmi::receive_numbers(values, count, grass_dbmi::read_integral<short>);
}
