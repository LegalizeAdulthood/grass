#include "gis.h"
#include "byte.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <vector>
#include <config.h>
#ifdef HAVE_IO_H
#include <fcntl.h>
#include <io.h>
#endif

int bytecount = 0;
static int file_cpy(FILE *from, FILE *to);

int
main (int argc, char *argv[])
{
	char *input;
	char *output;
	char title[50]{};
	int cf;
	FILE *fd;
	struct Cell_head cellhd{};
	CELL max = 0;
	struct Colors colors;
	struct History history;
	int row;
	int nrows, ncols;
	int i, primary;
	struct
	{
		struct Option *input, *output;
	} parm;
	struct Flag *s2nd;
	struct Flag *keephead;
	struct GModule *module;

	G_gisinit (argv[0]);

	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Import digitial orthophotographs into GRASS raster map";

	parm.input = G_define_option();
	parm.input->key = "input";
	parm.input->type = TYPE_STRING;
	parm.input->required = YES;
	parm.input->description = "Digital OQ file to be imported";

	parm.output = G_define_option();
	parm.output->key = "output";
	parm.output->type = TYPE_STRING;
	parm.output->required = YES;
	parm.output->description = "Name for resultant raster map";
	parm.output->gisprompt = "any,cell,raster";

	s2nd = G_define_flag();
	s2nd->key = 's';
	s2nd->description = "use secondary datum";

	keephead = G_define_flag();
	keephead->key = 'h';
	keephead->description = "keep head";


	if (G_parser(argc,argv))
		exit(1);
	input = parm.input->answer;
	output = parm.output->answer;
	if (s2nd->answer)
		primary = 0;
	else
		primary = 1;

	std::unique_ptr<FILE, decltype(&fclose)> source(nullptr, fclose);
	std::unique_ptr<char, decltype(&G_free)> temporary(nullptr, G_free);
	if (strcmp("-", input) == 0) {
#ifdef HAVE_IO_H
		if (_setmode(_fileno(stdin), _O_BINARY) == -1)
			G_fatal_error("Cannot set standard input to binary mode");
#endif
		temporary.reset(G_tempfile());
		source.reset(fopen(temporary.get(), "w+b"));
		if (!source || file_cpy(stdin, source.get()) < 0) {
			source.reset();
			std::remove(temporary.get());
			G_fatal_error("Cannot copy the DOQ stream");
		}
	}
	else
		source.reset(fopen(input, "rb"));
	fd = source.get();
	if (!fd)
		G_fatal_error("Cannot open DOQ file <%s>", input);
	if (!gethead(fd, &cellhd, primary, title)) {
		source.reset();
		if (temporary)
			std::remove(temporary.get());
		G_fatal_error("Invalid or truncated DOQ header");
	}

	G_strip (title);

	nrows = cellhd.rows;
if (keephead->answer){
	if (bytecount > std::numeric_limits<int>::max() - nrows)
		G_fatal_error("DOQ has too many rows");
	nrows += bytecount;
	cellhd.rows = nrows;
	rewind(fd);
	cellhd.north = cellhd.north + (bytecount * cellhd.ns_res);
}

	ncols = cellhd.cols;
	if(G_set_window (&cellhd) < 0)
		exit(3);

	if (nrows != G_window_rows())
	{
		fprintf (stderr, "OOPS: rows changed from %d to %d\n", nrows, G_window_rows());
		exit(1);
	}
	if (ncols != G_window_cols())
	{
		fprintf (stderr, "OOPS: cols changed from %d to %d\n", ncols, G_window_cols());
		exit(1);
	}

/********* Create uncomprssed file one byte per raster *********************/
	G_set_cell_format(0);
	cf = G_open_cell_new_uncompressed(output);
/************************************************************************/
	if (cf < 0)
		G_fatal_error("Cannot create raster <%s>", output);

	std::vector<CELL> cell(ncols);
	std::vector<unsigned char> bytes(ncols);
	for (row = 0; row < nrows; ++row) {
		if (fread(bytes.data(), 1, bytes.size(), fd) != bytes.size()) {
			G_unopen_cell(cf);
			source.reset();
			if (temporary)
				std::remove(temporary.get());
			G_fatal_error("Cannot read DOQ row %d", row);
		}
		for (i = 0; i < ncols; ++i) {
			cell[i] = bytes[i];
			if (max < cell[i])
				max = cell[i];
		}
		if (G_put_raster_row(cf, cell.data(), CELL_TYPE) < 0) {
			G_unopen_cell(cf);
			source.reset();
			if (temporary)
				std::remove(temporary.get());
			G_fatal_error("Cannot write raster row %d", row);
		}
	}
	source.reset();
	if (temporary)
		std::remove(temporary.get());
	if (G_close_cell(cf) < 0)
		return 1;

	fprintf (stderr, "CREATING SUPPORT FILES FOR %s\n", output);
	if (*title)
		G_put_cell_title (output, title);
	G_init_colors(&colors);
	G_make_grey_scale_colors(&colors,0,max);
	if (G_write_colors (output, G_mapset(), &colors) >= 0 )
                printf ("Color table for [%s] set to grey scale\n", output);
	char type[] = "raster";
	G_short_history(output, type, &history);
	snprintf(history.title, sizeof(history.title), "%s", title);
	if (G_write_history(output,&history) < 0)
		fprintf(stderr,"Error in writing history file\n");

	exit (0);
}

static int file_cpy(FILE *from, FILE *to)
{
	char buffer[BUFSIZ];
	size_t size;
	while ((size = fread(buffer, 1, sizeof(buffer), from)) > 0) {
		if (fwrite(buffer, 1, size, to) != size)
			return -1;
	}
	return ferror(from) || fflush(to) || fseek(to, 0, SEEK_SET) ? -1 : 0;
}
