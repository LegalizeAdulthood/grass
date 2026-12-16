#include <charconv>
#include "local_proto.h"

bool scan_int(const std::string &value, int &number)
{
    const char *begin = value.data();
    const char *end = begin + value.size();
    if (begin != end && *begin == '+')
        ++begin;
    const std::from_chars_result result = std::from_chars(begin, end, number);
    return result.ec == std::errc() && result.ptr == end;
}
