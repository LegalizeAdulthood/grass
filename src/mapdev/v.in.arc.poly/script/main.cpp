#include "gis.h"
#include "run_command.h"

#include <cstdlib>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct PolygonFiles {
    explicit PolygonFiles(const std::string &prefix)
        : base(prefix), lines(base + ".ply"), points(base + ".pnt"),
          attributes(base + ".txt"), permuted(base + ".permut") { }

    ~PolygonFiles()
    {
        std::error_code error;
        fs::remove(lines, error);
        fs::remove(points, error);
        fs::remove(attributes, error);
        fs::remove(permuted, error);
    }

    std::string base, lines, points, attributes, permuted;
};

static int run_stage(const fs::path &program, std::vector<std::string> arguments)
{
    const std::string executable = program.string();
    arguments.insert(arguments.begin(), executable);
    const int status = run_command(executable, arguments);
    if (status != 0)
        G_warning("ARC polygon import failed running %s", executable.c_str());
    return status < 0 ? EXIT_FAILURE : status;
}

static fs::path grass_command(const fs::path &base, const std::string &name)
{
    const std::string file = name + GRASS_EXECUTABLE_SUFFIX;
    const fs::path installed = base / "etc/bin/cmd" / file;
    std::error_code error;
    if (fs::is_regular_file(installed, error))
        return installed;

    const fs::path staged = base / GRASS_COMMAND_BUILD_DIRECTORY / file;
    if (fs::is_regular_file(staged, error))
        return staged;

    return file;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(argc == 1 ? stdout : stderr,
                "Usage: v.in.arc.poly ARC-polygon-file GRASS-vectorfile\n");
        return argc == 1 ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    G_gisinit(argv[0]);
    if (G_legal_filename(argv[2]) < 0)
        return EXIT_FAILURE;

    const fs::path base(G_gisbase());
    const fs::path helpers = base / "etc";
    const std::unique_ptr<char, decltype(&G_free)> prefix(G_tempfile(), G_free);
    const PolygonFiles files(prefix.get());

    int status = run_stage(helpers / ("in_arc" GRASS_EXECUTABLE_SUFFIX),
                           {argv[1], files.base});
    if (status != 0)
        return status;

    status = run_stage(helpers / ("permut" GRASS_EXECUTABLE_SUFFIX),
                       {files.lines, files.permuted});
    if (status != 0)
        return status;

    const std::string mapname(argv[2]);
    status = run_stage(grass_command(base, "v.in.arc"),
                       {"type=polygon", "lines_in=" + files.lines,
                        "points_in=" + files.points, "text_in=" + files.attributes,
                        "vector_out=" + mapname, "idcol=1", "catcol=2", "attcol=3"});
    if (status != 0)
        return status;

    return run_stage(grass_command(base, "v.support"),
                     {"-r", "map=" + mapname, "option=build"});
}
