#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <memory>
#include <stdexcept>
#include <string>
#include "gis.h"
#include "site.h"
#include "cell_site.h"
#include "univar.h"
#include "site_file.h"

#define  STAT_NONE -1
#define  STAT_M     0
#define  STAT_S     1
#define  STAT_CV    2
#define  STAT_SKW   3
#define  STAT_KUR   4
#define  STAT_MSE   5
#define  STAT_MAV   6
#define  STAT_MIN   7
#define  STAT_Q1    8
#define  STAT_MED   9
#define  STAT_Q3   10
#define  STAT_MAX  11
#define  STAT_SUM  12
#define  STAT_N    13
#define  STAT_ALL  14

static const char stat_keys[STAT_ALL][4] = {
    "m","s","cv","skw","kur","mse","mav","min","q1","med","q3","max","sum","n"
};

static int stat_order[] = {
    STAT_M, STAT_S, STAT_CV, STAT_SKW, STAT_KUR, STAT_MSE, STAT_MAV,
    STAT_MIN, STAT_Q1, STAT_MED, STAT_Q3, STAT_MAX, STAT_SUM, STAT_N};

static int
setup_report_stats (char **answers)
{
    int count = 0;
    if (answers != NULL && *answers != NULL) {
        int i;
        for (i = 0; i < STAT_ALL; i++) {
            stat_order[i] = STAT_NONE;
        }
        do {
            if (count >= STAT_ALL)
                throw std::runtime_error("Too many statistics to report");
            for (i = 0; i < STAT_ALL; i++) {
                if (!strcmp(stat_keys[i], *answers)) {
                    stat_order[count++] = i;
                    break;
                }
            }
            if (i == STAT_ALL)
                G_fatal_error ("statistic '%s' argument is invalid", *answers);
        } while (NULL != *(++answers));
    }
    else {
        count = STAT_ALL;
    }
    return count;
}

static void
write_report_stats (Site *theSite, UNIV *stats,
                    int row, int col,
                    struct Cell_head *window, FILE *outfile)
{
    int i;

    theSite->ccat = stats->n;
    for (i = 0; i < STAT_ALL && stat_order[i] >= 0; i++) {
        switch (stat_order[i]) {
            case STAT_M:
                theSite->dbl_att[i] = stats->m; break;
            case STAT_S:
                theSite->dbl_att[i] = stats->s; break;
            case STAT_CV:
                theSite->dbl_att[i] = stats->cv; break;
            case STAT_SKW:
                theSite->dbl_att[i] = stats->skw; break;
            case STAT_KUR:
                theSite->dbl_att[i] = stats->kur; break;
            case STAT_MSE:
                theSite->dbl_att[i] = stats->mse; break;
            case STAT_MAV:
                theSite->dbl_att[i] = stats->mav; break;
            case STAT_MIN:
                theSite->dbl_att[i] = stats->min; break;
            case STAT_Q1:
                theSite->dbl_att[i] = stats->q1; break;
            case STAT_MED:
                theSite->dbl_att[i] = stats->med; break;
            case STAT_Q3:
                theSite->dbl_att[i] = stats->q3; break;
            case STAT_MAX:
                theSite->dbl_att[i] = stats->max; break;
            case STAT_SUM:
                theSite->dbl_att[i] = stats->sum; break;
            case STAT_N:
                /* TODO: n is INT and not dbl. But then it must go into the
                         first position due to the site_list column/type order */
                theSite->dbl_att[i] = stats->n; break;
            default:
                G_fatal_error ("%s:%s:%d: programmer error in output ordering",
                                __FILE__, "write_report_stats", __LINE__);
                break;
        }
    }
    theSite->north = G_row_to_northing ((double)row + 0.5, window);
    theSite->east  = G_col_to_easting  ((double)col + 0.5, window);
    G_site_put (outfile, theSite);
}

static void write_site_head(const char *input, const char *mapset,
                            const char *stats, int field, int samplesize,
                            SiteFile &output)
{
    std::string description = std::string("s.cellstats input=") + input + "@" + mapset;
    if (stats)
        description += std::string(" stats=") + stats;
    description += " field=" + std::to_string(field) + " min=" + std::to_string(samplesize);

    DateTime now{};
    TimeStamp timestamp{};
    datetime_get_local_time(&now);
    G_set_timestamp(&timestamp, &now);
    output.write_header(description, &timestamp);
}

int main (int argc, char *argv[])
{
    char             *mapset     = NULL;
    int               attrib     = -1;
    FILE             *outfile    = NULL;
    Cell_Site        *cs_array   = NULL;
    struct Cell_head  window;
    Site_Counts       counter    = {0,0};
    int               ones_cnt   = 0;
    int               ndbls      = 0;
    int               quiet      = NO;
    int               samplesize;
    int               sites_skipped = 0;
    struct GModule   *module;
    struct {
        struct Flag *quiet;
    } flag;
    struct {
        struct Option *input;
        struct Option *attrib;
        struct Option *output;
        struct Option *mincnt;
        struct Option *stats;
    } option;

    G_gisinit (argv[0]);

    module                      = G_define_module();
    module->description         = "Calculate statistics for sites within each "
                                  "cell of the current region";

    flag.quiet                  = G_define_flag();
    flag.quiet->key             = 'q';
    flag.quiet->description     = "run quietly";

    option.input                = G_define_option();
    option.input->key           = "input";
    option.input->required      = YES;
    option.input->type          = TYPE_STRING;
    option.input->description   = "name of input sites file";
    option.input->gisprompt     = "old,site_lists,sites,input";

    option.output               = G_define_option();
    option.output->key          = "output";
    option.output->required     = NO;
    option.output->type         = TYPE_STRING;
    option.output->description  = "name of output sites file";
    option.output->gisprompt    = "new,site_lists,sites";

    option.attrib               = G_define_option();
    option.attrib->key          = "field";
    option.attrib->required     = NO;
    option.attrib->type         = TYPE_INTEGER;
    option.attrib->description  = "field index for double attribute";
    option.attrib->answer       = "1";

    option.mincnt               = G_define_option();
    option.mincnt->key          = "min";
    option.mincnt->required     = NO;
    option.mincnt->type         = TYPE_INTEGER;
    option.mincnt->description  = "minimum sample size per cell";
    option.mincnt->answer       = "1";

    option.stats                = G_define_option();
    option.stats->key           = "stats";
    option.stats->key_desc      = "stat";
    option.stats->required      = NO;
    option.stats->type          = TYPE_STRING;
    option.stats->multiple      = YES;
    option.stats->options       = "m,s,cv,skw,kur,mse,mav,min,q1,med,q3,max,sum,n";
    option.stats->description   = "report only selected statistics";

    if (G_parser(argc,argv))
        exit(EXIT_FAILURE);

    G_get_window (&window);

    if (flag.quiet->answer) quiet = YES;

    if (NULL == (mapset = G_find_file("site_lists", option.input->answer, "")))
        G_fatal_error ("sites file '%s' not found", option.input->answer);

    const std::unique_ptr<FILE, decltype(&fclose)> infile(
        G_fopen_sites_old(option.input->answer, mapset), fclose);
    if (!infile)
        G_fatal_error("Cannot open sites file '%s@%s'", option.input->answer, mapset);

    attrib = atoi(option.attrib->answer);
    if (attrib < 1)
        G_fatal_error("Field index must be positive");
    --attrib;

    samplesize = atoi(option.mincnt->answer);
    if (samplesize < 1)
        G_fatal_error("Minimum sample size must be positive");

    try
    {
        ndbls = setup_report_stats(option.stats->answers);
        counter = CS_Make_Index(infile.get(), attrib, &window, &cs_array);
        const std::unique_ptr<Cell_Site, decltype(&G_free)> cells(cs_array, G_free);
        if (counter.count < 0)
            throw std::runtime_error("Cannot index sites for cell statistics");

        std::unique_ptr<SiteFile> output;
        outfile = stdout;
        if (option.output->answer)
        {
            if (G_find_file2("site_lists", option.output->answer, G_mapset()))
                throw std::runtime_error("Output sites list already exists");
            output = std::make_unique<SiteFile>(option.output->answer);
            outfile = output->stream();
        }

        if (counter.count == 0)
        {
            if (!quiet)
                G_warning("No sites in the current region");
            if (output)
                output->publish();
            return EXIT_SUCCESS;
        }

        const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
            G_site_new_struct(CELL_TYPE, 2, 0, ndbls), G_site_free_struct);
        if (!site)
            throw std::runtime_error("Cannot allocate a site record");

        if (output)
            write_site_head(option.input->answer, mapset, option.stats->answer,
                            attrib + 1, samplesize, *output);
        int stop;
        for (int start = 0; start < counter.count; start = stop)
        {
            const int row = cs_array[start].row;
            const int col = cs_array[start].col;
            for (stop = start; stop < counter.count && cs_array[stop].row == row &&
                 cs_array[stop].col == col; ++stop)
                ;
            const int size = stop - start;
            if (size == 1)
                ++ones_cnt;
            if (size < samplesize)
                sites_skipped += size;
            else
            {
                UNIV stats = univariate(&cs_array[start], size);
                write_report_stats(site.get(), &stats, row, col, &window, outfile);
            }
        }
        if (output)
            output->publish();
        else if (fflush(stdout) == EOF || ferror(stdout))
            throw std::runtime_error("Cannot write site statistics");
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }

    if (!quiet) {
        if (ones_cnt > 0)
            fprintf(stderr, "\n*** Counted %d statistics calculated with a "
               "sample size of one.\n    The standard deviation, "
               "coefficient of variation, skewness and kurtosis\n"
               "    are invalid for those sites (category = 1).\n\n",
               ones_cnt);

        fprintf(stderr, "Number of input sites                      : %lld\n"
               "Sites in the region                        : %d\n"
               "Sites discarded due to minimum sample size : %d\n",
               static_cast<long long>(counter.count) + counter.discard, counter.count, sites_skipped);
    }

    return EXIT_SUCCESS;
}

