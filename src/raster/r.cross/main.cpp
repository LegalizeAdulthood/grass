#define GLOBAL
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <cstdint>
#include <string>
#include "glob.h"
#include "local_proto.h"

static int cmp(const void *left, const void *right);

int
main (int argc, char *argv[])
{
    int fd[NFILES];
    int outfd;
    int i;
    char *name;
    char *output;
    char *mapset;
    int verbose, non_zero;
    struct Range range;
    CELL ncats;
    int64_t max_cats = 0;
    int primary = 0;
    struct Categories pcats;
    struct Colors pcolr;
    CELL result;
	struct GModule *module;
    struct
    {
	struct Option *input, *output;
    } parm;
    struct
    {
	struct Flag *q, *z;
    } flag;

    G_gisinit (argv[0]);

/* Define the different options */

	module = G_define_module();
	module->description =
		"Creates a cross product of the category values from "
		"multiple raster map layers.";

    parm.input = G_define_option() ;
    parm.input->key        = "input";
    parm.input->type       = TYPE_STRING;
    parm.input->required   = YES;
    parm.input->multiple   = YES;
    parm.input->gisprompt  = "old,cell,raster" ;
    char description[60];
    snprintf(description, sizeof(description), "Names of 2-%d input raster maps", NFILES);
    parm.input->description = description;

    parm.output = G_define_option() ;
    parm.output->key        = "output";
    parm.output->type       = TYPE_STRING;
    parm.output->required   = YES;
    parm.output->description= "Name of the resulting map";
    parm.output->gisprompt  = "new,cell,raster" ;

/* Define the different flags */

    flag.q = G_define_flag() ;
    flag.q->key         = 'q' ;
    flag.q->description = "Quiet" ;

    flag.z = G_define_flag() ;
    flag.z->key         = 'z' ;
    flag.z->description = "Non-zero data only" ;

    if (G_parser(argc, argv))
	exit (1);

    nrows = G_window_rows();
    ncols = G_window_cols();

    nfiles = 0;
    verbose = 1;
    non_zero = 0;


    verbose  = (! flag.q->answer);
    non_zero = flag.z->answer;

    for (nfiles = 0; name = parm.input->answers[nfiles]; nfiles++)
    {
        if (nfiles >= NFILES)
            G_fatal_error("More than %d input rasters are not allowed", NFILES);
        char any_mapset[] = "";
        mapset = G_find_cell2(name, any_mapset);
        if (!mapset)
            G_fatal_error("Raster <%s> not found", name);
        names[nfiles] = name;
        fd[nfiles] = G_open_cell_old (name, mapset);
        if (fd[nfiles] < 0)
            exit(1);
        if (G_read_range(name, mapset, &range) < 0)
            G_fatal_error("Unable to read category range for <%s>", name);
        CELL low, high;
        G_get_range_min_max(&range, &low, &high);
        const int64_t categories = G_is_c_null_value(&low) ? 0 :
            static_cast<int64_t>(high) - low;

        if (nfiles == 0 || categories > max_cats)
        {
            primary = nfiles;
            max_cats = categories;
        }
    }

    if (nfiles <= 1)
    {
	fprintf(stderr, "ERROR ** must specify 2 or more input maps **\n");
	G_usage();
	exit (-1);
    }
    output = parm.output->answer;
    outfd = G_open_cell_new (output);

    if (outfd < 0)
	exit(1);

    std::string title = std::string("Cross of ") + names[0];
    for (i = 1; i < nfiles - 1; ++i)
        title += std::string(", ") + names[i];
    title += std::string(" and ") + names[i];
    G_init_cats(0, title.data(), &pcats);

/* first step is cross product, but un-ordered */
    result = cross (fd, verbose, non_zero, primary, outfd);

/* print message STEP mesage */
    if (verbose)
    {
	fprintf (stderr, "%s: STEP 2 ...",G_program_name());
	fflush (stderr);
    }

/* now close all files */
    for (i = 0; i < nfiles; i++)
	G_close_cell (fd[i]);
    if (G_close_cell(outfd) < 0)
        G_fatal_error("Unable to close cross-classified raster");
    if (result <= 0) {
        G_free(reclass[0].cat);
        G_free(reclass);
        G_free_cats(&pcats);
        return 0;
    }


/* build the renumbering/reclass and the new cats file */
    qsort(reclass + 1, result, sizeof(RECLASS), cmp);
    table = (CELL *) G_calloc (result+1, sizeof(CELL));
    for (i = 0; i < nfiles; ++i) {
        char any_mapset[] = "";
        mapset = G_find_cell(names[i], any_mapset);
        if (G_read_cats(names[i], mapset, &labels[i]) < 0)
            G_init_cats(0, title.data(), &labels[i]);
    }

    for (ncats = 0; ncats <= result; ncats++)
    {
	table[reclass[ncats].result] = ncats;
	set_cat(ncats, reclass[ncats].cat, &pcats);
        G_free(reclass[ncats].cat);
    }

    G_free(reclass);
    for (i = 0; i < nfiles; i++)
	G_free_cats (&labels[i]);

    if (verbose)
	fprintf (stderr, "\n");

/* reopen the output cell for reading and for writing */
    fd[0] = G_open_cell_old (output, G_mapset());
    outfd = G_open_cell_new (output);

    if (fd[0] < 0 || outfd < 0)
        G_fatal_error("Unable to reopen cross-classified raster");
    renumber(fd[0], outfd, verbose);
    G_free(table);

    if (verbose)
	fprintf (stderr, "Creating support files for %s\n", output);
    G_close_cell (fd[0]);
    G_close_cell (outfd);
    G_write_cats (output, &pcats);
    G_free_cats (&pcats);
    if (result > 0)
    {
	G_make_random_colors (&pcolr, (CELL) 1, result);
	G_write_colors(output, G_mapset(), &pcolr);
        G_free_colors(&pcolr);
    }

    fprintf (stdout,"%ld categories\n", (long) result);
    exit(0);
}

static int cmp(const void *aa, const void *bb)
{
    const RECLASS *a = static_cast<const RECLASS *>(aa);
    const RECLASS *b = static_cast<const RECLASS *>(bb);
    int i;

    for (i = 0; i < nfiles; i++)
    {
	if (a->cat[i] < b->cat[i]) return -1;
	if (a->cat[i] > b->cat[i]) return 1;
    }
    return 0;
}
