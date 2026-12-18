#include "session.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace fs = std::filesystem;

namespace {

std::string environment(const char *name)
{
    const char *value = std::getenv(name);
    return value ? value : "";
}

class SessionDirectory {
public:
    explicit SessionDirectory(fs::path path) : path_(std::move(path)) {}
    SessionDirectory(const SessionDirectory &) = delete;
    SessionDirectory &operator=(const SessionDirectory &) = delete;

    ~SessionDirectory()
    {
        std::error_code error;
        fs::remove(path_ / "gisrc", error);
        fs::remove(path_, error);
    }

    fs::path gisrc() const { return path_ / "gisrc"; }

private:
    fs::path path_;
};

class MapsetLock {
public:
    explicit MapsetLock(const fs::path &mapset) : path_(mapset / ".gislock")
    {
        if (!fs::create_directory(path_))
            throw std::runtime_error("Mapset is already in use: " + mapset.string());
    }

    MapsetLock(const MapsetLock &) = delete;
    MapsetLock &operator=(const MapsetLock &) = delete;

    ~MapsetLock()
    {
        std::error_code error;
        fs::remove(path_, error);
    }

private:
    fs::path path_;
};

fs::path select_mapset(fs::path mapset, bool interactive)
{
    if (mapset.empty())
        mapset = environment("LOCATION");
    if (mapset.empty()) {
        const std::string database = environment("GISDBASE");
        const std::string location = environment("LOCATION_NAME");
        const std::string name = environment("MAPSET");
        if (!database.empty() && !location.empty() && !name.empty())
            mapset = fs::path(database) / location / name;
    }
    if (mapset.empty() && interactive) {
        std::cout << "Mapset path: " << std::flush;
        std::string name;
        std::getline(std::cin, name);
        mapset = name;
    }
    if (mapset.empty())
        throw std::runtime_error("Specify a mapset path");

    mapset = fs::absolute(mapset).lexically_normal();
    if (mapset.filename().empty())
        mapset = mapset.parent_path();
    const fs::path location = mapset.parent_path();
    const fs::path defaults = location / "PERMANENT" / "DEFAULT_WIND";
    if (!fs::is_regular_file(defaults))
        throw std::runtime_error("Location has no default region: " + location.string());
    if (mapset.string().find_first_of("\r\n") != std::string::npos)
        throw std::runtime_error("Mapset paths cannot contain a line break");
    if (!fs::is_directory(mapset))
        fs::create_directory(mapset);
    return fs::canonical(mapset);
}

int run_session(int argc, char **argv)
{
    fs::path selected;
    std::vector<std::string> arguments;
    for (int index = 1; index < argc; ++index) {
        const std::string option = argv[index];
        if (option == "--help" || option == "-h") {
            std::cout << "Usage: " << fs::path(argv[0]).filename().string()
                      << " [-text] [MAPSET] [--exec COMMAND [ARGS...]]\n";
            return EXIT_SUCCESS;
        }
        if (option == "-text" || option == "--text")
            continue;
        if (option == "--exec") {
            if (index + 1 == argc)
                throw std::runtime_error("--exec requires a command");
            for (++index; index < argc; ++index)
                arguments.emplace_back(argv[index]);
            break;
        }
        if (option.empty() || option.front() == '-' || !selected.empty())
            throw std::runtime_error("Unexpected argument: " + option);
        selected = option;
    }

    const fs::path base = session_base();
    if (base.empty() || !fs::is_directory(base / "etc"))
        throw std::runtime_error("GISBASE must identify the installed GRASS prefix");

    const bool interactive = arguments.empty();
    const fs::path mapset = select_mapset(selected, interactive);
    const MapsetLock lock(mapset);
    const fs::path location = mapset.parent_path();
    const fs::path window = mapset / "WIND";
    if (!fs::is_regular_file(window))
        fs::copy_file(location / "PERMANENT" / "DEFAULT_WIND", window);

    const SessionDirectory session(create_session_directory());
    std::ofstream rc(session.gisrc());
    rc << "GISDBASE: " << location.parent_path().generic_string() << '\n'
       << "LOCATION_NAME: " << location.filename().string() << '\n'
       << "MAPSET: " << mapset.filename().string() << '\n'
       << "GRASS_GUI: text\n";
    rc.close();
    if (!rc)
        throw std::runtime_error("Unable to write the session GISRC");

    session_setenv("GISBASE", base.string());
    session_setenv("GISRC", session.gisrc().string());
    session_setenv("GIS_LOCK", session_pid());
    session_setenv("GRASS_GUI", "text");
    const char separator = session_path_separator();
    std::string path;
    for (const char *directory : {"bin", "scripts", "etc/bin/cmd"}) {
        path += (base / directory).make_preferred().string();
        path += separator;
    }
    const std::string addons = environment("GRASS_ADDON_PATH");
    if (!addons.empty())
        path += addons + separator;
    session_setenv("PATH", path + environment("PATH"));
    if (interactive)
        arguments.push_back(session_shell());
    return session_run(arguments, interactive);
}

} // namespace

int main(int argc, char **argv)
{
    try {
        return run_session(argc, argv);
    }
    catch (const std::exception &error) {
        std::cerr << "GRASS: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
