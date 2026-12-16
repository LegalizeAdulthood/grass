/*  @(#)head_info.c	1.0  2/26/90  */
#include <cstdio>

#include "scs_gef.h"
#include "vask.h"

bool get_head_info(const struct dig_head &vector, GefHeader &header)
{
    std::snprintf(header.map_name, sizeof(header.map_name), "%.40s", vector.map_name);
    std::snprintf(header.organization, sizeof(header.organization), "USDA, SCS");
    std::snprintf(header.source_date, sizeof(header.source_date), "%.10s", vector.source_date);
    std::snprintf(header.data_type, sizeof(header.data_type), "SSURGO");
    header.orig_scale = vector.orig_scale;
    header.zone = vector.plani_zone;

    for (;;) {
        V_clear();
        V_line(1, "Provide the following information:");
        V_line(3, "Data Set Name");
        V_line(4, "Digitizing Scale        1:");
        V_line(5, "St.abbr. & Area Name");
        V_line(6, "Organization");
        V_line(7, "Date of Digitizing");
        V_line(8, "Data type (ie. SSURGO)");

        V_ques(header.map_name,     's', 3, 24, 42);
        V_ques(&header.orig_scale,  'l', 4, 26,  9);
        V_ques(header.area_name,    's', 5, 24, 32);
        V_ques(header.organization, 's', 6, 24, 32);
        V_ques(header.source_date,  's', 7, 24, 11);
        V_ques(header.data_type,    's', 8, 24, 17);
        V_intrpt_ok();
        if (!V_call())
            return false;
        V_clear();

        /* Check values. */
        if (*header.map_name && header.orig_scale > 0 && *header.area_name &&
            *header.organization && *header.source_date && *header.data_type)
            return true;

        fprintf(stderr, "\nA dataset, positive scale, area, organization, date, "
                        "and data type are required. Hit RETURN to continue.\n");
        char answer[64];
        if (!std::fgets(answer, sizeof(answer), stdin))
            return false;
    }
}
