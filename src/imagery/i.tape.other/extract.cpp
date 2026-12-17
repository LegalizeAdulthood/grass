#include <algorithm>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

#include "tape.h"

namespace
{
class TapeExtractor
{
public:
    explicit TapeExtractor(int tape)
        : tape_(tape), record_(tapebufsize), row_(G_window_cols()),
          stride_(tapebufsize / blocking_factor)
    {
        if (tapebufsize % blocking_factor != 0 || skipbytes >= stride_ ||
            lastcol > stride_ - skipbytes)
            throw std::runtime_error("The requested columns exceed the tape record layout");
        if (format == BSQ2 && bandsize < (lastrow - 1) / blocking_factor + 1)
            throw std::runtime_error("The requested rows exceed the tape band size");
    }

    void skip(std::int64_t records)
    {
        if (records > std::numeric_limits<int>::max() ||
            I_tape_skip_records(tape_, static_cast<int>(records), tapebufsize) < 0)
            throw std::runtime_error("Cannot skip tape records");
    }

    void next_file()
    {
        if (I_tape_advance(tape_, -1) < 0)
            throw std::runtime_error("Cannot skip a tape file");
    }

    void transfer(int output, int block)
    {
        const int received = I_tape_read_record(tape_, record_.data(), tapebufsize);
        if (received <= 0)
            throw std::runtime_error("Cannot read the expected tape record");
        if (output < 0)
            return;

        const int block_first = block * blocking_factor;
        const int first = std::max(firstrow - 1, block_first);
        const int last = static_cast<int>(
            std::min<std::int64_t>(lastrow, static_cast<std::int64_t>(block_first) + blocking_factor));
        for (int row = first; row < last; row++)
        {
            const int start = (row - block_first) * stride_ + skipbytes + firstcol - 1;
            if (received - start < static_cast<int>(row_.size()))
                throw std::runtime_error("The tape record is shorter than the requested window");
            const unsigned char *samples = record_.data() + start;
            std::copy_n(samples, row_.size(), row_.data());
            if (G_put_raster_row(output, row_.data(), CELL_TYPE) < 0)
                throw std::runtime_error("Cannot write a tape raster row");
        }
    }

private:
    int tape_;
    std::vector<unsigned char> record_;
    std::vector<CELL> row_;
    int stride_;
};

struct Outputs
{
    std::vector<int> codes;

    Outputs() : codes(nbands, -1) {}

    ~Outputs()
    {
        for (int code : codes)
            if (code >= 0)
                G_unopen_cell(code);
    }

    void open(int band)
    {
        if (wantband[band] && (codes[band] = I_open_band_new(band)) < 0)
            throw std::runtime_error("Cannot open output for the tape band");
    }

    void close()
    {
        for (int band = 0; band < nbands; band++)
        {
            if (codes[band] >= 0)
            {
                const int fd = codes[band];
                codes[band] = -1;
                if (I_close_band(fd, &tape_info, band) < 0)
                    throw std::runtime_error("Cannot finish the tape band raster");
            }
        }
    }
};
}

bool extract(int tape)
{
    try
    {
        TapeExtractor input(tape);
        Outputs outputs;
        const int first_block = (firstrow - 1) / blocking_factor;
        const int last_block = (lastrow - 1) / blocking_factor;
        int last_band = nbands - 1;
        while (!wantband[last_band])
            last_band--;

        for (int file = 0; file < skipfiles; file++)
            input.next_file();

        if (format == BIL)
        {
            /* Each group of records contains the next block from every band. */
            input.skip(skiprecords + static_cast<std::int64_t>(first_block) * nbands);
            for (int band = 0; band < nbands; band++)
                outputs.open(band);
            for (int block = first_block; block <= last_block; block++)
                for (int band = 0; band < nbands; band++)
                    input.transfer(outputs.codes[band], block);
        }
        else if (format == BSQ2)
        {
            /* Read each sequential band from the same file. */
            input.skip(skiprecords);
            for (int band = 0; band <= last_band; band++)
            {
                if (!wantband[band])
                {
                    input.skip(bandsize);
                    continue;
                }
                outputs.open(band);
                input.skip(first_block);
                for (int block = first_block; block <= last_block; block++)
                    input.transfer(outputs.codes[band], block);
                if (band != last_band)
                    input.skip(bandsize - last_block - 1);
            }
        }
        else
        {
            /* Read one complete band per tape file. */
            for (int band = 0; band <= last_band; band++)
            {
                if (wantband[band])
                {
                    outputs.open(band);
                    input.skip(skiprecords + static_cast<std::int64_t>(first_block));
                    for (int block = first_block; block <= last_block; block++)
                        input.transfer(outputs.codes[band], block);
                }
                if (band != last_band)
                    input.next_file();
            }
        }
        outputs.close();
        return true;
    }
    catch (const std::runtime_error &error)
    {
        G_warning("%s", error.what());
        return false;
    }
}
