#include <cstdlib>
#include <filesystem>
#include "gis_fd.h"
#define MAIN
#include "dma.h"
#include <fcntl.h>

int main (int argc, char *argv[])
{
	struct GModule *module;

    G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Extracts digital terrain elevation data (DTED - "
		"levels 1 and 2) produced and supplied by the Defense Mapping Agency "
		"(DMA) on 1/2-inch magnetic tapes.";

    if (!getargs(argc, argv))
	return usage();

    if (west <= east || north <= south)
    {
	error ("illegal region specified",0);
	return usage();
    }

    if (std::filesystem::exists(outname) || std::filesystem::exists(headname))
        G_fatal_error("DTED output file already exists");

    tapefd = gis_fd_open(tapename,O_RDONLY);
    if (tapefd < 0)
    {
	error (tapename,1);
	exit(1);
    }

    outfd = gis_fd_open(outname, O_WRONLY | O_CREAT | O_EXCL, 0666);
    if (outfd < 0)
    {
	error (outname,1);
	exit(1);
    }

    headfd = fopen(headname, "w");
    if (!headfd)
    {
        gis_fd_close(tapefd);
        gis_fd_close(outfd);
        remove(outname);
        G_fatal_error("Cannot create DTED header %s", headname);
    }

    const bool extracted = extract();
    if (headfd)
        fclose(headfd);
    gis_fd_close(tapefd);
    gis_fd_close(outfd);
    G_free(tapebuf);
    if (!extracted)
    {
        remove(headname);
        remove(outname);
    }
    return extracted ? EXIT_SUCCESS : EXIT_FAILURE;
}
