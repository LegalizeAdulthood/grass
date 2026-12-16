#include <cstdint>
#include <limits>
#include <vector>
#include "gis.h"
#include "rast.h"

static FILE *open_rasterfile(const char *name, int *nrows, int *ncols, int *depth);
static int read_header(FILE *input, int *nrows, int *ncols, int *depth);
static int rasttocell(FILE *input, int cell_fd, int nrows, int ncols, int depth);

static bool verbose;
static bool adjust;

#define CUR_MAX_CLR 256
static bool cats_used[CUR_MAX_CLR]; /* dpg*/
static unsigned char red[CUR_MAX_CLR], grn[CUR_MAX_CLR], blu[CUR_MAX_CLR];
static uint32_t palette_size;

int main (int argc, char *argv[])
{
    CELL cat;
    struct Cell_head window;
    struct Colors colors;
    int nrows, ncols, depth;
    FILE *source;
    int fd2;
	struct GModule *module;
    struct Option *input, *output;
    struct Flag *quiet, *noadjust;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Converts a SUN raster file to a GRASS raster file.";

    input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->description = "Sun rasterfile to input";
    input->required = YES;

    output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->description = "GRASS raster map to be created";
    output->required = YES;
    output->gisprompt = "any,cell,raster";

    noadjust = G_define_flag();
    noadjust->key = 'a';
    noadjust->description = "Read unpadded input rows";

    quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "Run quietly";

    if (G_parser(argc,argv))
	return 1;

    if (G_get_window(&window) < 0)
        G_fatal_error("Unable to read the current region");

    verbose = !quiet->answer;
    adjust  = !noadjust->answer;

    source = open_rasterfile (input->answer, &nrows, &ncols, &depth);
    window.north = -0.5;
    window.south = -(nrows+0.5);
    window.west = 0.5;
    window.east = ncols + 0.5;
    window.ns_res = window.ew_res = 1.0;
    if (G_set_window(&window) < 0)
        G_fatal_error("Unable to set raster dimensions");

    fd2 = G_open_cell_new(output->answer);
    if (fd2 < 0)
        G_fatal_error("Unable to create <%s>", output->answer);

    if (rasttocell(source, fd2, nrows, ncols, depth) < 0) {
        G_unopen_cell(fd2);
        G_fatal_error("Error reading <%s> or writing <%s>", input->answer,
                      output->answer);
    }
    fclose(source);
    if (G_close_cell(fd2) < 0)
        G_fatal_error("Unable to close <%s>", output->answer);

    G_init_colors (&colors);
    for (cat = 0; cat < CUR_MAX_CLR; cat++)
      if (cats_used[cat])
	G_set_color (cat, (int)red[cat], (int)grn[cat], (int)blu[cat], &colors);

    if (G_write_colors(output->answer, G_mapset(), &colors) < 0)
        G_fatal_error("Unable to write raster palette");
    G_free_colors(&colors);
    return 0;
}

static FILE *open_rasterfile(const char *name, int *nrows, int *ncols, int *depth)
{
    FILE *input = fopen(name, "rb");
    if (!input)
        G_fatal_error("Unable to open <%s>", name);

    const int status = read_header(input, nrows, ncols, depth);
    if (status == 1)
        return input;

    fclose(input);
    if (status < 0)
        G_fatal_error("<%s> is not a valid Sun rasterfile", name);

    G_fatal_error("<%s> uses an unsupported Sun rasterfile format", name);
    return nullptr;
}

static bool read_integer(FILE *input, uint32_t &value)
{
    /* Arrange the bytes in the correct order. Sun rasterfiles use big-endian
       32-bit integers regardless of the host integer representation. */
    unsigned char bytes[4];
    if (fread(bytes, 1, sizeof(bytes), input) != sizeof(bytes))
        return false;
    value = (static_cast<uint32_t>(bytes[0]) << 24) |
            (static_cast<uint32_t>(bytes[1]) << 16) |
            (static_cast<uint32_t>(bytes[2]) << 8) | bytes[3];

#ifdef DEBUG
    fprintf(stderr, "read_int: %02x|%02x|%02x|%02x, converted to %lx\n",
            bytes[0], bytes[1], bytes[2], bytes[3],
            static_cast<unsigned long>(value));
#endif /* DEBUG */
    return true;
}

static int read_header(FILE *input, int *nrows, int *ncols, int *depth)
{
    uint32_t magic, width, height, bits, length, type, colormap, map_length;
    if (!read_integer(input, magic) || magic != RAS_MAGIC ||
        !read_integer(input, width) || !read_integer(input, height) ||
        !read_integer(input, bits) || !read_integer(input, length) ||
        !read_integer(input, type) || !read_integer(input, colormap) ||
        !read_integer(input, map_length))
        return -1;
    /* The data length is derived from the dimensions and row padding. */
    if (!width || !height || width > std::numeric_limits<int>::max() ||
        height > std::numeric_limits<int>::max())
        return -1;
    if ((bits != 8 && bits != 1) || type != RT_STANDARD ||
        (bits == 8 && colormap != RMT_EQUAL_RGB) ||
        (colormap != RMT_EQUAL_RGB && colormap != RMT_NONE))
        return 0; /* can't do this format */

    *ncols = static_cast<int>(width);
    *nrows = static_cast<int>(height);
    *depth = static_cast<int>(bits);
    if (bits == 1) {
        red[0] = grn[0] = blu[0] = 255;
        red[1] = grn[1] = blu[1] = 0;
        palette_size = 2;
    }
    if (colormap == RMT_EQUAL_RGB) {
        if (map_length % 3)
            return 0;
        palette_size = map_length / 3;
        if (palette_size == 0 || palette_size > CUR_MAX_CLR)
            return 0;
        if (fread(red, 1, palette_size, input) != palette_size ||
            fread(grn, 1, palette_size, input) != palette_size ||
            fread(blu, 1, palette_size, input) != palette_size)
            return -1;
    }
    else if (map_length != 0)
        return -1;

    if (verbose)
        fprintf(stderr, "rasterfile is %d rows by %d columns\n", *nrows, *ncols);
    return 1;
}

static int rasttocell(FILE *input, int cell_fd, int nrows, int ncols, int depth)
{
    const size_t width = static_cast<size_t>(ncols);
    const size_t bytes = depth == 8 ? width : (width + 7) / 8;
    /* Sun raster rows are padded to a multiple of 16 bits. */
    const size_t row_bytes = bytes + (adjust ? bytes % 2 : 0);
    std::vector<unsigned char> raster(row_bytes);
    std::vector<CELL> cells(width);

    if (verbose)
        fprintf(stderr, "complete ... ");
    for (int row = 0; row < nrows; ++row) {
        if (verbose)
            G_percent(row, nrows, 2);
        if (fread(raster.data(), 1, row_bytes, input) != row_bytes)
            return -1;

        for (int col = 0; col < ncols; ++col) {
            const unsigned char sample = depth == 8 ? raster[col] :
                (raster[col >> 3] & (0x80 >> (col & 7))) != 0;
            if (sample >= palette_size)
                return -1;
            cats_used[sample] = true;  /* mark cat as existing */
            cells[col] = sample;
        }
        if (G_put_c_raster_row(cell_fd, cells.data()) < 0)
            return -1;
    }
    if (verbose)
        G_percent(nrows, nrows, 2);
    return 1;
}
