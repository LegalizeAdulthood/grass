#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "segment.h"
#include "segment_internal.h"

static int format_segment(int fd, int nrows, int ncols, int srows, int scols,
                          int len, bool fill);
static int write_int(int fd, int value);
static int zero_fill(int fd, std::int64_t nbytes);

/* fd must be open for write */

/*!
 * \brief format a segment file
 *
 * The segmentation routines require a disk file
 * to be used for paging segments in and out of memory. This routine formats the
 * file open for write on file descriptor <b>fd</b> for use as a segment file.
 * A segment file must be formatted before it can be processed by other segment
 * routines. The configuration parameters <b>nrows, ncols, srows, scols</b>,
 * and <b>len</b> are written to the beginning of the segment file which is
 * then filled with zeros.
 * The corresponding nonsegmented data matrix, which is to be transferred to the
 * segment file, is <b>nrows</b> by <b>ncols.</b> The segment file is to be
 * formed of segments which are <b>srows</b> by <b>scols.</b> The data items
 * have length <b>len</b> bytes. For example, if the <i>data type is int</i>,
 * \textbf{<i>len</i> }<i>is sizeof(int).</i>
 * Return codes are: 1 ok; else -1 could not seek or write <i>fd</i>, or -3
 * illegal configuration parameter(s).
 *
 *  \param fd
 *  \param nrows
 *  \param ncols
 *  \param srows
 *  \param scols
 *  \param len
 *  \return int
 */

int segment_format (int fd,int nrows,int ncols,int srows,int scols,int len)
{
    return format_segment(fd, nrows, ncols, srows, scols, len, true);
}

int segment_format_nofill (
	int fd,int nrows,int ncols,int srows,int scols,int len)
{
    return format_segment(fd, nrows, ncols, srows, scols, len, false);
}

static int format_segment(int fd, int nrows, int ncols, int srows, int scols,
                          int len, bool fill)
{
    /* calculate total number of segments */
    SegmentLayout layout;
    if (!segment_layout(nrows, ncols, srows, scols, len, layout))
    {
        G_warning("segement_format(fd,%d,%d,%d,%d,%d): illegal value(s)\n",
                  nrows, ncols, srows, scols, len);
        return -3;
    }

    if (!segment_set_binary(fd) || segment_file_seek(fd, 0, SEEK_SET) < 0)
    {
        G_warning("Segment_format: %s\n", strerror(errno));
        return -1;
    }

    if (!write_int(fd, nrows) || !write_int(fd, ncols) ||
        !write_int(fd, srows) || !write_int(fd, scols) || !write_int(fd, len))
        return -1;

    if (!fill)
        return 1;


/* fill segment file with zeros */
/* NOTE: this could be done faster using lseek() by seeking
 * ahead nbytes and then writing a single byte of 0,
 * provided lseek() on all version of UNIX will create a file
 * with holes that read as zeros.
 */
    return zero_fill(fd, layout.data_size);
}

static int write_int(int fd, int value)
{
    const int written = segment_write(fd, &value, sizeof value);
    if (written < 0)
        G_warning("%s\n", strerror(errno));
    return written == sizeof value;
}

static int zero_fill(int fd, std::int64_t nbytes)
{
    /* zero buf */
    const char buf[10240] = {};
    const int capacity = sizeof buf;

    while (nbytes > 0)
    {
        const int count = nbytes > capacity ? capacity : static_cast<int>(nbytes);
        if (segment_write(fd, buf, count) != count)
        {
            G_warning("%s\n", strerror(errno));
            return -1;
        }
        nbytes -= count;
    }
    return 1;
}
