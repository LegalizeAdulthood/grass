/*
 * GRASS SGI image I/O. The image interface and format handling originate
 * in Paul Haeberli's 1984 SGI image library.
 */
#include "image.h"

#include <algorithm>
#include <array>
#include <climits>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <new>
#include <vector>

#include "config.h"
#ifdef HAVE_IO_H
#include <fcntl.h>
#include <io.h>
#endif

namespace {

constexpr std::uint32_t header_size = 512;
constexpr std::size_t image_name_size = 80;

struct ImageFile : IMAGE {
    explicit ImageFile(FILE *opened) : IMAGE{}, stream(opened, std::fclose) {}
    std::unique_ptr<FILE, decltype(&std::fclose)> stream;
    std::vector<std::uint32_t> starts;
    std::vector<std::uint32_t> sizes;
    std::vector<unsigned short> row;
    std::size_t next_row = 0;
    std::size_t in_row = 0;
};

void (*on_error)(char *message) = nullptr;

int failure(IMAGE *image, const char *message)
{
    if (image)
        image->flags |= _IOERR;
    if (on_error) {
        char report[256];
        std::snprintf(report, sizeof(report), "%s", message);
        on_error(report);
    }
    else
        std::fputs(message, stderr);
    return EOF;
}

std::uint32_t load_number(const unsigned char *bytes, unsigned int count, bool little)
{
    std::uint32_t result = 0;
    for (unsigned int index = 0; index < count; ++index)
        result = (result << 8) | bytes[little ? count - index - 1 : index];
    return result;
}

void store_number(unsigned char *bytes, unsigned int count, std::uint32_t value)
{
    for (unsigned int index = count; index > 0; --index) {
        bytes[index - 1] = static_cast<unsigned char>(value & 255U);
        value >>= 8;
    }
}

bool move_to(FILE *stream, std::uint64_t offset)
{
    return offset <= static_cast<unsigned long>(LONG_MAX) &&
           std::fseek(stream, static_cast<long>(offset), SEEK_SET) == 0;
}

std::size_t row_count(const IMAGE &image)
{
    return static_cast<std::size_t>(image.ysize) * image.zsize;
}

bool valid_layout(const IMAGE &image)
{
    return (ISRLE(image.type) || ISVERBATIM(image.type)) &&
           (BPP(image.type) == 1 || BPP(image.type) == 2) &&
           image.dim >= 1 && image.dim <= 3 && image.xsize > 0 &&
           image.ysize > 0 && image.zsize > 0;
}

/* An SGI header and its RLE tables have fixed on-disk field widths. */
bool read_header(ImageFile &image)
{
    std::array<unsigned char, header_size> header{};
    FILE *stream = image.stream.get();
    if (std::fread(header.data(), 1, header.size(), stream) != header.size())
        return false;

    image.dorev = load_number(header.data(), 2, false) != IMAGIC;
    const auto number = [&](unsigned int offset, unsigned int count) {
        return load_number(header.data() + offset, count, image.dorev != 0);
    };
    image.imagic = static_cast<unsigned short>(number(0, 2));
    image.type = static_cast<unsigned short>(number(2, 2));
    image.dim = static_cast<unsigned short>(number(4, 2));
    image.xsize = static_cast<unsigned short>(number(6, 2));
    image.ysize = static_cast<unsigned short>(number(8, 2));
    image.zsize = static_cast<unsigned short>(number(10, 2));
    image.min = number(12, 4);
    image.max = number(16, 4);
    image.wastebytes = number(20, 4);
    std::memcpy(image.name, header.data() + 24, image_name_size);
    image.colormap = number(104, 4);
    if (image.imagic != IMAGIC || !valid_layout(image))
        return false;

    if (std::fseek(stream, 0, SEEK_END) != 0)
        return false;
    const long length = std::ftell(stream);
    if (length < 0)
        return false;
    const std::size_t rows = row_count(image);
    const std::uint64_t start = header_size + 8ULL * rows;
    if (ISVERBATIM(image.type))
        return header_size + static_cast<std::uint64_t>(rows) * image.xsize *
               BPP(image.type) <= static_cast<unsigned long>(length);
    if (start > static_cast<unsigned long>(length) || !move_to(stream, header_size))
        return false;

    image.starts.resize(rows);
    image.sizes.resize(rows);
    std::array<unsigned char, 4> encoded{};
    for (std::vector<std::uint32_t> *table : {&image.starts, &image.sizes})
        for (std::uint32_t &value : *table) {
            if (std::fread(encoded.data(), 1, encoded.size(), stream) != encoded.size())
                return false;
            value = load_number(encoded.data(), 4, image.dorev != 0);
        }
    return true;
}

bool write_header(const ImageFile &image)
{
    std::array<unsigned char, header_size> header{};
    store_number(header.data(), 2, IMAGIC);
    store_number(header.data() + 2, 2, image.type);
    store_number(header.data() + 4, 2, image.dim);
    store_number(header.data() + 6, 2, image.xsize);
    store_number(header.data() + 8, 2, image.ysize);
    store_number(header.data() + 10, 2, image.zsize);
    store_number(header.data() + 12, 4, static_cast<std::uint32_t>(image.min));
    store_number(header.data() + 16, 4, static_cast<std::uint32_t>(image.max));
    store_number(header.data() + 20, 4, static_cast<std::uint32_t>(image.wastebytes));
    std::memcpy(header.data() + 24, image.name, image_name_size);
    store_number(header.data() + 104, 4, static_cast<std::uint32_t>(image.colormap));

    FILE *stream = image.stream.get();
    if (!move_to(stream, 0) || std::fwrite(header.data(), 1, header.size(), stream) != header.size())
        return false;
    std::array<unsigned char, 4> encoded{};
    for (const std::vector<std::uint32_t> *table : {&image.starts, &image.sizes})
        for (const std::uint32_t value : *table) {
            store_number(encoded.data(), 4, value);
            if (std::fwrite(encoded.data(), 1, encoded.size(), stream) != encoded.size())
                return false;
        }
    return true;
}

IMAGE *open_image(FILE *stream, const char *mode, va_list settings)
{
    if (!stream)
        return nullptr;
    std::unique_ptr<FILE, decltype(&std::fclose)> cleanup(stream, std::fclose);
    try {
        std::unique_ptr<ImageFile> checked(new ImageFile(cleanup.release()));
        ImageFile &image = *checked;
#ifdef HAVE_IO_H
        image.file = _fileno(stream);
#else
        image.file = fileno(stream);
#endif
        if (*mode == 'r') {
            image.flags = _IOREAD;
            if (!read_header(image)) {
                failure(nullptr, "Invalid SGI image header or row table\n");
                return nullptr;
            }
        }
        else {
            const unsigned int type = va_arg(settings, unsigned int);
            const unsigned int dim = va_arg(settings, unsigned int);
            const unsigned int width = va_arg(settings, unsigned int);
            const unsigned int height = dim > 1 ? va_arg(settings, unsigned int) : 1;
            const unsigned int depth = dim > 2 ? va_arg(settings, unsigned int) : 1;
            if (dim == 0 || dim > 3 || type > USHRT_MAX ||
                width > USHRT_MAX || height > USHRT_MAX || depth > USHRT_MAX)
                return nullptr;
            image.flags = _IOWRT;
            image.imagic = IMAGIC;
            image.type = static_cast<unsigned short>(type);
            image.dim = depth > 1 ? 3 : (height > 1 ? 2 : 1);
            image.xsize = static_cast<unsigned short>(width);
            image.ysize = static_cast<unsigned short>(height);
            image.zsize = static_cast<unsigned short>(depth);
            image.min = BPP(image.type) == 1 ? 255 : USHRT_MAX;
            isetname(&image, "no name");
            const std::uint64_t start = header_size + 8ULL * row_count(image);
            if (!valid_layout(image) ||
                (ISRLE(image.type) && start > std::numeric_limits<std::uint32_t>::max()))
                return nullptr;
            if (ISRLE(image.type)) {
                image.rleend = static_cast<unsigned long>(start);
                image.starts.resize(row_count(image));
                image.sizes.resize(row_count(image));
            }
        }
        return checked.release();
    }
    catch (const std::bad_alloc &) {
        failure(nullptr, "Cannot allocate SGI image buffers\n");
        return nullptr;
    }
}

const char *file_mode(const char *mode)
{
    if (!mode || std::strchr(mode, '+'))
        return nullptr;
    if (*mode == 'r')
        return "rb";
    if (*mode == 'w')
        return "wb";
    return nullptr;
}

int read_sample(FILE *stream, unsigned int bytes, bool little)
{
    unsigned char data[2];
    if (std::fread(data, 1, bytes, stream) != bytes)
        return EOF;
    return static_cast<int>(load_number(data, bytes, little));
}

bool write_sample(FILE *stream, unsigned int bytes, unsigned short value)
{
    unsigned char data[2];
    store_number(data, bytes, value);
    return std::fwrite(data, 1, bytes, stream) == bytes;
}

} // namespace

IMAGE *iopen(const char *path, const char *mode, ...)
{
    const char *binary = file_mode(mode);
    if (!path || !binary)
        return nullptr;
    va_list settings;
    va_start(settings, mode);
    IMAGE *image = open_image(std::fopen(path, binary), mode, settings);
    va_end(settings);
    return image;
}

IMAGE *fiopen(int descriptor, const char *mode, ...)
{
    const char *binary = file_mode(mode);
    if (!binary)
        return nullptr;
#ifdef HAVE_IO_H
#ifdef HAVE_SETMODE
    if (_setmode(descriptor, _O_BINARY) < 0)
        return nullptr;
#endif
    FILE *stream = _fdopen(descriptor, binary);
#else
    FILE *stream = fdopen(descriptor, binary);
#endif
    va_list settings;
    va_start(settings, mode);
    IMAGE *image = open_image(stream, mode, settings);
    va_end(settings);
    return image;
}

int isetname(IMAGE *image, const char *name)
{
    std::snprintf(image->name, sizeof(image->name), "%s", name);
    return 0;
}

int isetcolormap(IMAGE *image, int color_map)
{
    image->colormap = static_cast<unsigned long>(color_map);
    return 0;
}

void i_seterror(void (*handler)(char *message))
{
    on_error = handler;
}

unsigned short *ibufalloc(IMAGE *image)
{
    return static_cast<unsigned short *>(std::malloc(IBUFSIZE(image->xsize)));
}

int getrow(IMAGE *handle, unsigned short *pixels, unsigned int y, unsigned int z)
{
    if (!handle || !(handle->flags & _IOREAD) || !pixels ||
        y >= handle->ysize || z >= handle->zsize)
        return failure(handle, "Cannot read SGI image row\n");

    ImageFile &image = *static_cast<ImageFile *>(handle);
    FILE *stream = image.stream.get();
    const unsigned int bytes = BPP(image.type);
    const std::size_t row = static_cast<std::size_t>(z) * image.ysize + y;
    const std::uint64_t position = ISRLE(image.type) ? image.starts[row] :
        header_size + static_cast<std::uint64_t>(row) * image.xsize * bytes;
    if (!move_to(stream, position))
        return failure(handle, "Cannot seek to SGI image row\n");

    if (ISVERBATIM(image.type)) {
        for (unsigned int i = 0; i < image.xsize; ++i) {
            const int sample = read_sample(stream, bytes, image.dorev != 0);
            if (sample == EOF)
                return failure(handle, "Truncated SGI image row\n");
            pixels[i] = static_cast<unsigned short>(sample);
        }
        return image.xsize;
    }

    std::uint32_t remaining = image.sizes[row] / bytes;
    const auto next = [&]() {
        if (!remaining)
            return EOF;
        --remaining;
        return read_sample(stream, bytes, image.dorev != 0);
    };
    unsigned int written = 0;
    for (int tag = next(); tag != EOF; tag = next()) {
        const unsigned int count = static_cast<unsigned int>(tag) & 127U;
        if (count == 0 && written == image.xsize)
            return image.xsize;
        if (count == 0 || count > image.xsize - written)
            break;
        if (tag & 128) {
            for (unsigned int i = 0; i < count; ++i) {
                const int sample = next();
                if (sample == EOF)
                    return failure(handle, "Truncated SGI RLE packet\n");
                pixels[written++] = static_cast<unsigned short>(sample);
            }
        }
        else {
            const int sample = next();
            if (sample == EOF)
                break;
            std::fill_n(pixels + written, count, static_cast<unsigned short>(sample));
            written += count;
        }
    }
    return failure(handle, "Invalid SGI RLE row\n");
}

int putrow(IMAGE *handle, const unsigned short *pixels, unsigned int y, unsigned int z)
{
    if (!handle || !(handle->flags & _IOWRT) || !pixels ||
        y >= handle->ysize || z >= handle->zsize)
        return failure(handle, "Cannot write SGI image row\n");

    ImageFile &image = *static_cast<ImageFile *>(handle);
    FILE *stream = image.stream.get();
    const unsigned int bytes = BPP(image.type);
    const std::size_t row = static_cast<std::size_t>(z) * image.ysize + y;
    const bool compressed = ISRLE(image.type);
    const std::uint64_t position = compressed ? image.rleend :
        header_size + static_cast<std::uint64_t>(row) * image.xsize * bytes;
    const std::uint32_t row_bytes = bytes *
        (image.xsize + (compressed ? (image.xsize + 126U) / 127U + 1U : 0U));
    if (position + row_bytes > std::numeric_limits<std::uint32_t>::max() ||
        !move_to(stream, position))
        return failure(handle, "Cannot seek to SGI image row\n");

    // SGI RLE rows can contain literal packets of up to 127 samples.
    for (unsigned int i = 0; i < image.xsize; ++i) {
        if (compressed && i % 127U == 0) {
            const unsigned int count = std::min(127U, image.xsize - i);
            if (!write_sample(stream, bytes, static_cast<unsigned short>(128U | count)))
                return failure(handle, "Cannot write SGI RLE packet\n");
        }
        const unsigned short sample = bytes == 1 ?
            static_cast<unsigned short>(pixels[i] & 255U) : pixels[i];
        if (!write_sample(stream, bytes, sample))
            return failure(handle, "Cannot write SGI image row\n");
        image.min = std::min(image.min, static_cast<unsigned long>(sample));
        image.max = std::max(image.max, static_cast<unsigned long>(sample));
    }
    if (compressed) {
        if (!write_sample(stream, bytes, 0))
            return failure(handle, "Cannot terminate SGI RLE row\n");
        image.wastebytes += image.sizes[row];
        image.starts[row] = static_cast<std::uint32_t>(position);
        image.sizes[row] = row_bytes;
        image.rleend += row_bytes;
    }
    return image.xsize;
}

int getpix(IMAGE *handle)
{
    if (!handle || !(handle->flags & _IOREAD))
        return EOF;
    ImageFile &image = *static_cast<ImageFile *>(handle);
    if (image.next_row == row_count(image)) {
        image.flags |= _IOEOF;
        return EOF;
    }
    try {
        if (image.in_row == 0) {
            image.row.resize(image.xsize);
            if (getrow(handle, image.row.data(), image.next_row % image.ysize,
                       image.next_row / image.ysize) == EOF)
                return EOF;
        }
        const int sample = image.row[image.in_row++];
        if (image.in_row == image.xsize) {
            image.in_row = 0;
            ++image.next_row;
        }
        return sample;
    }
    catch (const std::bad_alloc &) {
        return failure(handle, "Cannot allocate SGI row buffer\n");
    }
}

int putpix(IMAGE *handle, unsigned long pixel)
{
    if (!handle || !(handle->flags & _IOWRT))
        return EOF;
    ImageFile &image = *static_cast<ImageFile *>(handle);
    if (image.next_row == row_count(image))
        return failure(handle, "SGI image contains too many pixels\n");
    try {
        image.row.resize(image.xsize);
        const unsigned short sample = static_cast<unsigned short>(pixel);
        image.row[image.in_row++] = sample;
        if (image.in_row == image.xsize) {
            image.in_row = 0;
            const std::size_t row = image.next_row++;
            if (putrow(handle, image.row.data(), row % image.ysize, row / image.ysize) == EOF)
                return EOF;
        }
        return sample;
    }
    catch (const std::bad_alloc &) {
        return failure(handle, "Cannot allocate SGI row buffer\n");
    }
}

int iflush(IMAGE *handle)
{
    if (!handle || !(handle->flags & _IOWRT))
        return EOF;
    ImageFile &image = *static_cast<ImageFile *>(handle);
    if (image.in_row) {
        // Sequential output flushes a partially filled row as zero-padded.
        std::fill(image.row.begin() + image.in_row, image.row.end(), 0);
        image.in_row = 0;
        const std::size_t row = image.next_row++;
        if (putrow(handle, image.row.data(), row % image.ysize, row / image.ysize) == EOF)
            return EOF;
    }
    return std::fflush(image.stream.get());
}

int iclose(IMAGE *handle)
{
    if (!handle)
        return EOF;
    const std::unique_ptr<ImageFile> image(static_cast<ImageFile *>(handle));
    if ((image->flags & _IOWRT) &&
        (iflush(handle) == EOF || !write_header(*image)))
        return failure(handle, "Cannot finalize SGI image header\n");
    return std::fclose(image->stream.release());
}
