/*
 * $Id$
 *
 ****************************************************************************
 * 	               -- GRASS Development Team --
 *
 * MODULE: 	GRASS gis library
 * FILENAME:	flate.c
 * AUTHOR(S):	Eric G. Miller <egm2@jps.net>
 * PURPOSE: 	To provide an interface to libz for compressing and
 *              decompressing data using DEFLATE.  It's primary use is in
 *              the storage and reading of GRASS floating point rasters.
 *              It replaces the patented LZW compression interface.
 *
 * ALGORITHM:   http://www.gzip.org/zlib/feldspar.html
 * DATE CREATED: Nov 19 2000
 * COPYRIGHT:  	(C) 2000 by the GRASS Development Team
 *
 *   	    	This program is free software under the GNU General Public
 *   	    	License (version 2 or greater). Read the file COPYING that
 *   	    	comes with GRASS for details.
 *
 *****************************************************************************/

/********************************************************************
 * int                                                              *
 * G_zlib_read (fd, rbytes, dst, nbytes)                            *
 *     int fd, rbytes, nbytes;                                      *
 *     unsigned char *dst;                                          *
 * ---------------------------------------------------------------- *
 * This is the basic function for reading a compressed chunk of a   *
 * data file.  The file descriptor should be in the proper location *
 * and the 'dst' array should have enough space for the data.       *
 * 'nbytes' is the size of 'dst'.  The 'rbytes' parameter is the    *
 * number of bytes to read (knowable from the offsets index). For   *
 * best results, 'nbytes' should be the exact amount of space       *
 * needed for the expansion.  Too large a value of nbytes may cause *
 * more data to be expanded than is desired.                        *
 * Returns: The number of bytes decompressed into dst, or an error. *
 *                                                                  *
 * Errors include:                                                  *
 *        -1  -- Error Reading or Decompressing data.               *
 *        -2  -- Not enough space in dst.  You must make dst larger *
 *               and then call the function again (remembering to   *
 *               reset the file descriptor to it's proper location. *
 *                                                                  *
 * ================================================================ *
 * int                                                              *
 * G_zlib_write (fd, src, nbytes)                                   *
 *     int fd, nbytes;                                              *
 *     unsigned char *src;                                          *
 * ---------------------------------------------------------------- *
 * This is the basic function for writing and compressing a data    *
 * chunk to a file.  The file descriptor should be in the correct   *
 * location prior to this call. The function will compress 'nbytes' *
 * of 'src' and write it to the file 'fd'.  Returns the number of   *
 * bytes written or an error code:                                  *
 *                                                                  *
 * Errors include:                                                  *
 *        -1 -- Compression Failed.                                 *
 *        -2 -- Unable to write to file.                            *
 *                                                                  *
 * ================================================================ *
 * int                                                              *
 * G_zlib_write_noCompress (fd, src, nbytes)                        *
 *     int fd, nbytes;                                              *
 *     unsigned char *src;                                          *
 * ---------------------------------------------------------------- *
 * Works similar to G_zlib_write() except no attempt at compression *
 * is made.  This is quicker, but may result in larger files.       *
 * Returns the number of bytes written, or -1 for an error. It will *
 * return an error if it fails to write nbytes. Otherwise, the      *
 * return value will always be nbytes + 1 (for compression flag).   *
 *                                                                  *
 * ================================================================ *
 * int                                                              *
 * G_zlib_compress (src, srz_sz, dst, dst_sz)                       *
 *     int src_sz, dst_sz;                                          *
 *     unsigned char *src, *dst;                                    *
 * ---------------------------------------------------------------- *
 * This function is a wrapper around the zlib deflate() function.   *
 * It uses an all or nothing call to deflate().  If you need a      *
 * continuous compression scheme, you'll have to code your own.     *
 * In order to do a single pass compression, the input src must be  *
 * copied to a buffer 1% + 12 bytes larger than the data.  This may *
 * cause performance degradation.                                   *
 *                                                                  *
 * The function either returns the number of bytes of compressed    *
 * data in dst, or an error code.                                   *
 *                                                                  *
 * Errors include:                                                  *
 *        -1 -- Compression failed.                                 *
 *        -2 -- dst is too small.                                   *
 *                                                                  *
 * ================================================================ *
 * int                                                              *
 * G_zlib_expand (src, src_sz, dst, dst_sz)                         *
 *     int src_sz, dst_sz;                                          *
 *     unsigned char *src, *dst;                                    *
 * ---------------------------------------------------------------- *
 * This function is a wrapper around the zlib inflate() function.   *
 * It uses a single pass call to inflate().  If you need a contin-  *
 * uous expansion scheme, you'll have to code your own.             *
 *                                                                  *
 * The function returns the number of bytes expanded into 'dst' or  *
 * and error code.                                                  *
 *                                                                  *
 * Errors include:                                                  *
 *        -1 -- Expansion failed.                                   *
 *                                                                  *
 ********************************************************************
 */

#include "config.h"
#include "gis.h"

#include <cerrno>
#include <cstring>
#include <limits>
#include <vector>
#include <zlib.h>

#ifdef HAVE_IO_H
#include <io.h>
#elif defined(HAVE_UNISTD_H)
#include <unistd.h>
#endif

static constexpr unsigned char uncompressed_row = '0';
static constexpr unsigned char compressed_row = '1';

static bool read_exact(int fd, unsigned char *buffer, int size)
{
    while (size > 0)
    {
#ifdef HAVE_IO_H
        const int count = _read(fd, buffer, size);
#else
        const int count = static_cast<int>(read(fd, buffer, size));
#endif
        if (count < 0 && errno == EINTR)
            continue;
        if (count <= 0)
            return false;
        buffer += count;
        size -= count;
    }
    return true;
}

static bool write_exact(int fd, const unsigned char *buffer, int size)
{
    while (size > 0)
    {
#ifdef HAVE_IO_H
        const int count = _write(fd, buffer, size);
#else
        const int count = static_cast<int>(write(fd, buffer, size));
#endif
        if (count < 0 && errno == EINTR)
            continue;
        if (count <= 0)
            return false;
        buffer += count;
        size -= count;
    }
    return true;
}

int G_zlib_read(int fd, int rbytes, unsigned char *dst, int nbytes)
{
    if (!dst || nbytes < 0)
        return -2;
    if (rbytes < 1)
        return -1;

    /* Read the row and check its compression flag. */
    std::vector<unsigned char> row(rbytes);
    if (!read_exact(fd, row.data(), rbytes))
        return -1;
    if (row[0] == uncompressed_row)
    {
        const int length = rbytes - 1;
        if (length > nbytes)
            return -2;
        std::memcpy(dst, row.data() + 1, length);
        return length;
    }
    if (row[0] != compressed_row)
        return -1; /* Not at the start of a row. */

    /* Expand the compressed data after the one-byte flag. */
    return G_zlib_expand(row.data() + 1, rbytes - 1, dst, nbytes);
}

int G_zlib_write(int fd, unsigned char *src, int nbytes)
{
    if (!src || nbytes < 0 || nbytes == std::numeric_limits<int>::max())
        return -1;

    /* Store a raw row if the compressed data would be larger. */
    std::vector<unsigned char> compressed(nbytes);
    const int length = G_zlib_compress(src, nbytes, compressed.data(), nbytes);
    const bool use_compressed = length > 0;
    const unsigned char flag = use_compressed ? compressed_row : uncompressed_row;
    if (!write_exact(fd, &flag, 1))
        return -1;

    const unsigned char *payload = use_compressed ? compressed.data() : src;
    const int size = use_compressed ? length : nbytes;
    return write_exact(fd, payload, size) ? size + 1 : -2;
}

int G_zlib_write_noCompress(int fd, unsigned char *src, int nbytes)
{
    if (!src || nbytes < 0 || nbytes == std::numeric_limits<int>::max())
        return -1;

    /* Write the uncompressed flag followed by the original data. */
    return write_exact(fd, &uncompressed_row, 1) && write_exact(fd, src, nbytes)
               ? nbytes + 1 : -1;
}

int G_zlib_compress(unsigned char *src, int src_sz, unsigned char *dst, int dst_sz)
{
    if (!src || !dst)
        return -1;
    if (src_sz <= 0 || dst_sz <= 0)
        return 0;

    /* Use zlib's default allocator and compression level. Keep the caller's
     * destination intact when there is not enough space for the result. */
    std::vector<unsigned char> compressed(dst_sz);
    uLongf length = dst_sz;
    const int status = compress2(compressed.data(), &length, src, src_sz,
                                 Z_DEFAULT_COMPRESSION);
    if (status != Z_OK)
        return status == Z_BUF_ERROR ? -2 : -1;
    std::memcpy(dst, compressed.data(), length);
    return static_cast<int>(length);
}

int G_zlib_expand(unsigned char *src, int src_sz, unsigned char *dst, int dst_sz)
{
    if (!src || !dst)
        return -2;
    if (src_sz <= 0 || dst_sz <= 0)
        return 0;

    /* Initialize zlib with its default memory handling and inflate once. */
    z_stream stream{};
    stream.avail_in = src_sz;
    stream.next_in = src;
    stream.avail_out = dst_sz;
    stream.next_out = dst;
    if (inflateInit(&stream) != Z_OK)
        return -1;

    const int status = inflate(&stream, Z_FINISH);
    const int length = dst_sz - static_cast<int>(stream.avail_out);
    inflateEnd(&stream);
    /* Legacy raster callers may request only a prefix of the expanded row. */
    if (status == Z_STREAM_END || status == Z_OK ||
        (status == Z_BUF_ERROR && length == dst_sz))
        return length;
    return -1;
}

/* vim: set softtabstop=4 shiftwidth=4 expandtab: */
