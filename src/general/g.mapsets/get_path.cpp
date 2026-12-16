#include <algorithm>
#include <iostream>
#include <sstream>
#include "externs.h"
#include "local_proto.h"

int get_mapset_path(std::vector<std::size_t> &choices)
{
    static bool first = true;
    fprintf(stdout, "Hit RETURN to keep current list, or ");
    fprintf(stdout, "enter a new list of mapsets\n");
    if (first)
    {
        fprintf(stdout, "(enter the numbers before the mapset name, ");
        fprintf(stdout, "or the names themselves)\n");
        fprintf(stdout, "    (to ADD to end of list, use + . . .)\n");
        fprintf(stdout, "    (to DELETE from list, use - . . .)\n");
        first = false;
    }

    fprintf(stdout, "\nnew list> ");
    fflush(stdout);
    std::string line;
    if (!std::getline(std::cin, line))
        return 0;

    std::istringstream input(line);
    char action = 0;
    input >> std::ws;
    if (input.peek() == '+' || input.peek() == '-')
        input >> action;

    /* Add and delete operate on a copy of the current search path. */
    choices.clear();
    if (action)
        choices = curr_mapset;

    std::string name;
    bool selected = false;
    while (input >> name)
    {
        selected = true;
        const std::vector<std::string>::const_iterator match =
            std::find(mapset_name.cbegin(), mapset_name.cend(), name);
        std::size_t choice;
        if (match != mapset_name.cend())
            choice = static_cast<std::size_t>(match - mapset_name.cbegin());
        else
        {
            int number;
            if (!scan_int(name, number) || number <= 0 ||
                static_cast<std::size_t>(number) > mapset_name.size())
            {
                fprintf(stdout, "\n<%s> not found\n\n", name.c_str());
                return -1;
            }
            choice = static_cast<std::size_t>(number - 1);
        }

        /* Delete the selected mapset from the previous search list. */
        if (action == '-')
        {
            const std::vector<std::size_t>::iterator match =
                std::find(choices.begin(), choices.end(), choice);
            if (match == choices.end())
            {
                fprintf(stdout, "\n<%s> not found in search list\n\n",
                        mapset_name[choice].c_str());
                return -1;
            }
            choices.erase(match);
        }
        else
            choices.push_back(choice);
    }
    return selected ? 1 : 0;
}
