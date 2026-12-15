#ifndef GRASS_DBMI_XDR_H
#define GRASS_DBMI_XDR_H

#include "dbmi.h"
#include "grass_xdr.h"

#include <cstdint>
#include <cstdlib>

namespace grass_dbmi
{
FILE *send_stream();
FILE *receive_stream();
int protocol_error();
int finish_send(bool written);

template <typename Integer>
bool write_integral(FILE *stream, Integer value)
{
    return grass_xdr::write_integer(stream, static_cast<std::int32_t>(value));
}

template <typename Integer>
bool read_integral(FILE *stream, Integer &value)
{
    std::int32_t encoded;
    if (!grass_xdr::read_integer(stream, encoded))
        return false;
    value = static_cast<Integer>(encoded);
    return true;
}

template <typename Value>
int send_number(Value value, bool (*write)(FILE *stream, Value value))
{
    FILE *stream = send_stream();
    return finish_send(stream && write(stream, value));
}

template <typename Value>
int receive_number(Value &value, bool (*read)(FILE *stream, Value &value))
{
    FILE *stream = receive_stream();
    return stream && read(stream, value) ? DB_OK : protocol_error();
}

template <typename Value>
int send_numbers(const Value *values, int count,
                 bool (*write)(FILE *stream, Value value))
{
    FILE *stream = send_stream();
    if (!stream || count < 0 || (count > 0 && !values))
        return protocol_error();

    bool written = write_integral(stream, count);
    for (int index = 0; written && index < count; ++index)
        written = write(stream, values[index]);
    return finish_send(written);
}

template <typename Value>
int receive_numbers(Value **values, int *count,
                    bool (*read)(FILE *stream, Value &value))
{
    *values = nullptr;
    *count = 0;
    FILE *stream = receive_stream();
    int length;
    if (!stream || !read_integral(stream, length) || length < 0)
        return protocol_error();
    if (!length)
        return DB_OK;

    Value *array = static_cast<Value *>(db_calloc(length, sizeof(Value)));
    if (!array)
        return DB_MEMORY_ERR;
    for (int index = 0; index < length; ++index)
    {
        if (!read(stream, array[index]))
        {
            std::free(array);
            return protocol_error();
        }
    }
    *values = array;
    *count = length;
    return DB_OK;
}
}

#endif
