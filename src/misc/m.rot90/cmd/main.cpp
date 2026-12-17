#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <vector>

#include "gis.h"
#include "gis_fd.h"
#include "rotate_elevation.h"

namespace
{
constexpr int block_size = 100;

struct Input
{
    int fd;
    ~Input() { if (fd >= 0) gis_fd_close(fd); }
};

struct Output
{
    const char *path;
    int fd;
    bool completed = false;

    ~Output()
    {
        if (fd >= 0)
        {
            gis_fd_close(fd);
            if (!completed)
                std::remove(path);
        }
    }

    void finish()
    {
        const int status = gis_fd_close(fd);
        fd = -1;
        if (status != 0)
        {
            std::remove(path);
            throw std::runtime_error("Cannot finish the rotated file");
        }
        completed = true;
    }
};

int size_option(Option *option, int maximum)
{
    const long value = std::strtol(option->answer, nullptr, 10);
    if (value < 1 || value > maximum)
        G_fatal_error("Invalid %s", option->key);
    return static_cast<int>(value);
}


}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Rotates raw elevation data counterclockwise.";
    Option *input = G_define_option(), *output = G_define_option();
    Option *rows = G_define_option(), *columns = G_define_option(), *bytes = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "File to be rotated";
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->description = "New output file";
    rows->key = "rows";
    rows->description = "Number of rows in the input file";
    columns->key = "cols";
    columns->description = "Number of columns in the input file";
    bytes->key = "bpc";
    bytes->description = "Number of bytes per elevation cell";
    for (Option *option : {rows, columns, bytes})
    {
        option->type = TYPE_INTEGER;
        option->required = YES;
    }
    Flag *quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "Suppress block progress output";
    if (G_parser(argc, argv))
        return EXIT_FAILURE;

    const int height = size_option(rows, std::numeric_limits<int>::max());
    const int width = size_option(columns, std::numeric_limits<int>::max());
    const int cell_size = size_option(bytes, std::numeric_limits<int>::max() / block_size);
    Input source{gis_fd_open(input->answer, O_RDONLY)};
    if (source.fd < 0)
        G_fatal_error("Cannot open elevation input [%s]", input->answer);
    Output destination{output->answer, gis_fd_open(output->answer, O_CREAT | O_EXCL | O_WRONLY)};
    if (destination.fd < 0)
        G_fatal_error("Cannot create new elevation output [%s]", output->answer);
    try
    {
        rotate_elevation(source.fd, destination.fd, height, width, cell_size, !quiet->answer);
        destination.finish();
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
