/*
 * Read fixed-width Census STF1 or PL94 demographic data, optionally using
 * record numbers from standard input. Extract the label-point coordinates,
 * evaluate each formula using the record fields, and write the results.
 *
 * A named record field can be selected from a program such as s.db.rim:
 * send its query output to standard input or feed it from a saved file.
 * Record numbers are physical sequence numbers, starting at one.
 *
 * For latitude and longitude to UTM conversion, use the current location's
 * zone and Clarke 1866 unless zone= or spheroid= supplies another value.
 */
#include "census_formula.h"
#include "census_output.h"
#include "census_record.h"

#include <algorithm>
#include <charconv>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "gis.h"

namespace
{
struct FormulaRequest
{
    std::string output;
    std::string name;
    std::string expression;
};

Option *option(const char *key, const char *description, const char *answer = nullptr)
{
    Option *setting = G_define_option();
    setting->key = key;
    setting->type = TYPE_STRING;
    setting->description = description;
    setting->answer = answer ? G_store(answer) : nullptr;
    return setting;
}

Flag *flag(char key, const char *description)
{
    Flag *setting = G_define_flag();
    setting->key = key;
    setting->description = description;
    return setting;
}

std::string_view trim(std::string_view text)
{
    const std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string_view::npos)
        return {};
    return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

std::string lowercase(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return text;
}

FormulaRequest formula_request(std::string_view line, std::string_view default_output)
{
    line = trim(line);
    if (line.substr(0, 4) == "out=")
    {
        line.remove_prefix(4);
        const std::size_t space = line.find_first_of(" \t");
        if (space == std::string_view::npos)
            throw std::invalid_argument("Expected a formula after out=");
        default_output = line.substr(0, space);
        line = trim(line.substr(space));
    }

    const std::size_t equals = line.find('=');
    if (equals == std::string_view::npos)
        throw std::invalid_argument("Expected a Census formula in map=expression form");
    const std::string_view name = trim(line.substr(0, equals));
    const std::string_view expression = trim(line.substr(equals + 1));
    if (name.empty() || name.size() > 14 || expression.empty())
        throw std::invalid_argument("Expected a map name of 1 to 14 characters and an expression");

    return {std::string(default_output), std::string(name), std::string(expression)};
}

std::vector<FormulaRequest> read_formulas(const char *filename, const char *output)
{
    std::ifstream file(filename);
    if (!file)
        throw std::runtime_error("Unable to open the Census formula file");

    std::vector<FormulaRequest> formulas;
    std::string block;
    std::string line;
    while (std::getline(file, line))
    {
        const std::string_view part = trim(line);
        if (part.empty())
            continue;
        // Lines beginning with # separate expressions and may contain comments.
        if (part.front() == '#')
        {
            if (!block.empty())
            {
                formulas.push_back(formula_request(block, output));
                block.clear();
            }
            continue;
        }
        if (!block.empty())
            block += ' ';
        block.append(part);
    }
    if (file.bad())
        throw std::runtime_error("Unable to read the Census formula file");
    if (!block.empty())
        formulas.push_back(formula_request(block, output));
    if (formulas.empty())
        throw std::invalid_argument("The Census formula file contains no expressions");
    return formulas;
}

std::vector<std::size_t> requested_records(std::string_view field)
{
    std::vector<std::size_t> numbers;
    std::string line;
    while (std::getline(std::cin, line))
    {
        std::istringstream record(line);
        std::string name;
        std::string text;
        if (!(record >> name) || lowercase(name) != field)
            continue;
        if (!(record >> text))
            throw std::invalid_argument("Expected a Census record number on standard input");

        std::size_t number = 0;
        const char *end = text.data() + text.size();
        const std::from_chars_result parsed = std::from_chars(text.data(), end, number);
        if (parsed.ec != std::errc() || parsed.ptr != end || number == 0)
            throw std::invalid_argument("Invalid Census record number: " + text);
        numbers.push_back(number);
    }
    if (std::cin.bad())
        throw std::runtime_error("Unable to read Census record numbers");
    return numbers;
}

void write_result(CensusOutput &output, const CensusFormula &formula,
                  const CensusRecord &record, std::size_t index)
{
    if (record.first.empty())
        return;
    long double value = 0;
    try
    {
        value = formula(record);
    }
    catch (const std::domain_error &error)
    {
        // Use zero for a calculation error while keeping the record coordinates.
        G_warning("Census record %zu: %s. Using zero.", index, error.what());
    }
    output.write(record, value);
}

void write_selected(CensusOutput &output, const CensusFormula &formula,
                    CensusReader &reader, std::istream &input,
                    const std::vector<std::size_t> &selected)
{
    // Index the requested physical records in a single pass. Emit results
    // in stdin order, including repeated or out-of-order requests.
    std::map<std::size_t, std::streampos> positions;
    for (std::size_t index : selected)
        positions.emplace(index, std::streampos{});
    std::size_t current = 0;
    for (std::pair<const std::size_t, std::streampos> &entry : positions)
    {
        while (current < entry.first)
        {
            entry.second = input.tellg();
            if (!reader.read())
                throw std::runtime_error("Census record not found: " +
                                         std::to_string(entry.first));
            ++current;
        }
    }
    for (std::size_t index : selected)
    {
        input.clear();
        if (!input.seekg(positions.at(index)))
            throw std::runtime_error("Unable to seek to the requested Census record");
        const std::optional<CensusRecord> record = reader.read();
        if (!record)
            throw std::runtime_error("Unable to read the requested Census record");
        write_result(output, formula, *record, index);
    }
}

void apply_formula(const FormulaRequest &request, std::istream &input,
                   CensusReader &reader, int zone, const std::string &spheroid,
                   bool use_all, const std::vector<std::size_t> &selected)
{
    const CensusOutputSpec spec = census_output_spec(request.output, reader.format());
    const CensusFormula formula = compile_census_formula(request.expression, reader.format());
    CensusOutput result(spec, request.name, zone, spheroid);
    std::cout << request.name << " = " << request.expression << '\n';
    input.clear();
    if (!input.seekg(0))
        throw std::runtime_error("Unable to rewind the Census records");

    if (use_all)
    {
        std::size_t index = 0;
        while (const std::optional<CensusRecord> record = reader.read())
            write_result(result, formula, *record, ++index);
    }
    else
        write_selected(result, formula, reader, input, selected);

    result.finish();
}
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Calculate or import Census STF1 and PL94 demographics.";

    Option *input = option("input_stf1", "Path to the STF1 or PL94 input file");
    Option *output = option("out", "Output type: site, atts, table:field, or -", "-");
    Option *expression_file = option("ef", "Path to the formula file");
    Option *expression = option("formula", "Formula in map=expression form");
    Option *field = option("name_field", "Field containing record numbers on stdin", "-a");
    const Flag *id_document = flag('d', "Print the identification field table");
    const Flag *stf_document = flag('p', "Print the STF1 matrix field table");
    const Flag *pl_document = flag('l', "Print the PL94 matrix field table");
    const Flag *sum_document = flag('u', "Print the STF1 summary level table");

    Option *zone = nullptr;
    Option *spheroid = nullptr;
    std::string default_zone;
    if (G_projection() == PROJECTION_UTM)
    {
        default_zone = std::to_string(G_zone());
        zone = option("zone", "UTM zone number", default_zone.c_str());
        zone->type = TYPE_INTEGER;
        zone->options = "1-60";
        spheroid = option("spheroid", "Spheroid for the UTM conversion", "clark66");
    }

    if (G_parser(argc, argv))
        return 1;

    try
    {
        // The document flags take precedence over input and formula options.
        const char *document = id_document->answer ? "stf1_id" :
                               stf_document->answer ? "stf1_matrix" :
                               pl_document->answer ? "pl94_matrix" :
                               sum_document->answer ? "stf1_sumlev" : nullptr;
        if (document)
        {
            print_census_document(document, std::cout);
            return 0;
        }
        if (!input->answer)
            throw std::invalid_argument("Specify input_stf1=");
        if (static_cast<bool>(expression->answer) == static_cast<bool>(expression_file->answer))
            throw std::invalid_argument("Specify one of formula= or ef=");

        std::ifstream records(input->answer, std::ios::binary);
        if (!records)
            throw std::runtime_error("Unable to open the Census input file");
        CensusReader reader(records);

        const std::vector<FormulaRequest> formulas = expression_file->answer ?
            read_formulas(expression_file->answer, output->answer) :
            std::vector<FormulaRequest>{formula_request(expression->answer, output->answer)};
        const std::string record_field = lowercase(field->answer);
        if (record_field.empty() || record_field.size() > 16)
            throw std::invalid_argument("Invalid Census record field name");
        const bool use_all = record_field == "-a";
        if (!use_all && formulas.size() > 1)
            throw std::invalid_argument("Named Census record selection requires one formula");
        const std::vector<std::size_t> selected = use_all ? std::vector<std::size_t>{} :
                                                          requested_records(record_field);

        const int zone_number = zone ? std::atoi(zone->answer) : 0;
        for (const FormulaRequest &request : formulas)
            apply_formula(request, records, reader, zone_number,
                          spheroid ? spheroid->answer : "", use_all, selected);
    }
    catch (const std::exception &error)
    {
        G_fatal_error("%s", error.what());
        return 1;
    }
    return 0;
}
