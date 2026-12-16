#include <algorithm>
#include <iostream>
#include <string>
#include <utility>

#include "geometry.h"
#include "gis/gis_terminal.h"

static const char rcsid[] = "$Header$";

static std::vector<ReclassRule> read_rules(const char *output_name)
{
    const bool terminal = gis_isatty(0);
    if (terminal)
        puts("\nEnter the rule or 'help' for the format description, 'end' to end:");

    std::vector<ReclassRule> rules;
    std::string line;
    for (;;) {
        if (terminal) {
            fputs("> ", stdout);
            fflush(stdout);
        }
        if (!std::getline(std::cin, line))
            break;

        ReclassRule rule;
        const ReclassInput result = parse_reclass_rule(line, rule);
        if (result == ReclassInput::end)
            break;
        switch (result) {
        case ReclassInput::blank:
        case ReclassInput::end:
            break;
        case ReclassInput::help:
            puts("Enter a rule in one of these formats:\n"
                 "1 3 5      = 1   poor quality\n"
                 "1 thru 10  = 1\n"
                 "20 thru 50 = 2   medium quality");
            break;
        case ReclassInput::rule:
            rules.push_back(std::move(rule));
            break;
        case ReclassInput::invalid:
            if (!terminal)
                G_fatal_error("Invalid reclass rule <%s>", line.c_str());
            fputs("Illegal reclass rule. Ignored.\n", stderr);
            break;
        }
    }

    if (std::cin.bad())
        G_fatal_error("Unable to read reclassification rules");
    if (rules.empty())
        G_fatal_error("No rules specified. <%s> was not created", output_name);
    return rules;
}

static void write_categories(std::string &name, std::string &title,
                             std::vector<ReclassRule> &rules)
{
    Categories cats = {};
    G_init_cats(0, title.data(), &cats);
    char no_data[] = "No Data";
    G_set_cat(0, no_data, &cats);
    for (ReclassRule &rule : rules) {
        if (!rule.label.empty() && G_set_cat(rule.category, rule.label.data(), &cats) < 0)
            G_fatal_error("Unable to set label for category %d", rule.category);
        /* Keep the maximum in the header even if a rule has no label. */
        cats.num = std::max(cats.num, rule.category);
    }

    const int result = G_write_vector_cats(name.data(), &cats);
    G_free_cats(&cats);
    if (result < 0)
        G_fatal_error("Unable to create category file for <%s>", name.c_str());
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Creates a new map layer whose category values are based upon the "
        "user's reclassification of categories in an existing vector map layer.";

    Flag *dissolve = G_define_flag();
    dissolve->key = 'd';
    dissolve->description = "Dissolve common boundaries between areas";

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

    Option *type = G_define_option();
    type->key = "type";
    type->required = YES;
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
    const std::string::size_type at = input_name.find('@');
    if (at != std::string::npos)
        input_name.resize(at);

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

    std::vector<ReclassRule> rules = read_rules(output_name.c_str());
    const bool area = type->answer[0] == 'a';
    if (!write_reclassified_vector(input_name.data(), mapset.data(), output_name.data(),
                                   rules, area, dissolve->answer != 0))
        G_fatal_error("Unable to reclassify <%s>", input_name.c_str());

    std::string map_title = title->answer ? title->answer : "Reclass of " + input_name + " in " + mapset;
    write_categories(output_name, map_title, rules);
    return 0;
}
