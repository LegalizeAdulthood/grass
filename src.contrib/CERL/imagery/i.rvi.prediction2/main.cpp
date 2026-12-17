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
    struct Option *opt1, *opt2, *opt3, *opt4, *opt5;

    G_gisinit(argv[0]);

	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Calculates ground features, e.g. plant "
	"cover, by remote sensing data using a given regression model";

	/* Define the different options */

	opt1 = G_define_option() ;
	opt1->key        = "model";
	opt1->type       = TYPE_STRING;
	opt1->required   = YES;
	opt1->description= "rvi regression model input file" ;

	opt2 = G_define_option() ;
	opt2->key        = "band1";
	opt2->type       = TYPE_STRING;
	opt2->required   = YES;
	opt2->description= "visible band1 input file" ;

	opt3 = G_define_option() ;
	opt3->key        = "band2";
	opt3->type       = TYPE_STRING;
	opt3->required   = YES;
	opt3->description= "visible band2 input file";

	opt4 = G_define_option() ;
	opt4->key        = "band3";
	opt4->type       = TYPE_STRING;
	opt4->required   = YES;
	opt4->description= "infrared band3 input file";

	opt5 = G_define_option() ;
	opt5->key        = "output";
	opt5->type       = TYPE_STRING;
	opt5->required   = YES;
	opt5->description= "output ground feature calculated" ;

	if (G_parser(argc, argv))
        return EXIT_FAILURE;
    char *bands[] = {opt2->answer, opt3->answer, opt4->answer};
    return run_rvi(opt1->answer, bands, opt5->answer);
}
