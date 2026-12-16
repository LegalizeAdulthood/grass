static const char rcsid[] = "$Header$";

#include <algorithm>
#include <charconv>
#include <utility>

#include "rule.h"

static void skip_space(std::string_view &line)
{
    const std::string_view::size_type first = line.find_first_not_of(" \t\r\n");
    line.remove_prefix(first == std::string_view::npos ? line.size() : first);
}

static bool scan_value(std::string_view &line, CELL &value)
{
    skip_space(line);
    if (line.empty())
        return false;

    const std::from_chars_result result =
        std::from_chars(line.data(), line.data() + line.size(), value);
    if (result.ec != std::errc())
        return false;
    line.remove_prefix(static_cast<std::size_t>(result.ptr - line.data()));
    return line.empty() || std::string_view(" \t\r\n=").find(line.front()) !=
                               std::string_view::npos;
}

ReclassInput parse_reclass_rule(std::string_view line, ReclassRule &rule)
{
    skip_space(line);
    if (line.empty())
        return ReclassInput::blank;
    line = line.substr(0, line.find_last_not_of(" \t\r\n") + 1);
    if (line == "help") /* help text */
        return ReclassInput::help;
    if (line == "end")
        return ReclassInput::end;

    ReclassRule parsed;
    do {
        CELL first;
        if (!scan_value(line, first))
            return ReclassInput::invalid;
        skip_space(line);

        CELL last = first;
        if (line.substr(0, 4) == "thru") {
            line.remove_prefix(4);
            if (line.empty() || (line.front() != ' ' && line.front() != '\t') ||
                !scan_value(line, last))
                return ReclassInput::invalid;
            skip_space(line);
        }
        parsed.ranges.push_back({std::min(first, last), std::max(first, last)});
    } while (!line.empty() && line.front() != '=');

    if (line.empty())
        return ReclassInput::invalid;
    line.remove_prefix(1);
    if (!scan_value(line, parsed.category))
        return ReclassInput::invalid;

    /* The rest of the line is the category label. */
    skip_space(line);
    parsed.label.assign(line);
    rule = std::move(parsed);
    return ReclassInput::rule;
}

CELL reclass_category(const std::vector<ReclassRule> &rules, CELL category)
{
    /* Later rules override earlier rules for overlapping category ranges. */
    for (std::vector<ReclassRule>::const_reverse_iterator rule = rules.rbegin();
         rule != rules.rend(); ++rule) {
        for (const ReclassRange &range : rule->ranges) {
            if (range.low <= category && category <= range.high)
                return rule->category;
        }
    }
    return 0;
}
