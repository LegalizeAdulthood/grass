#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>

#include "gis_fd.h"
#include "rotate_elevation.h"

namespace
{
constexpr int block_size = 100;
}

void rotate_elevation(int input, int output, int rows, int columns, int cell_size, bool verbose)
{
    const std::int64_t cells = static_cast<std::int64_t>(rows) * columns;
    if (cells > std::numeric_limits<std::int64_t>::max() / cell_size)
        throw std::runtime_error("Elevation image is too large");
    const std::int64_t size = cells * cell_size;
    if (gis_fd_seek(input, 0, SEEK_END) < size)
        throw std::runtime_error("Input file is shorter than the specified elevation dimensions");

    /* Create the complete output file before writing the rotated blocks. */
    const char zero = 0;
    if (gis_fd_seek(output, size - 1, SEEK_SET) < 0 ||
        gis_fd_write(output, &zero, 1) != 1)
        throw std::runtime_error("Cannot size the rotated output file");

    std::vector<char> scanline(block_size * cell_size);
    std::vector<char> block(static_cast<std::size_t>(block_size) * block_size * cell_size);
    for (int row = 0; row < rows; )
    {
        const int height = std::min(block_size, rows - row);
        for (int col = 0; col < columns; )
        {
            const int width = std::min(block_size, columns - col);
            if (verbose)
                fprintf(stdout, "%d,%d\n", row + 1, col + 1);

            for (int r = 0; r < height; r++)
            {
                /* Read a source row and copy its cells to a column in the block. */
                const std::int64_t source = (static_cast<std::int64_t>(row + r) * columns + col) * cell_size;
                if (gis_fd_seek(input, source, SEEK_SET) < 0 ||
                    gis_fd_read(input, scanline.data(), width * cell_size) != width * cell_size)
                    throw std::runtime_error("Cannot read an elevation block");
                for (int c = 0; c < width; c++)
                {
                    const std::size_t destination =
                        static_cast<std::size_t>((width - 1 - c) * height + r) * cell_size;
                    memcpy(block.data() + destination, scanline.data() + c * cell_size, cell_size);
                }
            }

            /* Write the counterclockwise-rotated block at its new coordinates. */
            const int output_row = columns - col - width;
            for (int r = 0; r < width; r++)
            {
                const std::int64_t destination =
                    (static_cast<std::int64_t>(output_row + r) * rows + row) * cell_size;
                const std::size_t source = static_cast<std::size_t>(r) * height * cell_size;
                if (gis_fd_seek(output, destination, SEEK_SET) < 0 ||
                    gis_fd_write(output, block.data() + source, height * cell_size) != height * cell_size)
                    throw std::runtime_error("Cannot write a rotated elevation block");
            }
            col += width;
        }
        row += height;
    }
}
