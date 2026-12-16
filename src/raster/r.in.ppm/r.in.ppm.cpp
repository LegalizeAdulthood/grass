
#include <stdio.h>
#include <stdlib.h>
#include <cerrno>
#include <string>
#include "config.h"
#include "gis.h"
#include "../pnm_header.h"

#ifdef HAVE_SPAWNVP
#include <process.h>
#elif defined(HAVE_UNISTD_H)
#include <sys/wait.h>
#include <unistd.h>
#endif

static int run_command(char *const arguments[])
{
#ifdef HAVE_SPAWNVP
    return static_cast<int>(_spawnvp(_P_WAIT, arguments[0], arguments));
#elif defined(HAVE_UNISTD_H)
    const pid_t child = fork();
    if (child < 0)
        return -1;
    if (child == 0) {
        execvp(arguments[0], arguments);
        _exit(127);
    }
    int status;
    pid_t waited;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited < 0 && errno == EINTR);
    return waited < 0 || !WIFEXITED(status) ? -1 : WEXITSTATUS(status);
#else
    return -1;
#endif
}

int
main(int argc, char *argv[])
{
	static const char color_codes[] = {'r', 'g', 'b'};
	static CELL i0 = 0, i1 = 255;
	static FCELL f0 = 0.0f, f1 = 1.0f;

	struct GModule *module;
	struct Option *inopt, *outopt;
	struct Flag *vflag, *fflag, *bflag, *cflag;
	int verbose, isfp, bands, composite;
	char *outname;
	struct Colors colors;
	FILE *infp;
	int maxval;
	int nrows, ncols;
	struct Cell_head cellhd, save;
	struct band {
		char outname[100];
		int outfd;
		void *xcell;
	} B[3];
	int row, col;
	int i;

	G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Converts a PPM image file to GRASS raster map(s).";

	inopt = G_define_option();
	inopt->key              = "input";
	inopt->type             = TYPE_STRING;
	inopt->required 	= YES;
	inopt->description      = "Name of existing PPM file.";

	outopt = G_define_option();
	outopt->key             = "output";
	outopt->type   		= TYPE_STRING;
	outopt->required        = YES;
	outopt->gisprompt	= "new,cell,raster";
	outopt->description     = "Name of new raster map(s).";

	vflag = G_define_flag();
	vflag->key              = 'v';
	vflag->description      = "Verbose.";

	fflag = G_define_flag();
	fflag->key              = 'f';
	fflag->description      = "Create floating-point maps (0.0 - 1.0).";

	bflag = G_define_flag();
	bflag->key              = 'b';
	bflag->description      = "Create separate red/green/blue maps.";

	cflag = G_define_flag();
	cflag->key              = 'c';
	cflag->description      = "Create composite color map.";

	if(G_parser(argc, argv))
		return 1;

	verbose   = vflag->answer;
	isfp      = fflag->answer;
	bands     = bflag->answer;
	composite = cflag->answer;

	if (!bands && !composite)
		G_fatal_error("Either -b or -c must be specified");

	infp = fopen(inopt->answer, "rb");
	if (!infp)
		G_fatal_error("Unable to open PPM file.");

	outname = outopt->answer;

	for (i = 0; i < 3; i++)
	{
		if (snprintf(B[i].outname, sizeof(B[i].outname), "%s.%c",
                             outname, color_codes[i]) >= static_cast<int>(sizeof(B[i].outname)))
                        G_fatal_error("Output raster name is too long");
                char any_mapset[] = "";
                char cell_element[] = "cell";
		if (!bands && G_find_file(cell_element, B[i].outname, any_mapset))
			G_fatal_error("Refusing to overwrite <%s.[rgb]> maps\n"
				      "Delete or rename them, or use '-b'",
				      outname);
	}

	G_init_colors(&colors);
	if (isfp)
		G_add_f_raster_color_rule(&f0,   0,   0,   0,
					  &f1, 255, 255, 255,
					  &colors);
	else
		G_add_c_raster_color_rule(&i0,   0,   0,   0,
					  &i1, 255, 255, 255,
					  &colors);

        const std::string magic = pnm_token(infp);
        if ((magic != "P3" && magic != "P6") ||
            !pnm_integer(infp, ncols) || !pnm_integer(infp, nrows) ||
            !pnm_integer(infp, maxval) || ncols <= 0 || nrows <= 0 ||
            maxval <= 0 || maxval > 65535)
            G_fatal_error("Invalid PPM header");
        const bool packed = magic == "P6";

	cellhd.rows = nrows;
	cellhd.cols = ncols;
	cellhd.proj = G_projection();
	cellhd.zone = G_zone();
	cellhd.ew_res = 1.0;
	cellhd.ns_res = 1.0;
	cellhd.south = 0.0;
	cellhd.north = (double) nrows;
	cellhd.west = 0.0;
	cellhd.east = (double) ncols;

    if (G_get_window(&save) < 0 || G_set_window(&cellhd) < 0)
        G_fatal_error("Unable to set the image region");
	G_set_cell_format(0);

	for (i = 0; i < 3; i++)
	{
		struct band *b = &B[i];

		b->outfd = isfp
			? G_open_fp_cell_new(b->outname)
			: G_open_cell_new(b->outname);
		if(b->outfd < 0)
			G_fatal_error("Unable to open output map.");

		b->xcell = isfp
			? (void *) G_allocate_f_raster_buf()
			: (void *) G_allocate_c_raster_buf();
	}

	for (row = 0; row < nrows; row++)
	{
        for (col = 0; col < ncols; ++col) {
            for (i = 0; i < 3; ++i) {
                int sample;
                if (packed) {
                    sample = fgetc(infp);
                    if (sample != EOF && maxval > 255) {
                        const int low = fgetc(infp);
                        sample = low == EOF ? EOF : sample * 256 + low;
                    }
                }
                else if (!pnm_integer(infp, sample))
                    sample = EOF;

                if (sample < 0 || sample > maxval) {
                    for (const band &channel : B)
                        G_unopen_cell(channel.outfd);
                    G_fatal_error("Invalid PPM sample on row %d", row + 1);
                }

                if (isfp)
                    static_cast<FCELL *>(B[i].xcell)[col] =
                        static_cast<FCELL>(sample) / maxval;
                else
                    static_cast<CELL *>(B[i].xcell)[col] = sample * 255 / maxval;
            }
        }

		for (i = 0; i < 3; i++)
			if (G_put_raster_row(B[i].outfd, B[i].xcell,
					     isfp ? FCELL_TYPE : CELL_TYPE) < 0)
				G_fatal_error("Error writing output map.");

		if (verbose)
			G_percent(row, nrows, 2);
	}

    for (const band &channel : B) {
        G_free(channel.xcell);
        if (G_close_cell(channel.outfd) < 0)
            G_fatal_error("Unable to close output map");
    }

	fclose(infp);

	if (verbose)
		fprintf(stderr, "Writing color tables\n");

	for (i = 0; i < 3; i++)
		if (G_write_colors(B[i].outname, G_mapset(), &colors) < 0)
			G_fatal_error("Unable to write color table.");

	G_free_colors(&colors);

	if (!composite)
		return 0;

	if (verbose)
		fprintf(stderr, "Generating composite layer\n");

    if (G_put_window(&cellhd) < 0)
        G_fatal_error("Cannot set region for r.composite");

    char command[] = "r.composite";
    char overwrite[] = "-o";
    std::string red = std::string("r_map=") + B[0].outname;
    std::string green = std::string("g_map=") + B[1].outname;
    std::string blue = std::string("b_map=") + B[2].outname;
    std::string output = std::string("output=") + outname;
    char *const composite_args[] = {command, overwrite, red.data(), green.data(),
                                    blue.data(), output.data(), nullptr};
    const int status = run_command(composite_args);
    if (G_put_window(&save) < 0)
        G_fatal_error("Cannot restore the original region");

    if (!bands) {
        char remove[] = "g.remove";
        std::string rasters = std::string("rast=") + B[0].outname + ',' +
                              B[1].outname + ',' + B[2].outname;
        char *const remove_args[] = {remove, rasters.data(), nullptr};
        if (run_command(remove_args) != 0)
            G_warning("Unable to remove intermediate color bands");
    }
    if (status != 0)
        G_fatal_error("r.composite failed");
    return 0;
}
