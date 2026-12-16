/*  From preliminary work (pull.vect) by Dave Gerdes - CERL
 *  created by:         R.L.Glenn, SCS
 *  modified to function by RB 5/2000
 *
 * The shared writer reads an input vector map and writes reclassified
 * elements to an output vector map using the database's category table.
 * It accepts a feature type mask and can omit common boundaries between
 * areas with the same new category. It returns the number of elements
 * written, or -1 on error.
 */

#include <algorithm>
#include <charconv>
#include <fstream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "Vect.h"
#include "dbmi.h"
#include "geometry.h"

struct SqlRule
{
    CELL category;
    std::string condition;
    std::optional<std::string> label;
};

static std::vector<SqlRule> read_rules(const char *filename)
{
    std::ifstream file(filename);
    if (!file)
        G_fatal_error("Unable to open rule file <%s>", filename);

    std::vector<SqlRule> rules;
    std::string line;
    unsigned long number = 0;
    while (std::getline(file, line)) {
        ++number;
        const std::string::size_type start = line.find_first_not_of(" \t\r");
        if (start == std::string::npos || line[start] == '#')
            continue;
        const std::string::size_type end = line.find_last_not_of(" \t\r") + 1;
        const std::string_view entry(line.data() + start, end - start);
        const std::string_view::size_type separator = entry.find_first_of(" \t");
        const std::string_view key = entry.substr(0, separator);
        const std::string_view::size_type data = entry.find_first_not_of(" \t", key.size());
        const std::string_view value = data == std::string_view::npos
            ? std::string_view() : entry.substr(data);

        if (key == "cat") {
            if (value.empty())
                G_fatal_error("Rule file line %lu has an invalid category", number);
            CELL category;
            const std::from_chars_result result =
                std::from_chars(value.data(), value.data() + value.size(), category);
            if (result.ec != std::errc() || result.ptr != value.data() + value.size() || category <= 0)
                G_fatal_error("Rule file line %lu has an invalid category", number);
            rules.push_back({category, {}, {}});
            continue;
        }

        if (key != "where" && key != "label")
            G_fatal_error("Rule file line %lu has an unknown keyword: <%s>",
                          number, std::string(key).c_str());
        if (rules.empty())
            G_fatal_error("Rule file line %lu occurs before the first cat", number);

        if (key == "where")
            rules.back().condition.assign(value);
        else
            rules.back().label = std::string(value);
    }
    if (file.bad())
        G_fatal_error("Unable to read rule file <%s>", filename);
    if (rules.empty())
        G_fatal_error("No reclassification rules in <%s>", filename);
    for (const SqlRule &rule : rules)
        if (rule.condition.empty())
            G_fatal_error("Category %d is missing where", rule.category);
    return rules;
}

static dbCatValI *query_categories(std::vector<SqlRule> &rules, char *table, char *key,
                                   int &count)
{
    if (rules.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()))
        G_fatal_error("Too many reclassification rules");

    std::vector<int> cats;
    std::vector<char *> where, labels;
    for (SqlRule &rule : rules) {
        cats.push_back(rule.category);
        where.push_back(rule.condition.data());
        labels.push_back(rule.label ? rule.label->data() : rule.condition.data());
    }

    dbRclsRule request = {};
    request.count = static_cast<int>(rules.size());
    request.alloc = request.count;
    request.table = table;
    request.key = key;
    request.cat = cats.data();
    request.where = where.data();
    request.label = labels.data();

    /* Create the reclass table through the configured DBMI connection. */
    fprintf(stderr, "\nSelecting from database.\n");
    dbCatValI *categories = nullptr;
    if (db_rcls(&request, &categories, &count) != DB_OK)
        G_fatal_error("Unable to create the reclassification table");
    return categories;
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Changes vector category values for an existing vector map "
        "according to results of SQL queries.";

    Flag *dissolve = G_define_flag();
    dissolve->key = 'd';
    dissolve->description = "Dissolve common boundaries";

    Option *input = G_define_option();
    input->key = "input";
    input->required = YES;
    input->type = TYPE_STRING;
    input->gisprompt = "old,dig,vector";
    input->description = "Vector map to be reclassified";

    Option *output = G_define_option();
    output->key = "output";
    output->required = YES;
    output->type = TYPE_STRING;
    output->gisprompt = "new,dig,vector";
    output->description = "Name for the resulting vector map";

    Option *rules_path = G_define_option();
    rules_path->key = "rules";
    rules_path->required = YES;
    rules_path->type = TYPE_STRING;
    rules_path->description = "Full path to the reclass rule file";

    Option *table = G_define_option();
    table->key = "table";
    table->required = YES;
    table->type = TYPE_STRING;
    table->description = "Table name";

    Option *key = G_define_option();
    key->key = "key";
    key->type = TYPE_STRING;
    key->description = "Key (id) column name";

    Option *type = G_define_option();
    type->key = "type";
    type->required = YES;
    type->multiple = YES;
    type->type = TYPE_STRING;
    type->options = "area,line,site";
    type->description = "Select area, line, or site";

    Option *title = G_define_option();
    title->key = "title";
    title->type = TYPE_STRING;
    title->description = "Title for the resulting vector map";

    if (G_parser(argc, argv))
        return 1;

    char search_mapset[] = "";
    const char *found = G_find_vector2(input->answer, search_mapset);
    if (!found)
        G_fatal_error("Cannot find vector map <%s>", input->answer);
    std::string mapset = found;
    std::string input_name = input->answer;
    const std::string::size_type qualifier = input_name.find('@');
    if (qualifier != std::string::npos)
        input_name.resize(qualifier);

    std::string output_name = output->answer;
    const std::string::size_type output_qualifier = output_name.find('@');
    if (output_qualifier != std::string::npos) {
        if (output_name.substr(output_qualifier + 1) != G_mapset())
            G_fatal_error("Output vector must be in the current mapset");
        output_name.resize(output_qualifier);
    }
    if (G_legal_filename(output_name.data()) < 0)
        G_fatal_error("Illegal vector name <%s>", output_name.c_str());
    if (input_name == output_name && mapset == G_mapset())
        G_fatal_error("Input and output vector names must differ");

    /* Element types. */
    ReclassGeometryOptions geometry = {0, dissolve->answer != 0, false};
    for (char **answer = type->answers; *answer; ++answer) {
        const char selection = **answer;
        geometry.types |= selection == 'a' ? AREA : selection == 'l' ? LINE : DOT;
    }

    /* Open the rule file and load its category definitions. */
    std::vector<SqlRule> rules = read_rules(rules_path->answer);
    int count = 0;
    const std::unique_ptr<dbCatValI, decltype(&G_free)> categories(
        query_categories(rules, table->answer, key->answer, count), G_free);

    const std::function<CELL(CELL)> lookup = [&categories, count](CELL category) {
        if (!count)
            return 0;
        const dbCatValI *begin = categories.get();
        const dbCatValI *end = begin + count;
        const dbCatValI *match = std::lower_bound(begin, end, category,
            [](const dbCatValI &entry, CELL value) { return entry.cat < value; });
        return match != end && match->cat == category ? match->val : 0;
    };

    /* Reclassify the vector and write the new category labels. */
    const int written = write_reclassified_geometry(input_name.data(), mapset.data(),
                                                     output_name.data(), lookup, geometry);
    if (written < 0)
        G_fatal_error("Unable to reclassify vector <%s>", input_name.c_str());

    std::string map_title = title->answer ? title->answer : "Reclass of " + input_name + " in " + mapset;
    Categories cats = {};
    G_init_cats(0, map_title.data(), &cats);
    char no_data[] = "No Data";
    G_set_cat(0, no_data, &cats);
    for (SqlRule &rule : rules) {
        char *label = rule.label ? rule.label->data() : rule.condition.data();
        if (G_set_cat(rule.category, label, &cats) < 0)
            G_fatal_error("Unable to set label for category %d", rule.category);
    }
    const int saved = G_write_vector_cats(output_name.data(), &cats);
    G_free_cats(&cats);
    if (saved < 0)
        G_fatal_error("Unable to create category file for <%s>", output_name.c_str());

    printf("Wrote %d vector features to <%s>\n", written, output_name.c_str());
    return 0;
}
