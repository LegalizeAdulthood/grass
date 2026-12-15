/* parser support by Bob Covill, Tekmap 2001
 * <bcovill@tekmap.ns.ca>
 */

#include "imagery.h"
#include "local_proto.h"
#include <stdlib.h>
#include <string.h>
#include "gis.h"

static char title[80];

int
main (int argc, char *argv[])
{
    char *group;
    char *subgroup = NULL;
    char **rasters;
    int k = 0;

    struct Option *grp, *rast, *sgrp;
    struct Flag *r;
    struct GModule *module;

    G_gisinit (argv[0]);

	module = G_define_module();
	static char module_description[] = "An imagery function that creates and edits groups and subgroups "
	"of imagery files. The interactive version provides extended "
	"functionality.";
	module->description = module_description;

/* Get Args */
grp = G_define_option();
static char grp_key[] = "group";
grp->key = grp_key;
grp->type            =  TYPE_STRING;
grp->required        =  YES;
static char grp_gisprompt[] = "old,group,group";
grp->gisprompt = grp_gisprompt;
static char grp_description[] = "Name of imagery group";
grp->description = grp_description;

sgrp = G_define_option();
static char sgrp_key[] = "subgroup";
sgrp->key = sgrp_key;
sgrp->type            =  TYPE_STRING;
sgrp->required        =  NO;
static char sgrp_gisprompt[] = "old,group,group";
sgrp->gisprompt = sgrp_gisprompt;
static char sgrp_description[] = "Name of imagery sub-group";
sgrp->description = sgrp_description;

rast= G_define_option();
static char rast_key[] = "input";
rast->key = rast_key;
rast->type            =  TYPE_STRING;
rast->required        =  NO;
rast->multiple        = YES;
static char rast_gisprompt[] = "old,cell,raster";
rast->gisprompt = rast_gisprompt;
static char rast_description[] = "Name of raster(s) to include in group";
rast->description = rast_description;

r = G_define_flag();
r->key              = 'r';
static char r_description[] = "Remove selected files from specified group";
r->description = r_description;

if (G_parser (argc, argv))
exit (-1);

G_strip(grp->answer);
group = grp->answer;

if (sgrp->answer) {
/* Get sub-group */
G_strip(sgrp->answer);
subgroup = sgrp->answer;
}

/* Determine number of files to include */
while (rast->answers && rast->answers[k])
	k++;

rasters = rast->answers;

I_location_info (title, argv[0]);

if (r->answer) {
	/* Remove files from Group */
	if ( I_find_group (group) == 0)
	G_fatal_error("Specified group does not exist ... Exiting");
		if (sgrp->answer) {
		fprintf(stderr, "Removing files from subgroup ...\n");
		remove_subgroup_files (group, subgroup, rasters, k);
		} else {
		fprintf(stderr, "Removing files from group ...\n");
		remove_group_files (group, rasters, k);
		}
	} else {
		/* Create or update Group REF */
		if ( I_find_group (group) == 0) {
		fprintf (stderr, "group %s - does not yet exist...\n", group);
		fprintf (stderr, "Creating new group %s\n", group);
	}
	if (sgrp->answer) {
	fprintf(stderr, "Adding files to sub-group\n");
	add_or_update_subgroup (group, subgroup, rasters, k);
	} else {
	fprintf(stderr, "Adding files to group\n");
	add_or_update_group (group, rasters, k);
	}
}

return 0;
}

static void add_rasters(struct Ref *reference, char **rasters, int count)
{
    for (int index = 0; index < count; index++) {
        char name[512], requested_mapset[512];
        char *raster = rasters[index];
        /* Parse out mapset */
        if (G_name_is_fully_qualified(raster, name, requested_mapset))
            raster = name;

        char any_mapset[] = "";
        char *mapset = G_find_cell2(raster, raster == name ? requested_mapset : any_mapset);
        if (mapset == NULL)
            G_fatal_error("Unable to find raster <%s>", rasters[index]);

        fprintf(stderr, "Adding raster map %s\n", raster);
        bool duplicate = false;
        /* Go through existing files to check for duplicates */
        for (int previous = 0; previous < reference->nfiles; previous++) {
            if (strcmp(raster, reference->file[previous].name) == 0 &&
                strcmp(mapset, reference->file[previous].mapset) == 0) {
                fprintf(stderr, "Raster map <%s> exists in group\n", raster);
                fprintf(stderr, "Skipping <%s>...\n", raster);
                duplicate = true;
                break;
            }
        }
        if (!duplicate)
            I_add_file_to_group_ref(raster, mapset, reference);
    }
    fprintf(stderr, "Done.\n");
}

int add_or_update_group(char *group, char **rasters, int count)
{
    struct Ref reference;
    I_get_group_ref(group, &reference);
    add_rasters(&reference, rasters, count);
    I_put_group_ref(group, &reference);
    I_free_group_ref(&reference);
    return 0;
}

int add_or_update_subgroup(char *group, char *subgroup, char **rasters, int count)
{
    struct Ref reference;
    I_get_subgroup_ref(group, subgroup, &reference);
    add_rasters(&reference, rasters, count);
    I_put_subgroup_ref(group, subgroup, &reference);
    I_free_group_ref(&reference);
    return 0;
}

static void exclude_rasters(const struct Ref &source, struct Ref *remaining,
                            char **rasters, int count, const char *kind)
{
    I_init_group_ref(remaining);
    for (int current = 0; current < source.nfiles; current++)
    {
        bool excluded = false;
        /* Parse through supplied rasters */
        for (int index = 0; index < count; index++)
        {
            char name[512], mapset[512];
            const char *input_name = rasters[index];
            const char *input_mapset = G_mapset();
            /* Parse out mapset */
            if (G_name_is_fully_qualified(rasters[index], name, mapset))
            {
                input_name = name;
                input_mapset = mapset;
            }

            /* Match the raster name and mapset together. */
            if (strcmp(input_name, source.file[current].name) == 0 &&
                strcmp(input_mapset, source.file[current].mapset) == 0)
            {
                fprintf(stderr, "Found file %s@%s in %s\n", input_name, input_mapset, kind);
                excluded = true;
                break;
            }
        }
        if (!excluded)
            I_add_file_to_group_ref(source.file[current].name, source.file[current].mapset, remaining);
    }
}

int remove_group_files(char *group, char **rasters, int count)
{
    struct Ref source, remaining;
    I_get_group_ref(group, &source);
    exclude_rasters(source, &remaining, rasters, count, "Group");
    fprintf(stderr, "Done ... Put group ref\n");
    I_put_group_ref(group, &remaining);
    I_free_group_ref(&source);
    I_free_group_ref(&remaining);
    return 0;
}

int remove_subgroup_files(char *group, char *subgroup, char **rasters, int count)
{
    struct Ref source, remaining;
    I_get_subgroup_ref(group, subgroup, &source);
    exclude_rasters(source, &remaining, rasters, count, "Sub-Group");
    fprintf(stderr, "Done ... Put subgroup ref\n");
    I_put_subgroup_ref(group, subgroup, &remaining);
    I_free_group_ref(&source);
    I_free_group_ref(&remaining);
    return 0;
}
