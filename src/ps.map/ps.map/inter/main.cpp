#include <stdlib.h>
#include <filesystem>
#include <string>
#include <string.h>
#include "gis.h"
#include "ps_map.h"

/*
int ncolors;
*/
int masking_on;
char *LOCATION;
char *MAPSET;
char *MASK;
char *recordfile;

int main (int argc, char *argv[])
{
    FILE *scriptfd, *out_fp;
    const std::string scriptfile = G_tempfile();
    char buf[256];
    std::string ps_outfile;
    int cf;
    int background;

    G_gisinit(argv[0]);

    recordfile = G_tempfile();
    if ((scriptfd = fopen(recordfile, "w")) != NULL)
    {
	fclose(scriptfd); /* use scriptfd as temp fd */
	scriptfd = NULL;
    }

    LOCATION = G_location();
    MAPSET   = G_mapset();
    MASK     = G_mask_info();

    masking_on = strcmp(MASK, "none") != 0;

    if ((scriptfd = fopen(scriptfile.c_str(), "w")) == NULL)
    {
	perror(scriptfile.c_str());
	exit(1);
    }

/*
    if (env = getenv("STARTPANEL"))
    {
	if (sscanf(env, "%d", &n) == 1 || n > 0)
	    fprintf(scriptfd, "startpanel %d\n", n);
	else
	{
	    fprintf (stdout,"WARNING: illegal STARTPANEL(%s) - ignored\n", env);
	    sleep(3);
	}
    }
    if (env = getenv("ENDPANEL"))
    {
	if (sscanf(env, "%d", &n) == 1 || n > 0)
	    fprintf(scriptfd, "endpanel %d\n", n);
	else
	{
	    fprintf (stdout,"WARNING: illegal ENDPANEL(%s) - ignored\n", env);
	    sleep(3);
	}
    }
*/


    newscreen(0);
    ask_header(scriptfd);
    cf = ask_cell(scriptfd);
    ask_vectors(scriptfd);
    ask_sites(scriptfd);
    ask_labels(scriptfd);
    newscreen(1);
    ask_scale(scriptfd);
    ask_grid(scriptfd);
    newscreen(1);
    ask_legend(scriptfd, cf);
    newscreen(1);
    background = ask_background(scriptfd);
    fprintf(scriptfd, "end\n");
    fclose(scriptfd);
    remove(recordfile);


    while (1)
    {
	fprintf (stdout,"\nenter name of PostScript output file: ");
        if (!fgets(buf, sizeof(buf), stdin))
        {
            remove(scriptfile.c_str());
            return EXIT_FAILURE;
        }
        G_chop(buf);
        if (strlen(buf) == 0)
	{
	    fprintf (stdout,"** no file selected **\n");
	    continue;
	}
        ps_outfile = buf;
        if ((out_fp = fopen(ps_outfile.c_str(), "w")) == NULL)
	{
	    fprintf (stdout,"\ncan't open %s\n", ps_outfile.c_str());
	    continue;
	}
        fclose(out_fp);
	break;
    }

    fprintf (stdout,"\n");
    if (yes("do you want to save the script file"))
    {
        fprintf(stdout, "\nenter name for script file: ");
        if (fgets(buf, sizeof(buf), stdin))
        {
            G_chop(buf);
            std::error_code problem;
            std::filesystem::copy_file(scriptfile, buf,
                                       std::filesystem::copy_options::overwrite_existing,
                                       problem);
            if (problem)
                G_warning("Cannot save the PostScript script to %s", buf);
        }
    }

    fprintf (stdout,"\n");
    hitreturn();

    const int status = PSmap(scriptfile.c_str(), ps_outfile.c_str(), background);
    return status;
}
