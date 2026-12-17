#include "site_file.h"

#include <stdexcept>
#include <system_error>
#include <utility>

#include "gis.h"

SiteFile::SiteFile(std::string name)
    : name_(std::move(name)), file_(nullptr, fclose)
{
    const std::string::size_type separator = name_.find('@');
    if (separator != std::string::npos)
    {
        if (name_.substr(separator + 1) != G_mapset())
            throw std::runtime_error("The site list must be in the current mapset");
        name_.resize(separator);
    }
    if (name_.find_first_of("/\\:") != std::string::npos ||
        G_legal_filename(name_.data()) != 1)
        throw std::invalid_argument("Illegal site list name");

    char element[] = "site_lists";
    G_make_mapset_element(element);
    destination_ = std::filesystem::path(G_location_path()) / G_mapset() / element / name_;
    const std::unique_ptr<char, decltype(&G_free)> temporary(G_tempfile(), G_free);
    temporary_ = temporary.get();
    file_.reset(fopen(temporary.get(), "w"));
    if (!file_)
        throw std::runtime_error("Unable to open the temporary site list");
}

SiteFile::~SiteFile()
{
    file_.reset();
    std::error_code ignored;
    if (!temporary_.empty())
        std::filesystem::remove(temporary_, ignored);
}

void SiteFile::publish()
{
    if (fclose(file_.release()) != 0)
        throw std::runtime_error("Unable to finish writing the site list");
    std::error_code error;
    std::filesystem::rename(temporary_, destination_, error);
    if (error)
        throw std::runtime_error("Unable to publish the site list: " + error.message());
    temporary_.clear();
}
