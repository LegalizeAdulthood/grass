#include <dbmi/xdr.h>

int db_send_double(double value)
{
    return grass_dbmi::send_number(value, grass_xdr::write_double);
}

int db_recv_double(double *value)
{
    return grass_dbmi::receive_number(*value, grass_xdr::read_double);
}

int db_send_double_array(double *values, int count)
{
    return grass_dbmi::send_numbers(values, count, grass_xdr::write_double);
}

/* Returns an allocated array of doubles for the caller to free. */
int db_recv_double_array(double **values, int *count)
{
    return grass_dbmi::receive_numbers(values, count, grass_xdr::read_double);
}
