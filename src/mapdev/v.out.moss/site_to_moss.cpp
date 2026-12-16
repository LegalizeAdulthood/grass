#include <string>
#include <stdlib.h>
/*
*
*  THIS FUNCTION CONVERTS GRASS SITE DATA INTO MOSS IMPORT FORMAT
*
*  WRITTEN BY:
*  CHRIS EMMERICH, AUTOMETRIC INC., 10/3/89
*/
#include <string.h>
#include "gis.h"
#include "site.h"
#include "moss.h"

int site_to_moss (
    FILE *site,     /* POINTER TO SITE_LISTS FILE */
    FILE *moss,     /* POINTER TO MOSS IMPORT FILE */
    int proj       /* PROJECTION TYPE */
)

{
    char buf[80];
    int feature = 0;
    int ncoord = 1;
    int isle_flag = 0;
    int d=0,c=0,s=0,f=0,i;
    Site *mysite; 

    if (G_site_describe (site, &d, &c, &s, &f)!=0) 
      G_fatal_error("failed to guess format");

    mysite=G_site_new_struct(c,d,s,f);

    fprintf (stdout,"\nConverting GRASS sites to MOSS import point features\n");

    /* SEQUENTIALLY PROCESS SITES IN FILE, CONVERTING TO MOSS POINT DATA */
    while (G_site_get (site,mysite) == 0)
    {
        std::string desc;
        if (mysite->cattype == CELL_TYPE)
            desc = std::to_string(mysite->ccat) + ' ';
        else if (mysite->cattype == FCELL_TYPE || mysite->cattype == DCELL_TYPE) {
            snprintf(buf, sizeof(buf), "%g ", mysite->fcat);
            desc = buf;
        }
        for (i = 0; i < f && desc.size() < 30; ++i) {
            snprintf(buf, sizeof(buf), "%g ", mysite->dbl_att[i]);
            desc += buf;
        }
        for (i = 0; i < s && desc.size() < 30; ++i) {
            desc += mysite->str_att[i];
            desc += ' ';
        }
        feature++;
        if (write_moss_header (moss,feature,ncoord,desc.c_str(),proj) < 0 ||
            write_moss_coordinates (moss,ncoord,&mysite->east,&mysite->north,
                                    isle_flag,proj) < 0)
        {
            fprintf (stdout,"\nNot able to write MOSS import file\n");
            exit (-1);
        }
    }

    G_site_free_struct(mysite);
    fprintf (stdout,"\n%d Sites Converted\n",feature);
    return (0);
}
