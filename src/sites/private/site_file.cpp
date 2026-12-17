#include "site_file.h"

#include <cmath>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <system_error>
#include <utility>

#include "site.h"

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

void SiteFile::write_header(std::string description, TimeStamp *timestamp)
{
    Site_head header{};
    header.name = name_.data();
    header.desc = description.data();
    header.time = timestamp;
    if (G_site_put_head(file_.get(), &header) != 0 || ferror(file_.get()))
        throw std::runtime_error("Unable to write the site-list header");
}

void SiteFile::write(const ImportedSite &site)
{
    if (!std::isfinite(site.east) || !std::isfinite(site.north) ||
        (site.height && !std::isfinite(*site.height)))
        throw std::runtime_error("Site coordinates must be finite");

    char east[MAX_SITE_STRING];
    char north[MAX_SITE_STRING];
    const int projection = G_projection();
    G_format_easting(site.east, east, projection);
    G_format_northing(site.north, north, projection);

    std::ostringstream record;
    record.imbue(std::locale::classic());
    record << std::setprecision(std::numeric_limits<double>::digits10);
    record << east << '|' << north << '|';
    if (site.height)
        record << *site.height << '|';

    if (const CELL *category = std::get_if<CELL>(&site.category))
        record << '#' << *category << ' ';
    else if (const FCELL *category = std::get_if<FCELL>(&site.category))
    {
        if (!std::isfinite(*category))
            throw std::runtime_error("Site category is outside the floating-point range");
        std::ostringstream formatted;
        formatted.imbue(std::locale::classic());
        formatted << std::setprecision(std::numeric_limits<FCELL>::max_digits10) << *category;
        std::string value = formatted.str();
        // The site reader uses the decimal point to detect a floating category.
        if (value.find('.') == std::string::npos)
        {
            const std::size_t exponent = value.find('e');
            value.insert(exponent == std::string::npos ? value.size() : exponent, ".0");
        }
        record << '#' << value << ' ';
    }

    for (double number : site.numbers)
    {
        if (!std::isfinite(number))
            throw std::runtime_error("A numeric site attribute is not finite");
        record << '%' << number << ' ';
    }
    for (const std::string &attribute : site.text)
    {
        std::string text;
        for (char character : attribute)
        {
            if (character == '"' || character == '\\')
                text += '\\';
            text += (character == '\r' || character == '\n') ? ' ' : character;
        }
        // A quoted blank keeps empty fields readable by the sites parser.
        if (text.empty() || text.back() == '\\')
            text += ' ';
        if (text.size() + 4 >= MAX_SITE_STRING)
            throw std::runtime_error("A text attribute is too long for a site list");
        record << "@\"" << text << "\" ";
    }
    const std::string line = record.str();
    if (line.size() + 2 > MAX_SITE_LEN)
        throw std::runtime_error("The site record exceeds the site-list line length");
    if (fprintf(file_.get(), "%s\n", line.c_str()) < 0)
        throw std::runtime_error("Unable to write a site record");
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
