/*
 * $Id$
 */

/******************************************************************/
/*                                                                */
/* r.in.shape -- import an ESRI Shapefile, creates ASCII and      */
/*               calls r.in.poly                                  */
/* (was written because of problems with polygons topology        */
/*  after v.in.shape, works only on areas and lines, add points   */
/*  should be simple)                                             */
/*  Note: hole may preced area in shape (I saw it)                */
/*                                                                */
/* Radim Blazek, Radim.Blazek@dhv.cz, 6/2000                      */
/*                                                                */
/* rewritten from copy of v.in.shape by:                          */
/* Frank Warmerdam, warmerda@home.com				  */
/* Markus Neteler neteler@geog.uni-hannover.de                    */
/* David D Gray  <ddgray@armadce.demon.co.uk>                     */
/******************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <filesystem>
#include <vector>
#include "gis.h"
#include "Vect.h"
#include <shapefil.h>
#include "../r.in.poly/local_proto.h"

static int ring_dir(SHPObject *shape, int ring);
static void get_startend(SHPObject *shape, int part, int *start, int *end);
static void get_catlab(DBFHandle dbf, int record, int cat_field, int lab_field,
                       int *category, char *label);

typedef struct {
	int shape;    /* shape (record) number */
	int part;     /* part number */
	double area;  /* area */
} POLY;

int main( int   argc, char *argv[])
{
    int          i,j,cat, pstart, pend, plen, hstart, hend;
    SHPObject    *psShape;
    SHPHandle	 hShapeDB;
    DBFHandle    hDBF;
    double       adfMinBound[4], adfMaxBound[4];
    int          file_type;
    int		 iShape, iPart, nShapeType, nShapes;
    int		 cat_field, lab_field = -1;
    char         label[1024];
    std::vector<POLY> poly;   /* list of polygons */
    int          nhole=0; /* number of holes */
    int          nline=0; /* number of lines */
    char         *tmpfile;
    struct line_pnts points{};
    FILE         *tmp;
	struct GModule *module;
    struct {
	struct Option *input, *output, *attribute, *catlabel;
    } parm;
    char *infile, *outfile;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Read an ArcView Shapefile (polygons and lines).";

    /* define the different options */

    parm.input = G_define_option() ;
    parm.input->key        = "in";
    parm.input->type       = TYPE_STRING;
    parm.input->required   = YES;
    parm.input->description= "Name of .shp (or just .dbf) file to be imported";

    parm.output = G_define_option() ;
    parm.output->key        = "out";
    parm.output->type       = TYPE_STRING;
    parm.output->required   = YES;
    parm.output->description= "Name of output raster";

    parm.attribute = G_define_option() ;
    parm.attribute->key        = "cat";
    parm.attribute->type       = TYPE_STRING;
    parm.attribute->required   = NO;
    parm.attribute->description= "Name of attribute to use as category";
    parm.attribute->answer     ="";

    parm.catlabel = G_define_option() ;
    parm.catlabel->key        = "lab";
    parm.catlabel->type       = TYPE_STRING;
    parm.catlabel->required   = NO;
    parm.catlabel->description= "Name of attribute to use as category label";
    parm.catlabel->answer     ="";

    /* get options and test their validity */
    if (G_parser(argc, argv))
	exit(-1);

    /* extract name of file and get names of dbf file */

    infile = parm.input->answer;
    outfile = parm.output->answer;

    /* Open input file and verify that's a good shapefile file */
    hShapeDB = SHPOpen( infile, "r" );
    if (hShapeDB == NULL)
    {
	G_fatal_error("%s - shapefile not found, or wrong format.", infile);
    }

    /* Establish the shape types and corresponding GRASS type */
    SHPGetInfo( hShapeDB, &nShapes, &nShapeType, adfMinBound, adfMaxBound );

    if( nShapeType == SHPT_MULTIPATCH ) {
      SHPClose(hShapeDB);
      G_fatal_error("Multipatch type not yet supported");
    }

    if( nShapeType == SHPT_POLYGON || nShapeType == SHPT_POLYGONZ || nShapeType == SHPT_POLYGONM ) {
	file_type = SHPT_POLYGON;
    } else if ( nShapeType == SHPT_ARC || nShapeType == SHPT_ARCZ || nShapeType == SHPT_ARCM ) {
	file_type = SHPT_ARC;
    } else {
      SHPClose(hShapeDB);
      G_fatal_error("Map type not supported.");
    }

    /* temporary ASCII file */
    tmpfile = G_tempfile ();
    if ((tmp = fopen (tmpfile, "w")) == NULL)
	G_fatal_error ("Can't open temp file for write\n");

    /* ------- Identify the attribute (if any) to be extracted. ---------*/
    hDBF = DBFOpen(infile, "rb");
    if (!hDBF)
        G_fatal_error("%s - DBF not found, or wrong format.", infile);

    cat_field = -1;
    if (*parm.attribute->answer) {
        for (i = 0; i < DBFGetFieldCount(hDBF); ++i) {
            char field_name[XBASE_FLDNAME_LEN_READ + 1];
            DBFGetFieldInfo(hDBF, i, field_name, nullptr, nullptr);
            if (G_strcasecmp(parm.attribute->answer, field_name) == 0) {
                cat_field = i;
                break;
            }
        }
        if (cat_field < 0)
            G_fatal_error("No attribute <%s> found on %s.", parm.attribute->answer, infile);
        if (DBFGetFieldInfo(hDBF, cat_field, nullptr, nullptr, nullptr) != FTInteger) {
            cat_field = -1;
            G_warning("Named category attribute is not an integer. Using record ID.");
        }
    }

    /* ------------ Identify the category label to be used (if any) ------------ */
    if (*parm.catlabel->answer) {
        for (i = 0; i < DBFGetFieldCount(hDBF); ++i) {
            char field_name[XBASE_FLDNAME_LEN_READ + 1];
            DBFGetFieldInfo(hDBF, i, field_name, nullptr, nullptr);
            if (G_strcasecmp(parm.catlabel->answer, field_name) == 0) {
                lab_field = i;
                break;
            }
        }
        if (lab_field < 0)
            G_warning("No label attribute <%s> found on %s.", parm.catlabel->answer, infile);
    }

    /* --------- write elements to tempfile -------- */
    if ( file_type == SHPT_ARC ){
	printf ("Writing lines in ASCII format to %s\n", tmpfile);
	for( iShape = 0; iShape < nShapes; iShape++ ) {
	    psShape = SHPReadObject(hShapeDB, iShape);
            if (!psShape)
                G_fatal_error("Unable to read shape %d from %s", iShape + 1, infile);
	    get_catlab ( hDBF, iShape, cat_field, lab_field, &cat, label );
	    for( iPart = 0; iPart < psShape->nParts; iPart++ ) {
		get_startend ( psShape, iPart, &pstart, &pend );
		/* write hole */
		fprintf( tmp, "L\n");
		for( j = pstart; j <= pend; j++ ) {
                    fprintf( tmp, " %.17g %.17g\n", psShape->padfX[j], psShape->padfY[j]);
		}
		fprintf( tmp, "= %d %s\n", cat, label);
		nline++;
	    }
	    SHPDestroyObject(psShape);
	}
	printf ("%d lines written to ASCII file\n", nline);
    }
    else if ( file_type == SHPT_POLYGON ){
	/*--------  Read all polygons to poly array --------  */
	printf ("Reading polygon areas from SHP file (%d shapes)\n", nShapes);
	poly.reserve(nShapes);
	G_begin_polygon_area_calculations();

	for( iShape = 0; iShape < nShapes; iShape++ ) {
	    psShape = SHPReadObject(hShapeDB, iShape);
            if (!psShape)
                G_fatal_error("Unable to read shape %d from %s", iShape + 1, infile);
	    for( iPart = 0; iPart < psShape->nParts; iPart++ ) {
		if ( ring_dir(psShape, iPart)  == 1) { /* polygon not hole */
		    get_startend(psShape, iPart, &pstart, &pend);
                    plen = pend - pstart + 1;
                    poly.push_back({iShape, iPart,
                        G_area_of_polygon(&psShape->padfX[pstart],
                                          &psShape->padfY[pstart], plen)});
		}
	    }
	    SHPDestroyObject( psShape );
	}
	printf("%zu areas read (holes not counted)\n", poly.size());

	/* --------- sort from smallest to largest area -------- */
	printf ("Sorting areas\n");
        std::stable_sort(poly.begin(), poly.end(),
                         [](const POLY &left, const POLY &right) {
                             return left.area < right.area;
                         });

	/* --------- write polygons to tmpfile from largest to smallest -------- */
	printf ("Writing areas and holes in ASCII format to %s\n", tmpfile);
	for (std::vector<POLY>::const_reverse_iterator polygon = poly.crbegin();
             polygon != poly.crend(); ++polygon) {
	    get_catlab ( hDBF, polygon->shape, cat_field, lab_field, &cat, label );
	    psShape = SHPReadObject(hShapeDB, polygon->shape);
            if (!psShape)
                G_fatal_error("Unable to read shape %d from %s", polygon->shape + 1, infile);
	    get_startend ( psShape, polygon->part, &pstart, &pend );
	    plen= pend - pstart + 1;

	    /* write polygon */
	    fprintf( tmp, "A\n");
	    for( j = pstart; j <= pend; j++ ) {
                fprintf( tmp, " %.17g %.17g\n", psShape->padfX[j], psShape->padfY[j]);
	    }
	    fprintf( tmp, "= %d %s\n", cat, label);

	    /* write all holes inside this polygon */
	    for( iPart = 0; iPart < psShape->nParts; iPart++ ) {
		if ( iPart == polygon->part) continue;
		if ( ring_dir(psShape, iPart) == -1 ) {  /* hole */
		    /* test if hole in polygon */
		    get_startend ( psShape, iPart, &hstart, &hend );
                    points.x = &psShape->padfX[pstart];
                    points.y = &psShape->padfY[pstart];
                    points.n_points = plen;
		    if ( dig_point_in_poly ( psShape->padfX[hstart], psShape->padfY[hstart], &points) > 0.0 ) {
			/* write hole */
			fprintf( tmp, "A\n");
			for( j = hstart; j <= hend; j++ ) {
                            fprintf( tmp, " %.17g %.17g\n", psShape->padfX[j], psShape->padfY[j]);
			}
			fprintf( tmp, "= %d\n", 0);
			nhole++;
		    }
		}
	    }
	    SHPDestroyObject( psShape );
	}
	printf("%zu areas and %d holes written to ASCII file\n", poly.size(), nhole);
    }


    SHPClose(hShapeDB);
    DBFClose(hDBF);
    const bool write_failed = ferror(tmp) != 0;
    const int close_status = fclose(tmp);
    if (write_failed || close_status != 0)
        G_fatal_error("Unable to write temporary polygon file");

    /* run r.in.poly's rasterizer on the ASCII polygon file */
    G_suppress_warnings(1);
    const int status = poly_to_rast(tmpfile, outfile, nullptr, 4096);
    std::error_code remove_error;
    std::filesystem::remove(tmpfile, remove_error);
    G_free(tmpfile);
    return status;
}

/* get category and label*/
static void get_catlab ( DBFHandle hDBF, int rec, int cat_field, int lab_field, int *cat, char *lab ) {
    DBFFieldType ftype;

    if ( cat_field >= 0 )  *cat = DBFReadIntegerAttribute( hDBF, rec, cat_field );
    else *cat = rec + 1;

    lab[0] = '\0';
    if( lab_field >= 0 ) {
        ftype = DBFGetFieldInfo( hDBF, lab_field, NULL, NULL, NULL );
        switch( ftype ) {
	    case FTString:
	        snprintf(lab, 1024, "%s", DBFReadStringAttribute(hDBF, rec, lab_field));
	        break;
	    case FTInteger:
	        sprintf (lab, "%d", DBFReadIntegerAttribute( hDBF, rec, lab_field ));
	        break;
	    case FTDouble:
	        sprintf (lab, "%f", DBFReadDoubleAttribute( hDBF, rec, lab_field ));
	        break;
	    default:
	        lab[0]='\0';
	    break;
	}
    }
}

static void get_startend ( SHPObject *Shape, int Part, int *start, int *end ) {
    *start = Shape->panPartStart[Part];
    if( Part == Shape->nParts - 1 ) *end = Shape->nVertices - 1;
    else *end = Shape->panPartStart[Part+1] - 1;
}

/* **************************************************************************
 * Test Polygon for CW / CCW  ( R+ / R- )
 * return 1  for R+
 * return -1 for R-
 * return 0  for error
 *
 * ??? Is it realy OK - it looks too simple but seems to work OK
 * **************************************************************************/
static int ring_dir ( SHPObject *psCShape, int Ring ) {
   int          i, start, end, l,r,b,t;
   double       *x, *y;

   x = psCShape->padfX;
   y = psCShape->padfY;

   if ( Ring >= psCShape->nParts ) return ( 0 );

   start=psCShape->panPartStart[Ring];
   if ( Ring >= psCShape->nParts -1 ) end = psCShape->nVertices;
   else                               end = psCShape->panPartStart[Ring + 1];

   l =  r =  b =  t = start;
   for ( i = start+1; i < end; i++ ) {
     if ( x[i] < x[l] ) l=i;
     if ( x[i] > x[r] ) r=i;
     if ( y[i] < y[b] ) b=i;
     if ( y[i] > y[t] ) t=i;
   }

    i=0;
    if (  b <= l ) i++;
    if (  l <= t ) i++;
    if (  t <= r ) i++;
    if (  r <= b ) i++;

    if ( i == 3 ) return (1);
    if ( i == 1 || i == 2 ) return (-1);
    return (0);
}
