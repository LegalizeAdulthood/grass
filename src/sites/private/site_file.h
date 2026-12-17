#ifndef GRASS_SITE_FILE_H
#define GRASS_SITE_FILE_H

#include <cstdio>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "gis.h"

struct ImportedSite
{
    double east;
    double north;
    std::optional<double> height;
    std::variant<std::monostate, CELL, FCELL> category;
    std::vector<double> numbers;
    std::vector<std::string> text;
};

class SiteFile
{
public:
    explicit SiteFile(std::string name);
    ~SiteFile();

    SiteFile(const SiteFile &) = delete;
    SiteFile &operator=(const SiteFile &) = delete;

    const std::string &name() const { return name_; }
    FILE *stream() const { return file_.get(); }
    void write_header(std::string description, TimeStamp *timestamp);
    void write(const ImportedSite &site);
    void publish();

private:
    std::string name_;
    std::filesystem::path destination_;
    std::filesystem::path temporary_;
    std::unique_ptr<FILE, decltype(&fclose)> file_;
};

#endif
