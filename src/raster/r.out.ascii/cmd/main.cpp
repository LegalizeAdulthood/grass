#include <string.h>
#include "gis.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "localproto.h"

/*
 * $Id$
 *
 ****************************************************************************
 *
 * MODULE:     r.out.ascii
 * AUTHOR(S):  Michael Shapiro
 *             Markus Neteler: added SURFER support
 *             Roger Miller added MODFLOW support and organization
 * PURPOSE:    r.out.ascii: writes ASCII GRID file
 * COPYRIGHT:  (C) 2000 by the GRASS Development Team
 *
 *             This program is free software under the GNU General Public
 *   	    	License (>=v2). Read the file COPYING that comes with GRASS
 *   	    	for details.
 *
 *****************************************************************************/

int main(int argc, char *argv[])
{
    RASTER_MAP_TYPE out_type, map_type;
    char *name; 
    char *mapset;
    char *null_str;
    char surfer_null_str[13]={"1.70141e+038"};
    int fd;
    int nrows, ncols, dp, width;
    int do_stdout,rc;
    FILE *fp;
    struct GModule *module;
    struct
    {
	struct Option *map ;
	struct Option *output ;
	struct Option *dp ;
        struct Option *width ;
	struct Option *null ;
    } parm;
    struct
    {
        struct Flag *noheader;
        struct Flag *surfer;
        struct Flag *modflow;
        struct Flag *int_out;
    } flag;

    G_gisinit(argv[0]);

    module = G_define_module();
    static char module_description[] = "Converts a raster map layer into an ASCII text file.";
    module->description = module_description;

/* Define the different options */

    parm.map = G_define_option() ;
    static char map_key[] = "input";
    parm.map->key = map_key;
    parm.map->type       = TYPE_STRING;
    parm.map->required   = YES;
    static char map_gisprompt[] = "old,cell,raster";
    parm.map->gisprompt = map_gisprompt;
    static char map_description[] = "Name of an existing raster map";
    parm.map->description = map_description;

    parm.output = G_define_option() ;
    static char output_key[] = "output";
    parm.output->key = output_key;
    parm.output->type       = TYPE_STRING;
    parm.output->required   = NO;
    static char output_gisprompt[] = "any,cell,raster";
    parm.output->gisprompt = output_gisprompt;
    static char output_description[] = "Name of an output ASCII grid map (use out=- for stdout)";
    parm.output->description = output_description;

    parm.dp = G_define_option() ;
    static char dp_key[] = "dp";
    parm.dp->key = dp_key;
    parm.dp->type       = TYPE_INTEGER;
    parm.dp->required   = NO;
    static char dp_description[] = "Number of significant digits (floating point only)";
    parm.dp->description = dp_description;

    parm.width = G_define_option() ;
    static char width_key[] = "width";
    parm.width->key = width_key;
    parm.width->type       = TYPE_INTEGER;
    parm.width->required   = NO;
    static char width_description[] = "Number of values printed before wrapping a line";
    parm.width->description = width_description;

    parm.null = G_define_option() ;
    static char null_key[] = "null";
    parm.null->key = null_key;
    parm.null->type       = TYPE_STRING;
    parm.null->required   = NO;
    static char null_answer[] = "*";
    parm.null->answer = null_answer;
    static char null_description[] = "String to represent null cell (GRASS grid only)";
    parm.null->description = null_description;

    flag.noheader = G_define_flag();
    flag.noheader->key = 'h';
    static char noheader_description[] = "Suppress printing of header information";
    flag.noheader->description = noheader_description;

    flag.surfer = G_define_flag();
    flag.surfer->key = 's';
    static char surfer_description[] = "Write SURFER (Golden Software) ASCII grid";
    flag.surfer->description = surfer_description;

    flag.modflow = G_define_flag();
    flag.modflow->key = 'M';
    static char modflow_description[] = "Write MODFLOW (USGS) ASCII array";
    flag.modflow->description = modflow_description;

    flag.int_out = G_define_flag();
    flag.int_out->key = 'i';
    static char int_out_description[] = "Force output of integer values";
    flag.int_out->description = int_out_description;

    if (G_parser(argc, argv))
       	exit (-1);

    if(parm.dp->answer)
    {
        if(sscanf(parm.dp->answer,"%d",&dp)!=1)
           G_fatal_error("failed to interpret dp as an integer\n");
        if(dp>20 || dp < 0)
           G_fatal_error("dp has to be from 0 to 20\n");
    }

    width=10;
    if(parm.width->answer)
    {
        if(sscanf(parm.width->answer,"%d",&width)!=1)
            G_fatal_error("failed to interpret width as an integer\n");
    }

    null_str = parm.null->answer;

    if (flag.surfer->answer && flag.noheader->answer)
    	G_fatal_error("Both -s and -h doesn't make sense.");

    if (flag.surfer->answer && flag.modflow->answer)
        G_fatal_error("Use -M or -s, not both.");

    name = parm.map->answer;
    char any_mapset[] = "";
    mapset = G_find_cell2(name, any_mapset);

    map_type = G_raster_map_type(name, mapset);
    if(!flag.int_out->answer)
	 out_type = map_type;
    else out_type = CELL_TYPE;

    if(!parm.dp->answer)
    {
        dp=6;
        if(out_type==DCELL_TYPE)dp=16;
    }

    if (mapset == NULL)
    {
        G_fatal_error ("Cell file [%s] not found\n",name);
    }

    nrows = G_window_rows();
    ncols = G_window_cols();

/* open ascii file for writing or use stdout */
    if(parm.output->answer && strcmp("-",parm.output->answer)!=0)
    {
        if(NULL == (fp = fopen(parm.output->answer, "w")))
           G_fatal_error("Not able to open file [%s]", parm.output->answer);
    }
    else
       fp = stdout;

/* open raster file */
    fd = G_open_cell_old (name, mapset);
    if (fd < 0)
        exit(1);

/* process the requested output format */
    if (flag.surfer->answer)
    {
        if(!flag.noheader->answer)
        {
            if(writeGSheader(fp,name,mapset))
               G_fatal_error ("Can't read fp range for [%s]\n",name);
        }
        rc=write_GSGRID(fd,fp,nrows,ncols,out_type,dp,surfer_null_str,width);
    }
    else if (flag.modflow->answer)
    {
        if(!flag.noheader->answer)writeMFheader(fp,dp,width,out_type);
        rc=write_MODFLOW(fd,fp,nrows,ncols,out_type,dp,width);
    }
    else
    {
        if(!flag.noheader->answer)writeGRASSheader(fp);
        rc=write_GRASS(fd,fp,nrows,ncols,out_type,dp,null_str);
    }
    if(rc)
    {
        G_fatal_error("Read failed at row [%d]\n",rc);
    }
  
/* tidy up and go away */
    G_close_cell(fd);
    fclose(fp);
    exit(0);
}
