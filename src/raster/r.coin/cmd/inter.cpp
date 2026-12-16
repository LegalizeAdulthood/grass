#include <stdlib.h>
#include "coin.h"
#include "run_command.h"
#include <filesystem>
#include <string>

int interactive_version (void)
{
    int  cols;
    char key;
    char line[1024];
    char ans[80];

    setbuf(stderr,NULL);

    G_clear_screen();
    fprintf(stderr,"GIS Coincidence Tabulation Facility\n\n");

    fprintf(stderr,
"This utility will allow you to compare the coincidence of two map layers\n\n");

    mapset1 = G_ask_cell_old("Enter Name of Map Layer 1",map1name);
    if (!mapset1)
	    return 0;

    mapset2 = G_ask_cell_old("Enter Name of Map Layer 2",map2name);
    if (!mapset2)
	    return 0;

    make_coin(1);
    if (!check_report_size())
        return 0;


    while(1)
    {
	G_clear_screen();
	fprintf(stderr,
"The report can be made in one of 8 units.\n");
	fprintf(stderr,
"Please choose a unit by entering one of the following letter codes:\n");
	fprintf(stderr,"     'c': cells\n");
	fprintf(stderr,"     'p': percent cover of region\n");
	fprintf(stderr,"     'x': percent of '%s' category (column)\n",map1name);
	fprintf(stderr,"     'y': percent of '%s' category (row)\n",map2name);
	fprintf(stderr,"     'a': acres\n");
	fprintf(stderr,"     'h': hectares\n");
	fprintf(stderr,"     'k': square kilometers\n");
	fprintf(stderr,"     'm': square miles\n");
	fprintf(stderr,"\n");
	fprintf(stderr,"     'Q': quit\n");
	fprintf(stderr,"> ");

	*ans = 0;
	if (!G_getl(ans, sizeof(ans), stdin)) return 0;
	if(sscanf(ans,"%c",&key) != 1)
		continue;

	switch (key){
	case 'c':
	case 'p':
	case 'x':
	case 'y':
	case 'a':
	case 'h':
	case 'k':
	case 'm':
	    print_coin(key,80,1);
	    break;
	case 'Q': return 0;
	default: continue;
	}

        const char *pager = getenv("GRASS_PAGER");
        if (pager && *pager && run_command(pager, {pager, dumpname}) == 0) {
            /* The pager displayed the report. */
        }
        else {
            FILE *report = fopen(dumpname, "r");
            if (!report)
                G_fatal_error("Unable to read the formatted report");
            while (fgets(line, sizeof(line), report))
                fputs(line, stdout);
            fclose(report);
        }

	while(1)
	{
	    fprintf(stderr,"Do you wish to save this report in a file? (y/n) [n] ");
	    *ans = 0;
	    if (!G_getl(ans, sizeof(ans), stdin)) return 0;
	    G_strip (ans);
	    if(ans[0] != 'y' && ans[0] != 'Y') break;

	    fprintf(stderr,"Enter the file name\n> ");
	    if (!G_getl(line, sizeof(line), stdin)) return 0;
            G_strip(line);
            if (!*line)
                continue;
            std::filesystem::path destination(line);
            if (destination.is_relative())
                destination = std::filesystem::path(G_home()) / destination;
            std::error_code error;
            std::filesystem::copy_file(dumpname, destination,
                std::filesystem::copy_options::overwrite_existing, error);
            if (error)
                G_warning("Unable to save report to <%s>", destination.string().c_str());
            else
                fprintf(stderr, "Report saved in <%s>", destination.string().c_str());
	    fprintf(stderr,"\n");
	    break;
	}

	while(1)
	{
	    *ans = 0;
	    fprintf(stderr,"Do you wish to print this report? (y/n) [n] ");
	    if (!G_getl(ans, sizeof(ans), stdin)) return 0;
	    G_strip (ans);
	    if(ans[0] != 'y' && ans[0] != 'Y') break;

ask132:
	    fprintf(stderr,"Do you wish it printed in 80 or 132 columns?\n> ");
	    *ans = 0;
	    if (!G_getl(ans, sizeof(ans), stdin)) return 0;
	    G_strip (ans);
	    if(sscanf(ans,"%d",&cols) != 1) goto ask132;
	    if(cols == 132) print_coin(key,132,1);
	    else if (cols != 80) goto ask132;
            if (run_command("lpr", {"lpr", dumpname}) != 0)
                G_warning("Unable to print report");
	    break;
	}

	do
	{
	    fprintf(stderr,
"Do you wish to run this report with a different unit of measure? (y/n) [y] ");
	    *ans = 0;
	}
	while(!G_getl(ans, sizeof(ans), stdin) && !feof(stdin));
	G_strip (ans);
	if (*ans == 'n' || *ans == 'N') break;
    }

    return 0;
}
