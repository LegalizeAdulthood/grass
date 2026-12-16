#include "local_proto.h"

/* The legacy implementation also included sys/file.h on some systems. */

bool flip(std::istream &input, FILE *output, int rows, char *row_buffer,
          std::size_t row_size)
{
    const std::streamoff width = static_cast<std::streamoff>(row_size);

/*
    extract from input starting at rear, write to output beginning
    at front.
*/

    for (int row = rows; row > 0; --row)
    {
        /* The original lseek used L_SET to seek from the start of the file. */
        if (!input.seekg((row - 1) * width, std::ios::beg)
            || !input.read(row_buffer, width)
            || std::fwrite(row_buffer, 1, row_size, output) != row_size)
            return false;
    }

    return true;
}
