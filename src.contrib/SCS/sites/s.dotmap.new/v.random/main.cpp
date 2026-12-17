#include <cstdlib>
/* %W% %G% */
/* main.vect    1.0   4/01/91
/* created from fortran program RLG,
* to direct DOT MAP processes
*
*  ------Rev 3.+ arguements --------------------------------------
*    Input arguements:
*             Vdot         in=      input vector file to read
*                          out=     output site_list file to create
*                          dot=     label to dot count file
*
*
*  ------Rev 4.+ arguements --------------------------------------
*    Input arguements:
*             v.random map=  vector file to read
*                      site= output site_list file
*                      dot=  label to dot count file
*
*    flags:
*         -n      : use category numbers, NOT names
*         -s      : determine optimum dot size, no dot processing
*         -v      : verbose mode
*
*/

#include <stdio.h>
#include <ctype.h>
#include <filesystem>
#include "dots.h"
#include  "gis.h"
#define MAIN

int main(int argc, char *argv[])

{
    int names=1, talk=0;
    char empty[] = "";
    char *output = empty;
    struct Option *siteopt, *mapopt, *dotopt;
    struct Flag *n_flag, *s_flag, *v_flag;

    G_gisinit(argv[0]);
    G_define_module()->description = "Places sites within SCS vector areas.";

		 /* set up the options and flags for the command line parser */

    mapopt = G_define_option();
    mapopt->key             = "map";
    mapopt->type            =  TYPE_STRING;
    mapopt->required        =  YES;
    mapopt->description     = "input vector file name";

    siteopt = G_define_option();
    siteopt->key             = "site";
    siteopt->type            =  TYPE_STRING;
    siteopt->required        =  NO;
    siteopt->description     = "output site_list file name";

    dotopt = G_define_option();
    dotopt->key             = "dot";
    dotopt->type            =  TYPE_STRING;
    dotopt->required        =  YES;
    dotopt->description     = "file name containing labels and dot counts";

    n_flag = G_define_flag();
    n_flag->key              = 'n';
    n_flag->description      = "Use category numbers NOT names ";

    s_flag = G_define_flag();
    s_flag->key              = 's';
    s_flag->description      = "Determine optimum dot size";

    v_flag = G_define_flag();
    v_flag->key              = 'v';
    v_flag->description      = "Verbose mode";


    if (G_parser (argc, argv))
		    exit (-1);

           /* start checking options and flags */
    if (n_flag->answer) names = 0;
    if (v_flag->answer) talk = 1;
    if (!s_flag->answer)
    {
        /* Set the output site_list file name. */
        output = siteopt->answer;
        if (!output || !*output || G_legal_filename(output) < 0)
            G_fatal_error("An output site list name is required");
    }

    /* Check for the input vector file and mapset. */
    if (!G_find_vector(mapopt->answer, ""))
        G_fatal_error("Vector file <%s> not available in search list", mapopt->answer);

    /* Check for the input dot file. */
    if (!std::filesystem::exists(dotopt->answer))
        G_fatal_error("Dot file <%s> not found", dotopt->answer);

    return do_dots(mapopt->answer, output, dotopt->answer, names, talk);
}
