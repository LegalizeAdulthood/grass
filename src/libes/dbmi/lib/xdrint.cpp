#include <dbmi/xdr.h>

int db_send_int(int value)
{
    return grass_dbmi::send_number(value, grass_dbmi::write_integral<int>);
}

int db_recv_int(int *value)
{
    return grass_dbmi::receive_number(*value, grass_dbmi::read_integral<int>);
}

int db_send_int_array(int *values, int count)
{
    return grass_dbmi::send_numbers(values, count, grass_dbmi::write_integral<int>);
}

/* Returns an allocated array of integers for the caller to free. */
int db_recv_int_array(int **values, int *count)
{
    return grass_dbmi::receive_numbers(values, count, grass_dbmi::read_integral<int>);
}
