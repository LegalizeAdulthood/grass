#ifndef GRASS_SITE_FILE_H
#define GRASS_SITE_FILE_H

#include <cstdio>
#include <filesystem>
#include <memory>
#include <string>

class SiteFile
{
public:
    explicit SiteFile(std::string name);
    ~SiteFile();

    SiteFile(const SiteFile &) = delete;
    SiteFile &operator=(const SiteFile &) = delete;

    const std::string &name() const { return name_; }
    FILE *stream() const { return file_.get(); }
    void publish();

private:
    std::string name_;
    std::filesystem::path destination_;
    std::filesystem::path temporary_;
    std::unique_ptr<FILE, decltype(&fclose)> file_;
};

#endif
