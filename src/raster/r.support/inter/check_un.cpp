#include <cinttypes>
#include <cstdlib>
#include "local_proto.h"

bool matches_size(const struct Cell_head &header, int bytes, std::int64_t size)
{
    if (header.rows <= 0 || header.cols <= 0 || bytes <= 0)
        return false;
    const std::int64_t cells = static_cast<std::int64_t>(header.rows) * header.cols;
    return size % bytes == 0 && size / bytes == cells;
}

int check_uncompressed(struct Cell_head *header, std::int64_t filesize,
                       RASTER_MAP_TYPE type)
{
    const int bytes = type == CELL_TYPE ? header->format : G_raster_size(type);
    if (matches_size(*header, bytes, filesize))
        return 1;

    const char *pager = std::getenv("GRASS_PAGER");
    FILE *output = pager && *pager ? G_popen(pager, "w") : nullptr;
    if (!output)
        output = stdout;
    fprintf(output,
            "The product of rows (%d), cols (%d) and bytes per cell (%d)\n"
            "does not equal the file size (%" PRId64 ")\n",
            header->rows, header->cols, bytes, filesize);
    fprintf(output, "The following combinations will produce the correct file size\n\n");
    if (type == CELL_TYPE && (bytes <= 0 || filesize % bytes != 0)) {
        for (int i = 1; i <= sizeof(CELL); ++i) {
            if (filesize % i)
                continue;
            fprintf(output, "%d byte%s per cell\n", i, i == 1 ? "" : "s");
            factors(output, filesize, i);
        }
    }
    else if (bytes > 0 && filesize % bytes == 0) {
        fprintf(output, "%d byte%s per cell\n", bytes, bytes == 1 ? "" : "s");
        factors(output, filesize, bytes);
    }
    if (output != stdout)
        G_pclose(output);
    return 0;
}
