/* atl2dig2.c  01/21/92 */
/* Creates dig file in Grass format from ASCII file representing an
   ATLAS area, line or point file. */

#include "atlas.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "gis.h"
#include "Vect.h"

static char inbuf[2000];
static FILE *fp1, *dig, *jog;

int Vimport2(const char *inp, char *out)
{
	int x, y, z, n_read, np, on_line, count=0;
	char buf[100], buf1[100], *buf1p;
	struct dig_head d_head;
	double xpts[10000], ypts[10000], *xp, *yp;
	double Nmaxx = 0, Smaxx = 0, Emaxx = 0, Wmaxx = 0;
	int zone=99;

	std::string b1;
	int b3,b4,bs;

	struct Map_info Map;
	struct line_pnts *Points;

	if((jog=fopen("log","a"))==NULL)
	{	return(-1);
	}
	/*if(argc!=4){
		printf("ERROR - see log\n");
		fprintf(jog,"Usage: Vimport.atlas2 atlas_file dig_file\n");
		fprintf(jog,"%s\n",argv[2]);
		fprintf(jog,"******************************\n");
		return(-1);
	}*/
	if((fp1=fopen(inp,"r")) == NULL){
		printf("ERROR - see log\n");
		fprintf(jog,"File not found: %s\n",inp);
		fprintf(jog,"******************************\n");
		return(-1);
	}
	char *dig_name = out;
	fprintf(jog,"%s START Vimport.atlas2\n",out);

	/*G_ask_any("NEW DIG FILE", dig_name, "dig", "DIG",1);*/
	if(G_find_file2("dig", dig_name, G_mapset()))
	{	/*G_fatal_error(" Digit file already exists",dig_name);*/
		printf("ERROR - see log\n");
		fprintf(jog,"Digit file already exists %s\n",dig_name);
		fprintf(jog,"******************************\n");
		return(-1);
	}
	if(Vect_open_new(&Map, dig_name) != 1)
	{	/*G_fatal_error(" Can't create new dig file");*/
		printf("ERROR - see log\n");
		fprintf(jog,"Can't create new dig file %s\n",dig_name);
		fprintf(jog,"******************************\n");
		return(-1);
	}
/*	dig_write_head_binary( dig, &d_head);*/

	z=0;
	np=0;
	on_line = 0;
	buf1p = buf1;
	xp = xpts;
	yp = ypts;
	Points = Vect_new_line_struct();
	/* now start reading thru file */
	while(fgets(inbuf,2000,fp1) != NULL){
	   if( inbuf[0] != 34) if (!fgets(inbuf, sizeof(inbuf), fp1)) return -1;
		if (!atlas_header(inbuf, b1, bs)) {
			G_warning("Invalid ATLAS record header in <%s>", inp);
			return -1;
		}
		b3 = abs(bs);
		np = 0;
		count++;
		/* read coordinate pair data */
		for (b4=1; b4 <= b3; b4++){
			if (!fgets(inbuf, sizeof(inbuf), fp1)) return -1;
			xp = xpts;
			yp = ypts;
			/* move up to ',' or 'CR'  */
			if (!atlas_coordinate(inbuf, xpts[np], ypts[np])) {
				G_warning("Invalid ATLAS coordinate in <%s>", inp);
				return -1;
			}
/*printf(" %d, :%lf: :%lf:\n", np, xpts[np], ypts[np]);*/
			np++;
		}
		if (b3 == 1)
		{
			xpts[1] = xpts[0];
			ypts[1] = ypts[0];
			np = 2;
		}
if(count>995){
printf("STEP2:count=%d\n",count);
printf("pairs=%d\n",np);
}
		xp = xpts;
		yp = ypts;
		for (y=0;y<np;y++,xp++,yp++){
			if (on_line == 0){
				Smaxx = Nmaxx = *yp;
				Emaxx = Wmaxx = *xp;
				on_line = 1; 
			}
			Nmaxx = ( *yp > Nmaxx) ? *yp : Nmaxx;
			Smaxx = ( *yp < Smaxx) ? *yp : Smaxx;
			Emaxx = ( *xp > Emaxx) ? *xp : Emaxx;
			Wmaxx = ( *xp < Wmaxx) ? *xp : Wmaxx;
		}
 /*fprintf(stderr,"\n%lf %lf %lf %lf \n",Nmax, Smax, Wmax, Emax);*/
		if(bs < -1)
		{
			Vect_copy_xy_to_pnts(Points, xpts, ypts, np);
			Vect_write_line(&Map, LINE, Points);
			/*dig_Write_line(dig, LINE, xpts, ypts, np);*/
		}
		else if(bs > 1)
		{
			Vect_copy_xy_to_pnts(Points, xpts, ypts, np);
			Vect_write_line(&Map, AREA, Points);
		}
		else if(bs == 1)
		{
			Vect_copy_xy_to_pnts(Points, xpts, ypts, np);
			Vect_write_line(&Map, DOT, Points);
		}
	}
	G_strcpy(Map.head.line_3, "Created from atl2dig.");
	Map.head.plani_zone = zone;
	Map.head.N = Nmaxx + ( Nmaxx - Smaxx ) * 0.05;
	Map.head.S = Smaxx - ( Nmaxx - Smaxx ) * 0.05;
	Map.head.E = Emaxx + ( Nmaxx - Smaxx ) * 0.05;
	Map.head.W = Wmaxx - ( Nmaxx - Smaxx ) * 0.05;
	Map.head.digit_thresh = 0.0;
	Map.head.map_thresh = 0.0;
	Vect_close(&Map);
	Vect_destroy_line_struct(Points);
	fprintf(jog,"%s END of Vimport.atlas2\n",out);
	fprintf(jog,"******************************\n");
	fclose(fp1);
	fclose(jog);
	return(0);
}
