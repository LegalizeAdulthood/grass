/*
 * $Id$
 */

#include <dbmi/xdr.h>

int db_send_float(float value)
{
    return grass_dbmi::send_number(value, grass_xdr::write_float);
}

int db_recv_float(float *value)
{
    return grass_dbmi::receive_number(*value, grass_xdr::read_float);
}

int db_send_float_array(float *values, int count)
{
    return grass_dbmi::send_numbers(values, count, grass_xdr::write_float);
}

/* Returns an allocated array of floats for the caller to free. */
int db_recv_float_array(float **values, int *count)
{
    return grass_dbmi::receive_numbers(values, count, grass_xdr::read_float);
}
