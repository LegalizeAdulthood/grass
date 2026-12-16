#include "dlg_ascii.h"

#include <algorithm>

int dlg_read_ascii_indices(FILE *stream, int count, int *indices)
{
    int assigned = 0;
    while (assigned < count) {
        char record[128];
        int values[12];
        if (!fgets(record, sizeof(record), stream))
            return count - assigned;

        const int expected = std::min(count - assigned, 12);
        const int scanned = sscanf(
            record, "%6d%6d%6d%6d%6d%6d%6d%6d%6d%6d%6d%6d",
            values, values + 1, values + 2, values + 3,
            values + 4, values + 5, values + 6, values + 7,
            values + 8, values + 9, values + 10, values + 11);
        if (scanned != expected)
            return count - assigned;

        std::copy_n(values, expected, indices + assigned);
        assigned += expected;
    }
    return 0;
}

int dlg_write_ascii_index(FILE *stream, int value)
{
    return fprintf(stream, "%6d", value) < 0 ? -1 : 0;
}
