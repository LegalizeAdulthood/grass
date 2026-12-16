#include "gis.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include "table.h"
#include "local_proto.h"

int readfile(char *devname, char *name)
{
    /** open the file $GISBASE/etc/Gcolortab/device/colortablename ******************/
    const std::filesystem::path directory =
        std::filesystem::path(G_gisbase()) / "etc" / "Gcolortab" / devname;
    const std::filesystem::path requested(name);
    if (requested != requested.filename())
        return -1;
    const std::filesystem::path palette = directory / requested;

    std::ifstream colors(palette);
    if (!colors) {
        fprintf(stdout, "Couldn't open %s for reading\n", palette.string().c_str());
        fprintf(stdout, "Available colortables for device %s:\n", devname);
        std::vector<std::string> names;
        std::error_code error;
        for (std::filesystem::directory_iterator it(directory, error), end;
             !error && it != end; it.increment(error)) {
            if (it->is_regular_file(error))
                names.push_back(it->path().filename().string());
        }
        std::sort(names.begin(), names.end());
        for (const std::string &entry : names)
            fprintf(stdout, "%s\n", entry.c_str());
        return -1;
    }

    /** read info in file *********************************************/
    std::string table_name, device_name, map_type;
    if (!(colors >> table_name >> device_name >> map_type >> clist.max_colors) ||
        clist.max_colors < 1 || clist.max_colors >= MAXCOLOR)
        return -1;
    snprintf(clist.table_name, sizeof(clist.table_name), "%s", table_name.c_str());
    snprintf(clist.dev_name, sizeof(clist.dev_name), "%s", device_name.c_str());
    snprintf(clist.type_map, sizeof(clist.type_map), "%s", map_type.c_str());

    for (int index = 0; index <= clist.max_colors; ++index) {
        if (!(colors >> clist.color_nums[index]))
            return -1;
    }
    std::string terminator;
    return colors >> terminator && terminator == "END" ? 1 : -1;
}
