#include <cstdlib>

#include "gis.h"
#include "rvi_model.h"

/******************************************
This programs calculate ground feature, e.g. plant cover, by remote sensing
	data using a given regression model
The input imagery is assumed with three optical bands: visible band1 and band2
	another infrared band3
			************************************************/

int main(int argc, char *argv[])
{
    struct GModule *module;
    struct Option *opt1, *opt2, *opt3;

    G_gisinit(argv[0]);

	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Calculates ground features, e.g. plant cover, by "
	"remote sensing data using a given regression model";

	/* Define the different options */

	opt1 = G_define_option() ;
	opt1->key        = "parms";
	opt1->type       = TYPE_STRING;
	opt1->required   = YES;
	opt1->description= "rvi regression parmeter file" ;

	opt2 = G_define_option() ;
	opt2->key        = "bands";
	opt2->type       = TYPE_STRING;
	opt2->required   = YES;
	opt2->multiple   = YES;
	opt2->description= "image band file(s)" ;
	opt2->gisprompt  = "old,cell,raster";

	opt3 = G_define_option() ;
	opt3->key        = "output";
	opt3->type       = TYPE_STRING;
	opt3->required   = YES;
	opt3->description= "output raster map";
	opt3->gisprompt  = "new,cell,raster";

	if (G_parser(argc, argv))
        return EXIT_FAILURE;
    if (!opt2->answers || !opt2->answers[0] || !opt2->answers[1] ||
        !opt2->answers[2] || opt2->answers[3])
        G_fatal_error("Supply exactly three image bands");
    return run_rvi(opt1->answer, opt2->answers, opt3->answer);
}
