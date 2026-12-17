#ifndef GRASS_SITE_PLOT_H
#define GRASS_SITE_PLOT_H

#include <filesystem>
#include <string>

std::string quote_plot_path(const std::filesystem::path &path);
void output_site_plot(const char *name, const std::string &data,
                      const std::string &instructions);

#endif
