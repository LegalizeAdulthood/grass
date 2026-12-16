#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <vector>
#include "gis.h"
#include "local_proto.h"

int main (int argc, char *argv[])
{
	struct GModule *module;

    char *infile;
    char *outfile;

    int nrows;
    int ncols;
    int bpc;

    struct
    {
	struct Option *input, *output, *rows, *cols, *bpc;
    } parm;
    struct
    {
	struct Flag *q;
    } flag;

    G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Flips elevation data extracted from systems that retrieve "
		"data by rows from south to north.";

    parm.input = G_define_option();
    parm.input->key = "input";
    parm.input->type = TYPE_STRING;
    parm.input->required = YES;
    parm.input->description = "File to be flipped";

    parm.output = G_define_option();
    parm.output->key = "output";
    parm.output->type = TYPE_STRING;
    parm.output->required = YES;
    parm.output->description = "Output file";

    parm.rows = G_define_option();
    parm.rows->key = "rows";
    parm.rows->type = TYPE_INTEGER;
    parm.rows->required = YES;
    parm.rows->description = "Number of rows in the input file";
    parm.rows->options = "1-9999999";

    parm.cols = G_define_option();
    parm.cols->key = "cols";
    parm.cols->type = TYPE_INTEGER;
    parm.cols->required = YES;
    parm.cols->description = "Number of columns in the input file";
    parm.cols->options = "1-9999999";

    parm.bpc = G_define_option();
    parm.bpc->key = "bpc";
    parm.bpc->type = TYPE_INTEGER;
    parm.bpc->required = YES;
    parm.bpc->description = "Number of bytes per cell (ie, per data value)";
    {
      static char str[20];
      sprintf (str, "1-%zu", sizeof (CELL));
      parm.bpc->options = str;
    }

    flag.q = G_define_flag();
    flag.q->key = 'q';
    flag.q->description = "Run quietly";

    if (G_parser(argc, argv))
	exit(1);

    infile = parm.input->answer;
    outfile = parm.output->answer;
    scan_int(parm.rows, &nrows);
    scan_int(parm.cols, &ncols);
    scan_int(parm.bpc, &bpc);

/* open the files */
    std::ifstream input(infile, std::ios::binary);
    if (!input)
    {
        G_fatal_error("Cannot open input file <%s>", infile);
        return 1;
    }

/* output file must not exist */
    const std::size_t row_size = static_cast<std::size_t>(ncols) * bpc;
    std::vector<char> buffer(row_size);
    FILE *output = std::fopen(outfile, "wbx");
    if (!output)
    {
        std::perror(outfile);
        return 1;
    }

/* do the row reversal */
    const bool flipped = flip(input, output, nrows, buffer.data(), buffer.size());

/* close the files and leave */
    const bool closed = std::fclose(output) == 0;
    if (!flipped || !closed)
    {
        std::remove(outfile);
        G_fatal_error("Cannot flip rows from <%s> into <%s>", infile, outfile);
        return 1;
    }
    exit(0);
}

int scan_int (struct Option *parm, int *n)
{
    if (sscanf (parm->answer, "%d", n) != 1 || *n <= 0)
    {
	fprintf (stderr, "%s=%s - must be a positive number\n",
		parm->key, parm->answer);
	G_usage();
	exit(1);
    }

    return *n;
}
