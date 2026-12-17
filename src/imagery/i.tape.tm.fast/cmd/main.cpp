/************************************************/
/* NAME:    i.tape.tm.fast          */
/*                      */
/* FUNCTION:    extract a window out of a set   */
/*      of TM tape          */
/*                      */
/* USAGE:   i.tape.tm.fast          */
/*                      */
/* INPUT FILE:  tape files          */
/*                      */
/* OUTPUT FILE: raw band cell and support files */
/************************************************/
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <vector>

#include "fast_header.h"

namespace
{
using tm_fast::Header;

struct Tape
{
    int fd = -1;

    Tape() = default;
    Tape(const Tape &) = delete;
    Tape &operator=(const Tape &) = delete;

    ~Tape()
    {
        if (fd >= 0)
            I_tape_close(fd);
    }

    void open(const char *path)
    {
        if (fd >= 0)
            I_tape_close(fd);
        fd = I_tape_open(path);
        if (fd < 0)
            throw std::runtime_error("Cannot open TM tape input");
    }
};

struct Extent
{
    int first, last;
};

Extent window_extent(const char *option, int length)
{
    if (!option)
        return {1, length};
    Extent extent{};
    char extra;
    if (sscanf(option, "%d-%d %c", &extent.first, &extent.last, &extra) != 2 ||
        extent.first < 1 || extent.last < extent.first || extent.last > length)
        throw std::runtime_error("Requested extraction window is outside the TM image");
    return extent;
}

using Bands = std::array<bool, tm_fast::max_bands>;

bool pending(const Bands &bands)
{
    return std::any_of(bands.begin(), bands.end(), [](bool wanted) { return wanted; });
}

void skip(int fd, int records, int record_bytes)
{
    if (I_tape_skip_records(fd, records, record_bytes) < 0)
        throw std::runtime_error("Cannot skip TM image records");
}

void advance_file(int fd)
{
    if (I_tape_advance(fd, -1) < 0)
        throw std::runtime_error("Cannot advance to the next TM tape file");
}

void copy_raster(int tape, const Header &header, Extent rows, Extent columns,
                 int file, bool verbose)
{
    const int first_block = (rows.first - 1) / header.blocking;
    const int last_block = (rows.last - 1) / header.blocking;
    skip(tape, first_block, header.record_bytes);
    std::vector<unsigned char> record(header.record_bytes);
    std::vector<CELL> values(columns.last - columns.first + 1);
    const int height = rows.last - rows.first + 1;
    for (int block = first_block; block <= last_block; block++)
    {
        if (I_tape_read_record(tape, record.data(), header.record_bytes) != header.record_bytes)
            throw std::runtime_error("Truncated TM image record");
        const int first_line = block * header.blocking;
        const int first = std::max(rows.first - 1, first_line);
        const int last = std::min(rows.last, first_line + header.blocking);
        for (int index = first; index < last; index++)
        {
            const int sample = (index - first_line) * header.columns + columns.first - 1;
            std::copy_n(record.data() + sample, values.size(), values.data());
            if (G_put_raster_row(file, values.data(), CELL_TYPE) < 0)
                throw std::runtime_error("Cannot write a TM raster row");
            if (verbose)
                G_percent(index - rows.first + 1, height, 2);
        }
    }
    if (verbose)
        G_percent(height, height, 2);
}

void extract_volume(int fd, Header &header, Extent rows, Extent columns,
                    Bands &wanted, bool verbose)
{
    /* EROS fast-format TM stores consecutive band-sequential files. */
    const bool regular = I_tape_is_regular(fd);
    if (!regular)
        advance_file(fd);

    const int total_blocks = (header.rows - 1) / header.blocking + 1;
    const int consumed = (rows.last - 1) / header.blocking + 1;
    for (std::size_t index = 0; index < header.bands.size() && pending(wanted); index++)
    {
        const int band = header.bands[index];
        int remaining = total_blocks;
        if (wanted[band - 1])
        {
            const int file = I_open_band_new(band - 1);
            if (file < 0)
                throw std::runtime_error("Cannot open TM raster output");
            try
            {
                copy_raster(fd, header, rows, columns, file, verbose);
            }
            catch (...)
            {
                G_unopen_cell(file);
                throw;
            }
            if (I_close_band(file, &header.info, band - 1) < 0)
                throw std::runtime_error("Cannot finish the TM raster output");
            wanted[band - 1] = false;
            remaining -= consumed;
        }

        if (index + 1 < header.bands.size() && pending(wanted))
        {
            if (regular)
                skip(fd, remaining, header.record_bytes);
            else
                advance_file(fd);
        }
    }
}

void import_tm(const Option &input, const Option &title, const Option &row_window,
               const Option &column_window, Bands wanted, bool verbose)
{
    Tape tape;
    tape.open(input.answer);
    Header header = tm_fast::read_header(tape.fd);
    const Extent rows = window_extent(row_window.answer, header.rows);
    const Extent columns = window_extent(column_window.answer, header.columns);

    if (I_set_window(rows.first, rows.last, columns.first, columns.last) < 0)
        throw std::runtime_error("Cannot set the TM extraction window");

    const int original_rows = header.rows;
    const int original_columns = header.columns;
    while (true)
    {
        snprintf(header.info.title, sizeof(header.info.title), "%s", title.answer);
        extract_volume(tape.fd, header, rows, columns, wanted, verbose);
        if (!pending(wanted))
            return;
        if (header.volume >= header.volumes)
            throw std::runtime_error("The TM tape set is missing a requested band");

        const int next = header.volume + 1;
        char prompt[100];
        snprintf(prompt, sizeof(prompt), "Mount TM volume %d or enter its raw file name: ", next);
        char path[1024];
        const bool selected = I_ask(prompt, path, 1);
        tape.open(selected ? path : input.answer);
        header = tm_fast::read_header(tape.fd);
        if (header.volume != next || header.rows != original_rows || header.columns != original_columns)
            throw std::runtime_error("Unexpected TM fast-format tape volume");
    }
}
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Extracts Landsat TM bands from fast-format tape.";
    Option *input = G_define_option(), *group = G_define_option(), *bands = G_define_option();
    Option *row_window = G_define_option(), *column_window = G_define_option(), *title = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Tape device or raw TM fast-format file";
    group->key = "group";
    group->type = TYPE_STRING;
    group->required = YES;
    group->description = "Output imagery group";
    bands->key = "bands";
    bands->type = TYPE_INTEGER;
    bands->required = YES;
    bands->multiple = YES;
    bands->options = "1-7";
    bands->description = "Landsat band numbers to extract";
    row_window->key = "rows";
    row_window->type = TYPE_STRING;
    row_window->description = "Rows to extract, first-last (default is the full image)";
    column_window->key = "cols";
    column_window->type = TYPE_STRING;
    column_window->description = "Columns to extract, first-last (default is the full image)";
    char default_title[] = "TM Imagery File Extracted From Tape";
    title->key = "title";
    title->type = TYPE_STRING;
    title->description = "Title for the extracted imagery";
    title->answer = default_title;
    Flag *quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "Disable extraction progress";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    I_must_be_imagery_projection();
    G_want_histogram(1);
    if (G_legal_filename(group->answer) < 0 || strlen(group->answer) + 2 >= INAME_LEN)
        G_fatal_error("Invalid TM output group name");
    I_set_band_prefix(group->answer);

    Bands wanted{};
    for (char **answer = bands->answers; answer && *answer; answer++)
    {
        const int band = atoi(*answer);
        if (band < 1 || band > tm_fast::max_bands)
            G_fatal_error("Invalid TM band [%s]", *answer);
        wanted[band - 1] = true;
    }
    if (!pending(wanted))
        G_fatal_error("Select one or more TM bands to extract");

    try
    {
        import_tm(*input, *title, *row_window, *column_window, wanted, !quiet->answer);
        return EXIT_SUCCESS;
    }
    catch (const std::runtime_error &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
