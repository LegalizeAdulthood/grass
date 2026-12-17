#ifndef GRASS_SITE_DBF_H
#define GRASS_SITE_DBF_H

#include <shapefil.h>

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

struct SiteDbfField
{
    std::string name;
    DBFFieldType type;
    int width;

    bool numeric() const { return type == FTInteger || type == FTDouble; }
};

class SiteDbf
{
public:
    explicit SiteDbf(const std::string &path);

    int records() const;
    bool deleted(int record) const;
    const std::vector<SiteDbfField> &fields() const { return fields_; }
    std::optional<std::size_t> find_field(std::string_view name) const;
    std::optional<std::string> text(int record, std::size_t field) const;
    std::optional<double> number(int record, std::size_t field) const;
    void list_fields(std::ostream &output) const;

private:
    std::unique_ptr<DBFInfo, decltype(&DBFClose)> handle_;
    std::vector<SiteDbfField> fields_;
};

#endif
