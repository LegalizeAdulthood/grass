#include "site_plot.h"

#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "gis.h"
#include "run_command.h"

namespace
{
namespace fs = std::filesystem;

struct RemovePlotFiles
{
    fs::path data;
    fs::path script;

    ~RemovePlotFiles()
    {
        std::error_code ignored;
        fs::remove(data, ignored);
        fs::remove(script, ignored);
    }
};

std::vector<std::string> plot_command(const char *setting)
{
    if (!setting || !*setting)
        return {};

    const std::string command(setting);
    if (fs::is_regular_file(command))
        return {command};

    // GRASS_GNUPLOT may name a program with arguments, such as gnuplot -persist.
    std::vector<std::string> arguments;
    std::string argument;
    char quote = '\0';
    for (std::size_t index = 0; index < command.size(); ++index)
    {
        const char value = command[index];
        if (quote)
        {
            if (value == quote)
                quote = '\0';
            else
                argument += value;
        }
        else if (value == '"' || value == '\'')
            quote = value;
        else if (std::isspace(static_cast<unsigned char>(value)))
        {
            if (!argument.empty())
            {
                arguments.push_back(std::move(argument));
                argument.clear();
            }
        }
        else
            argument += value;
    }
    if (quote)
        throw std::runtime_error("Unterminated quote in GRASS_GNUPLOT");
    if (!argument.empty())
        arguments.push_back(std::move(argument));
    return arguments;
}

void write_file(const fs::path &name, const std::string &content)
{
    std::ofstream stream(name);
    if (!stream)
        throw std::runtime_error("Cannot open plot output " + name.string());
    stream << content;
    stream.close();
    if (!stream)
        throw std::runtime_error("Cannot write plot output " + name.string());
}
}

std::string quote_plot_path(const fs::path &path)
{
    std::string quoted(1, '"');
    // Use forward slashes so a gnuplot string also works with Windows paths.
    for (char value : path.generic_string())
    {
        if (value == '"' || value == '\\')
            quoted += '\\';
        if (value == '\r' || value == '\n')
            throw std::runtime_error("Plot names cannot contain a line break");
        quoted += value;
    }
    return quoted + '"';
}

void output_site_plot(const char *name, const std::string &data,
                      const std::string &instructions)
{
    std::vector<std::string> command = plot_command(std::getenv("GRASS_GNUPLOT"));
    if (command.empty() && !name)
        throw std::runtime_error("Set GRASS_GNUPLOT or supply a graph output name");

    const std::unique_ptr<char, decltype(&G_free)> temporary(name ? nullptr : G_tempfile(), G_free);
    const fs::path base = name && *name ? name : name ? "plot" : temporary.get();
    const fs::path data_path = base.string() + ".dat";
    const fs::path script_path = base.string() + ".gp";
    const std::string script = "sites_data = " + quote_plot_path(fs::absolute(data_path)) +
                               "\n" + instructions;
    const RemovePlotFiles scratch = name ? RemovePlotFiles{} :
        RemovePlotFiles{data_path, script_path};

    write_file(data_path, data);
    write_file(script_path, script);
    if (!command.empty())
    {
        const std::string program = command.front();
        command.push_back(fs::absolute(script_path).string());
        if (run_command(program, std::move(command)) != 0)
            throw std::runtime_error("The configured sites plot command failed");
    }
}
