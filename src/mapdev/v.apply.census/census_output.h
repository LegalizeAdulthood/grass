#ifndef GRASS_CENSUS_OUTPUT_H
#define GRASS_CENSUS_OUTPUT_H

#include "census_record.h"

#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <vector>

enum class CensusOutputType { coordinates, numbers, attributes, sites, table };

struct CensusOutputSpec
{
    CensusOutputType type;
    std::vector<CensusField> columns;
};

CensusOutputSpec census_output_spec(std::string_view choice, CensusFormat format);
void print_census_document(const char *name, std::ostream &output);

class CensusOutput
{
public:
    CensusOutput(CensusOutputSpec spec, std::string name, int zone,
                 std::string spheroid);
    ~CensusOutput();

    CensusOutput(const CensusOutput &) = delete;
    CensusOutput &operator=(const CensusOutput &) = delete;

    void write(const CensusRecord &record, long double value);
    void finish();

private:
    CensusOutputSpec spec_;
    int zone_;
    std::filesystem::path destination_;
    std::filesystem::path temporary_;
    std::ofstream file_;
};

#endif
