#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <string.h>
#include <math.h>
#include "gis.h"
#include "byte.h"

struct POINTS {
	double x,y;
	};


int get_newhead(FILE *fp, struct Cell_head *cellhd, int primary, char name[])
{
int rows = 0, cols = 0, zone = 0, copy, j;
long header_size = 0;
bool found_end = false;
char buf[512], pdatum[100]{}, sdatum[100]{}, proj[100]{};
double resol = 0;
struct POINTS p{}, s{}, nwp{}, nws{}, swp{}, sws{}, nep{}, nes{}, sep{}, ses{};
bool found_primary = false, found_secondary = false;

/******************* Initialize header parts *****************/
cellhd->format = 0;
cellhd->compressed = 0;
cellhd->ew_res = 1.0;
cellhd->ns_res = 1.0;
/********* End Initialize **********************/

while (fgets(buf, sizeof(buf), fp) != nullptr) {
if (strstr(buf, "END_USGS_HEADER") != nullptr) {
    found_end = true;
    break;
}

/********** do NAME ************************/
if (strstr(buf,"QUADRANGLE_NAME") != NULL) {
	copy = 0;
	j = 0;
	for (const char *c = buf; *c && j < 49; ++c) {
		if (*c == '"') copy +=1;
		else if(copy == 1) name[j++] = *c;
		}
	name[j] = '\0';
	}
else if (strstr(buf,"RASTER_ORDER") != NULL) {
/*** Check data ordering ******/
	if (strstr(buf,"LEFT_RIGHT/TOP_BOTTOM") == NULL) {
		fprintf(stderr,"Unable to handle this data ordering: %s\n",buf);
		exit(1);
		}
	}
else if (strstr(buf,"SAMPLES_AND_LINES") != NULL) {
/********* Get rows and columns *************/
	if (sscanf(buf, "%*s %d %d", &cols, &rows) != 2)
	    return 0;
	}
else if (strstr(buf,"BYTE_COUNT") != NULL) {
/************** get the header records  ***********/
	if (sscanf(buf, "%*s %ld", &header_size) != 1)
	    return 0;
        }
else if (strstr(buf,"BAND_CONTENT") != NULL) {
/*********** Get # bands now handlws one ***************/
	if (strstr(buf,"BLACK&WHITE") == NULL) {
		fprintf(stderr,"There are multiple bands in this image.\n This routine presently handles only one\n");
		exit(1);
		}
	}
else if (strstr(buf,"HORIZONTAL_DATUM") != NULL) {
/******* Get Datums ***************/
	if (strstr(buf,"SECONDARY_HORIZONTAL_DATUM") != NULL) {
		sscanf(buf, "%*s %99s", sdatum);
		}
	else sscanf(buf, "%*s %99s", pdatum);
	}
else if (strstr(buf,"HORIZONTAL_COORDINATE_SYSTEM") != NULL) {
/************** Get projection *************/
	sscanf(buf, "%*s %99s", proj);
	}
else if (strstr(buf,"COORDINATE_ZONE") != NULL) {
/************** Get projection *************/
	sscanf(buf, "%*s %d", &zone);
	}

/*********** Get primary tick values ***************/
else if (strstr(buf,"NW_QUAD_CORNER_XY") != NULL) {
	sscanf(buf, "%*s %lf %lf", &nwp.x, &nwp.y);
	}
else if (strstr(buf,"NE_QUAD_CORNER_XY") != NULL) {
	sscanf(buf, "%*s %lf %lf", &nep.x, &nep.y);
	}
else if (strstr(buf,"SW_QUAD_CORNER_XY") != NULL) {
	sscanf(buf, "%*s %lf %lf", &swp.x, &swp.y);
	}
else if (strstr(buf,"SE_QUAD_CORNER_XY") != NULL) {
	sscanf(buf, "%*s %lf %lf", &sep.x, &sep.y);
	}

/******************* Read secondary cordinate values ***********/
else if (strstr(buf,"SECONDARY_NW_QUAD_XY") != NULL) {
	sscanf(buf, "%*s %lf %lf", &nws.x, &nws.y);
	}
else if (strstr(buf,"SECONDARY_NE_QUAD_XY") != NULL) {
	sscanf(buf, "%*s %lf %lf", &nes.x, &nes.y);
	}
else if (strstr(buf,"SECONDARY_SW_QUAD_XY") != NULL) {
	sscanf(buf, "%*s %lf %lf", &sws.x, &sws.y);
	}
else if (strstr(buf,"SECONDARY_SE_QUAD_XY") != NULL) {
	sscanf(buf, "%*s %lf %lf", &ses.x, &ses.y);
	}

/*********** Get ground resolution *************/
else if (strstr(buf,"HORIZONTAL_RESOLUTION") != NULL) {
	sscanf(buf, "%*s %lf", &resol);
	}

/************** Get ground coordinates of pixel 1,1 ***********/
else if (strstr(buf,"XY_ORIGIN") != NULL) {
	if (strstr(buf,"SECONDARY_XY_ORIGIN") != NULL) {
		found_secondary = sscanf(buf, "%*s %lf %lf", &s.x, &s.y) == 2;
		}
	else found_primary = sscanf(buf, "%*s %lf %lf", &p.x, &p.y) == 2;
	}
}


const long cursor = ftell(fp);
if (!found_end || rows <= 0 || cols <= 0 || !std::isfinite(resol) ||
    resol <= 0 || !(primary ? found_primary : found_secondary) ||
    cursor < 0 || header_size < cursor || header_size / cols > 2147483647L ||
    fseek(fp, header_size, SEEK_SET) != 0)
    return 0;
bytecount = static_cast<int>(header_size / cols);

/************** print info to screen  ***********/

	printf("NAME: %s\n",name);
	printf("Primary datum: %s   ",pdatum);
	printf("Secondary datum: %s\n",sdatum);
	printf("The coordinate system: %s   ZONE: %d\n",proj,zone);
	printf("ROWS: %d  COLUMNS: %d\n",rows,cols);
	printf("ORIGIN: X: %.1lf   Y: %.1lf  [primary coordinates]\n",p.x,p.y);
	printf("ORIGIN: X: %.1lf   Y: %.1lf  [secondary coordinates]\n",s.x,s.y);
	printf("GROUND RESOLUTION: %.1lf\n",resol);
	printf("NUMBER OF HEADER RECORDS: %d\n",bytecount);

/********* Get rows and columns *************/
cellhd->rows = rows;
cellhd->cols = cols;

/************** Get projection *************/
if (strstr(proj,"UTM") != NULL) cellhd->proj = PROJECTION_UTM;
if (strstr(proj,"LL") != NULL) cellhd->proj = PROJECTION_LL;
if (strstr(proj,"SP") != NULL) cellhd->proj = PROJECTION_SP;

cellhd->zone = zone;


cellhd->ew_res = resol;
cellhd->ns_res = resol;

if (primary) {
	cellhd->north = p.y ;
	cellhd->south = cellhd->north - (rows * resol);
	cellhd->west = p.x ;
	cellhd->east = cellhd->west + (cols * resol);
	}
else {
	cellhd->north = s.y ;
	cellhd->south = cellhd->north - (rows * resol);
	cellhd->west = s.x ;
	cellhd->east = cellhd->west + (cols * resol);
	}

return(1);
}
