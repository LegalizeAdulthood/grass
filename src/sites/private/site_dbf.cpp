#include "site_dbf.h"

#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <ostream>
#include <stdexcept>

namespace
{
const char *field_type(const SiteDbfField &field)
{
    switch (field.type)
    {
    case FTInteger: return field.width <= 7 ? "int4" : "int8";
    case FTDouble: return "float4";
    case FTLogical: return "logical";
    case FTDate: return "date";
    default: return "text";
    }
}
}

SiteDbf::SiteDbf(const std::string &path)
    : handle_(DBFOpen(path.c_str(), "rb"), DBFClose)
{
    if (!handle_)
        throw std::runtime_error("Unable to open the DBF table: " + path);
    const int count = DBFGetFieldCount(handle_.get());
    fields_.reserve(count);
    for (int index = 0; index < count; ++index)
    {
        char name[XBASE_FLDNAME_LEN_READ + 1]{};
        int width = 0;
        int decimals = 0;
        DBFFieldType type = DBFGetFieldInfo(handle_.get(), index, name, &width, &decimals);
        // Shapelib promotes wide numbers to double to avoid overflow
        // through its integer accessor. Keep the original DBF field type.
        if (type == FTDouble && decimals == 0 &&
            DBFGetNativeFieldType(handle_.get(), index) == 'N')
            type = FTInteger;
        if (type == FTInvalid)
            throw std::runtime_error("Invalid field in the DBF table: " + path);
        fields_.push_back({name, type, width});
    }
}

int SiteDbf::records() const
{
    return DBFGetRecordCount(handle_.get());
}

bool SiteDbf::deleted(int record) const
{
    return DBFIsRecordDeleted(handle_.get(), record) != 0;
}

std::optional<std::size_t> SiteDbf::find_field(std::string_view name) const
{
    for (std::size_t index = 0; index < fields_.size(); ++index)
        if (fields_[index].name == name)
            return index;
    return std::nullopt;
}

std::optional<std::string> SiteDbf::text(int record, std::size_t field) const
{
    if (record < 0 || record >= records() || field >= fields_.size())
        throw std::out_of_range("DBF field or record index is out of range");

    const int column = static_cast<int>(field);
    if (DBFIsAttributeNULL(handle_.get(), record, column))
        return std::nullopt;
    const char *value = DBFReadStringAttribute(handle_.get(), record, column);
    if (!value)
        throw std::runtime_error("Unable to read a DBF field");

    std::string result(value);
    const std::size_t first = result.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return {};
    return result.substr(first, result.find_last_not_of(" \t\r\n") - first + 1);
}

std::optional<double> SiteDbf::number(int record, std::size_t field) const
{
    if (!fields_.at(field).numeric())
        throw std::invalid_argument("A numeric DBF field is required: " + fields_[field].name);
    const std::optional<std::string> value = text(record, field);
    if (!value)
        return std::nullopt;

    // Parse the field text so integer fields wider than a native int are
    // not truncated by DBFReadIntegerAttribute.
    char *end = nullptr;
    errno = 0;
    const double number = std::strtod(value->c_str(), &end);
    if (end == value->c_str() || *end || errno == ERANGE || !std::isfinite(number))
        throw std::runtime_error("Invalid numeric value in DBF field " + fields_[field].name);
    return number;
}

void SiteDbf::list_fields(std::ostream &output) const
{
    for (std::size_t index = 0; index < fields_.size(); ++index)
    {
        const SiteDbfField &field = fields_[index];
        output << index + 1 << ": " << field.name << " [" << field_type(field)
               << ':' << field.width << "]\n";
    }
}
