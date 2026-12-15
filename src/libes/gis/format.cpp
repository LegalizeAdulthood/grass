#include <gis/implementation.h>
#include <gis/gis_fd.h>
#include "gis.h"
#include "glocale.h"
#include <gis/raster_state.h>

#include <limits>
#include <vector>

/*!

 <h3>GRASS Raster Format</h3>

 Small example to illustrate the raster format:

 A file may contain the following 3x3 floating point matrix:
 \verbatim
   10.000 20.000 30.000
   20.000 40.000 50.000
   30.000 50.000 60.000
 \endverbatim

 The header is a single byte, equal to sizeof(off_t) (typically 4 on a
 32-bit platform, 8 on a 64-bit platform). Then, NROWS+1 offsets are
 written as off_t's (i.e. 4 or 8 bytes, depending upon platform) in
 big-endian (Motorola) byte order.
 <P>
 Thus, above example is actually interpreted as:
 \verbatim
   4               sizeof(off_t)
   0 0 0 17        offset of row 0
   0 0 0 36        offset of row 1
   0 0 0 55        offset of row 2
   0 0 0 74        offset of end of data
 \endverbatim

 See G_write_row_ptrs() below for the code which writes this data.
 However, note that the row offsets are initially zero;
 they get overwritten later (if you are writing compressed data,
 you don't know how much space it will require until you've compressed
 it).

 As for the format of the actual row data, see put_fp_data() in
 src/libes/gis/put_row.cpp and RFC 1014 (the XDR specification):
 http://www.faqs.org/rfcs/rfc1014.html

*/

/**********************************************************************
 *
 *   G_check_format(int fd)
 *
 *   Check to see if map with file descriptor "fd" is in compressed
 *   format.   If it is, the offset table at the beginning of the
 *   file (which gives seek addresses into the file where code for
 *   each row is found) is read into the File Control Buffer (FCB).
 *   The compressed flag in the FCB is appropriately set.
 *
 *   returns:    1 if row pointers were read successfully, -1 otherwise
 **********************************************************************/

int G_check_format(int fd)
{
    struct fileinfo *fcb = &gis_raster_state.fileinfo[fd];
    unsigned char compress[4];

    /*
     * Check to see if the file is in compress mode
     * 4 possibilites
     *   compressed flag in cellhd is negative (meaning pre 3.0 cell file)
     *       compression flag is first 3 bytes of cell file
     *   compression flag is 0 - not compressed
     *   compression flag is 1 - compressed using RLE (int) or zlib (FP)
     *   compression flag is 2 - compressed using zlib
     */

    if (fcb->cellhd.compressed < 0)
    {
	if (gis_fd_read(fd,compress,3) != 3
	    || compress[0] != 251
	    || compress[1] != 255
	    || compress[2] != 251)
	    fcb->cellhd.compressed = 0;
    }

    if (!fcb->cellhd.compressed)
	return fd;

    /* allocate space to hold the row address array */
    if (fcb->cellhd.rows < 0 || fcb->cellhd.rows >= std::numeric_limits<int>::max() / 8)
        return -1;
    fcb->row_ptr = static_cast<std::int64_t *>(G_calloc(fcb->cellhd.rows + 1, sizeof(std::int64_t)));

    /* read the row address array */
    if (G_read_row_ptrs(fd) == 1)
        return 1;
    G_free(fcb->row_ptr);
    fcb->row_ptr = nullptr;
    return -1;
}

static bool read_offsets(int fd, struct fileinfo &file)
{
    const int count = file.cellhd.rows + 1;
    if (count <= 0 || count > std::numeric_limits<int>::max() / 8 || !file.row_ptr)
        return false;

    /* Pre-3.0 row addresses are a machine-dependent array of native off_t. */
    if (file.cellhd.compressed < 0)
    {
        std::vector<off_t> addresses(count);
        const int size = count * static_cast<int>(sizeof(off_t));
        if (gis_fd_read(fd, addresses.data(), size) != size)
            return false;
        for (int i = 0; i < count; ++i)
            file.row_ptr[i] = addresses[i];
        return true;
    }

    /* GRASS 3.0 stores offsets in big-endian order regardless of the
     * machine's own off_t representation. */
    unsigned char width;
    if (gis_fd_read(fd, &width, 1) != 1 || width == 0 ||
        count > std::numeric_limits<int>::max() / width)
        return false;

    const int size = count * width;
    std::vector<unsigned char> bytes(size);
    if (gis_fd_read(fd, bytes.data(), size) != size)
        return false;

    const std::uint64_t limit = std::numeric_limits<std::int64_t>::max();
    const unsigned char *byte = bytes.data();
    for (int row = 0; row < count; ++row)
    {
        std::uint64_t address = 0;
        for (int i = 0; i < width; ++i)
        {
            if (address > (limit - *byte) / 256)
                return false;
            address = address * 256 + *byte++;
        }
        file.row_ptr[row] = static_cast<std::int64_t>(address);
    }
    return true;
}

int G_read_row_ptrs(int fd)
{
    struct fileinfo &file = gis_raster_state.fileinfo[fd];
    if (read_offsets(fd, file))
        return 1;
    G_warning(_("Fail of initial read of compressed file [%s in %s]"),
              file.name, file.mapset);
    return -1;
}

int G_write_row_ptrs(int fd)
{
    const struct fileinfo &file = gis_raster_state.fileinfo[fd];
    const int count = file.cellhd.rows + 1;
    if (count <= 0 || !file.row_ptr || count > (std::numeric_limits<int>::max() - 1) / 8)
        return 0;

    const int width = file.row_address_width ? file.row_address_width :
        (file.row_ptr[count - 1] <= 0xffffffffLL ? 4 : 8);
    const int size = count * width + 1;
    std::vector<unsigned char> bytes(size);
    bytes[0] = static_cast<unsigned char>(width);
    unsigned char *output = bytes.data() + 1;
    for (int row = 0; row < count; ++row, output += width)
    {
        if (file.row_ptr[row] < 0 || (width == 4 && file.row_ptr[row] > 0xffffffffLL))
            return 0;
        std::uint64_t address = file.row_ptr[row];
        for (int i = width - 1; i >= 0; --i)
        {
            output[i] = static_cast<unsigned char>(address);
            address >>= 8;
        }
    }
    return gis_fd_seek(fd, 0, SEEK_SET) == 0 &&
           gis_fd_write(fd, bytes.data(), size) == size;
}
