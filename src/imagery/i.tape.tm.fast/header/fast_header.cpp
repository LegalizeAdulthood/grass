#include "fast_header.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace tm_fast
{
namespace
{
std::string item(const HeaderRecord &record, int first, int last)
{
    return std::string(record.data() + first - 1, static_cast<std::size_t>(last - first + 1));
}

int decimal(const HeaderRecord &record, int first, int last, bool required = true)
{
    const std::string field = item(record, first, last);
    int number = 0;
    bool present = false;
    for (char character : field)
    {
        if (character == ' ')
            continue;
        if (character < '0' || character > '9')
            throw std::runtime_error("Invalid numeric field in TM fast-format header");
        number = number * 10 + character - '0';
        present = true;
    }
    if (!present && required)
        throw std::runtime_error("Missing numeric field in TM fast-format header");
    return number;
}

void save_text(char (&destination)[75], const std::string &text)
{
    snprintf(destination, sizeof(destination), "%s", text.c_str());
}

void history(Header &header, const HeaderRecord &record, bool revision_b)
{
    /* EOSAT version A covers March 1990 through October 1991.
       Version B uses wider scene, product, and dimension fields. */
    const int width_start = revision_b ? 1086 : 1087;
    const int height_start = revision_b ? 1108 : 1109;
    Tape_Info &info = header.info;

    /* Scene and product identification. */
    save_text(info.id[0], "TM. Scene Id: " + item(record, revision_b ? 10 : 11, 20) +
              "; LANDSAT " + item(record, 76, 76) +
              "; PROD TYPE: " + item(record, 109, revision_b ? 122 : 121));

    /* Product size, acquisition date, resampling, and projection. */
    const std::string product = revision_b ? "PROD SIZE: " + item(record, 138, 147) + "; " : "";
    save_text(info.id[1], product + "ACQ DATE: " + item(record, 55, 58) + "-" +
              item(record, 59, 60) + "-" + item(record, 61, 62) +
              "; RESAMPLING: " + item(record, 279, 280) + "; PROJ: " + item(record, 514, 517));

    save_text(info.desc[0], "Earth Ellipsoid: " + item(record, 973, 992) +
              "; WRS: Path " + item(record, 27, 29) + ", Row " + item(record, 31, 33));
    save_text(info.desc[1], "Sun Elevation: " + item(record, 1427, 1428) +
              "; Sun Azimuth: " + item(record, 1443, 1445) +
              "; Pixels/Line: " + item(record, width_start, 1090) +
              "; Image Lines: " + item(record, height_start, 1112));
    save_text(info.desc[2], "Bands Present: " + item(record, 1361, 1367) +
              "; Record Length: " + item(record, 1406, 1410) +
              "; Blocking Factor: " + item(record, 1386, 1389));
}
}

Header decode_header(const HeaderRecord &record)
{
    const std::string version = item(record, 1, 2);
    const bool revision_b = version == "PR";
    if (!revision_b && version != "SC")
        throw std::runtime_error("Unsupported TM fast-format header revision");
    Header header;
    header.columns = decimal(record, revision_b ? 1086 : 1087, 1090);
    header.rows = decimal(record, revision_b ? 1108 : 1109, 1112);
    if (revision_b)
        header.volume = std::max(1, decimal(record, 439, 439, false));
    header.volumes = std::max(1, decimal(record, 441, 441, false));
    header.record_bytes = decimal(record, 1406, 1410);
    header.blocking = decimal(record, 1386, 1389);
    for (int position = 1361; position < 1361 + max_bands; position++)
    {
        const int band = decimal(record, position, position, false);
        if (band == 0)
            continue;
        if (band > max_bands || std::find(header.bands.begin(), header.bands.end(), band) != header.bands.end())
            throw std::runtime_error("Invalid TM fast-format band order");
        header.bands.push_back(band);
    }
    if (header.columns < 1 || header.rows < 1 || header.blocking < 1 ||
        header.record_bytes < static_cast<std::int64_t>(header.columns) * header.blocking ||
        header.bands.empty())
        throw std::runtime_error("Invalid TM fast-format raster geometry");
    history(header, record, revision_b);
    return header;
}

Header read_header(int tape)
{
    HeaderRecord record;
    if (I_tape_read_record(tape, record.data(), record.size()) != static_cast<int>(record.size()))
        throw std::runtime_error("Cannot read TM fast-format header");
    return decode_header(record);
}
}
