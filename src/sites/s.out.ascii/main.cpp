#include <stdlib.h>
#include <string.h>
#include "gis.h"
#include "site.h"

int main(int argc, char *argv[])
{
    char *mapset, *name;
    char ebuf[128], nbuf[128];
    Site *site;
    char *fs;
    int full, all, strip, n=0, s=0, d=0;
    RASTER_MAP_TYPE c=-1;
    char msg[200];
    FILE *fd;
    struct Cell_head window;
    struct GModule *module;
    struct
    {
	struct Flag *full, *all, *strip;
    } flag;
    struct
    {
	struct Option *input, *fs;
    } parm;

    G_gisinit (argv[0]);

    module = G_define_module();
    static char module_description[] = "Converts a GRASS site list file into an ASCII listing of "
                    "site locations and their descriptions.";
    module->description = module_description;
                    
    parm.input = G_define_option();
    static char input_key[] = "sites";
    parm.input->key = input_key;
    parm.input->type = TYPE_STRING;
    parm.input->required = YES;
    static char input_description[] = "name of a sites file to be output";
    parm.input->description = input_description;
    static char input_gisprompt[] = "old,site_lists,sites";
    parm.input->gisprompt = input_gisprompt;

    parm.fs = G_define_option();
    static char fs_key[] = "fs";
    parm.fs->key = fs_key;
    static char fs_key_desc[] = "character|space|tab";
    parm.fs->key_desc = fs_key_desc;
    parm.fs->type = TYPE_STRING;
    parm.fs->required = NO;
    static char fs_description[] = "Output field separator";
    parm.fs->description = fs_description;
    static char fs_answer[] = "space";
    parm.fs->answer = fs_answer;

    flag.all = G_define_flag();
    flag.all->key = 'a';
    static char all_description[] = "Output all sites (do not limit to current region)";
    flag.all->description = all_description;

    flag.full = G_define_flag();
    flag.full->key = 'd';
    static char full_description[] = "Include site attributes in the output";
    flag.full->description = full_description;

    flag.strip = G_define_flag();
    flag.strip->key = 'i';
    static char strip_description[] = "Include site attribute identifiers in the output";
    flag.strip->description = strip_description;

    if (G_parser(argc,argv))
	exit(1);
    all  = flag.all->answer;
    full = flag.full->answer;
    strip  = flag.strip->answer;

    if(strip)
	full = 1;

    name = parm.input->answer;
    char element[] = "site_lists";
    char any_mapset[] = "";
    mapset = G_find_file(element, name, any_mapset);
    if (mapset == NULL)
    {
	sprintf (msg, "sites file [%s] not found", name);
	G_fatal_error("%s", msg);
    }

    char space_separator[] = " ";
    char tab_separator[] = "\t";
    fs = parm.fs->answer;
    if (fs)
    {
	if(strcmp (fs, "space") == 0)
	    fs = space_separator;
	else if(strcmp (fs, "tab") == 0)
	    fs = tab_separator;
    }
    else
	fs = space_separator;

    if (!all)
	G_get_window (&window);
    fd = G_fopen_sites_old (name, mapset);
    if (fd == NULL)
    {
	sprintf (msg, "can't open sites file [%s]", name);
	G_fatal_error("%s", msg);
    }

    if (G_site_describe (fd, &n, &c, &s, &d)!=0)
      G_fatal_error("failed to guess format");
    site = G_site_new_struct (c, n, s, d);

    while (G_site_get (fd, site) == 0)
    {
	if (all || G_site_in_region (site, &window))
	{
	    if (!full)
            {
	      G_format_easting (site->east, ebuf, -1);
	      G_format_northing (site->north, nbuf, -1);
	      fprintf (stdout,"%s%s%s", ebuf, fs, nbuf);
              for (n = 0; n < site->dim_alloc; ++n)
              {
                sprintf (nbuf, "%.8f", site->dim[n]);
                G_trim_decimal (nbuf);
                fprintf (stdout,"%s%s", fs, nbuf);
              }
              fprintf (stdout,"\n");
            }
            else
	    {
	      char *str = G_site_format (site, fs, strip);
	      fprintf (stdout,"%s\n", str);
	      G_free(str);
	    }
	}
    }
    fclose (fd);
    exit(0);
}
