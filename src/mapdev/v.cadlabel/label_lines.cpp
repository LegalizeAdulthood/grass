#include <cstdlib>

#include "local_proto.h"

/***********************************************************************
** Code for labelling contour lines follows.
** The legacy implementation proposed using dig_get_cont_lines().
***********************************************************************/
static int next_line(const Map_info &map, int previous)
{
    const P_LINE &line = map.Line[std::abs(previous)];
    const int end = previous < 0 ? line.N1 : line.N2;
    const P_NODE &node = map.Node[end];
    if (node.n_lines > 2)
        fprintf(stderr, "Node #%d: %d lines intersect here\n", end, node.n_lines);
    if (node.n_lines != 2)
        return 0;

    return node.lines[0] == -previous ? node.lines[1] : node.lines[0];
}

void label_lines(const Map_info &map, int line, int category, std::vector<int> &categories)
{
    line = std::abs(line);
    categories[line] = category;
    for (const int start : {line, -line}) {
        int direction = start;
        while ((direction = next_line(map, direction)) != 0) {
            const int index = std::abs(direction);
            if (index == line)
                break;
            const P_LINE &feature = map.Line[index];
            if (feature.type != LINE && feature.type != AREA)
                break;

            /* Stop if the chain runs into another label. */
            if (categories[index] && categories[index] != category) {
                fprintf(stderr, "Label %d ran into label %d, Line %d\n",
                        category, categories[index], direction);
                break;
            }
            categories[index] = category;
        }
    }
}
