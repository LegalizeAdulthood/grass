#include "gis.h"
#include "run_command.h"

#include <cstdlib>
#include <string>
#include <vector>

int main(int argc, char *argv[])
{
	int err ;
	struct Option *opt1 ;
	struct Option *opt2 ;
	struct Option *opt3 ;
	struct Option *opt4 ;
	struct Option *opt5 ;
	struct Option *opt6 ;
	struct Option *opt7 ;
	struct Option *opt8 ;
	struct Option *opt9 ;
	struct Option *opt10 ;
	struct Option *opt11 ;
	struct Option *opt12 ;
	struct Option *opt13 ;
	struct Option *opt14 ;
	struct Option *opt15 ;
	struct Flag *flag1 ;
	struct Flag *flag2 ;
	struct GModule *module;

	G_gisinit(argv[0]) ;

	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Watershed basin analysis program.";

	opt1 = G_define_option() ;
	opt1->key            = "elevation" ;
	opt1->description    = "Input map: elevation on which entire analysis is based";
	opt1->required       = YES ;
	opt1->type           = TYPE_STRING ;
	opt1->gisprompt      = "old,cell,raster" ;

	opt2 = G_define_option() ;
	opt2->key            = "depression" ;
	opt2->description    = "Input map: locations of real depressions" ;
	opt2->required       = NO ;
	opt2->type           = TYPE_STRING ;
	opt2->gisprompt      = "old,cell,raster" ;

	opt3 = G_define_option() ;
	opt3->key            = "flow" ;
	opt3->description    = "Input map: amount of overland flow per cell" ;
	opt3->required       = NO ;
	opt3->type           = TYPE_STRING ;
	opt3->gisprompt      = "old,cell,raster" ;

	opt4 = G_define_option() ;
	opt4->key            = "disturbed.land" ;
	opt4->description    = "Input map or value: percent of disturbed land, for USLE" ;
	opt4->required       = NO ;
	opt4->type           = TYPE_STRING ;
	opt4->gisprompt      = "old,cell,raster" ;

	opt5 = G_define_option() ;
	opt5->key            = "blocking" ;
	opt5->description    = "Input map: terrain blocking overland surface flow, for USLE" ;
	opt5->required       = NO ;
	opt5->type           = TYPE_STRING ;
	opt5->gisprompt      = "old,cell,raster" ;

	opt6 = G_define_option() ;
	opt6->key            = "threshold" ;
	opt6->description    = "Input value: minimum size of exterior watershed basin" ;
	opt6->required       = NO ;
	opt6->type           = TYPE_INTEGER ;
	opt6->gisprompt      = "new,cell,raster" ;

	opt7 = G_define_option() ;
	opt7->key            = "max.slope.length" ;
	opt7->description    = "Input value: maximum length of surface flow, for USLE" ;
	opt7->required       = NO ;
	opt7->type           = TYPE_DOUBLE ;
	opt7->gisprompt      = "new,cell,raster" ;

	opt8 = G_define_option() ;
	opt8->key            = "accumulation" ;
	opt8->description    = "Output map: number of cells that drain through each cell";
	opt8->required       = NO ;
	opt8->type           = TYPE_STRING ;
	opt8->gisprompt      = "new,cell,raster" ;

	opt9 = G_define_option() ;
	opt9->key            = "drainage" ;
	opt9->description    = "Output map: drainage direction" ;
	opt9->required       = NO ;
	opt9->type           = TYPE_STRING ;
	opt9->gisprompt      = "new,cell,raster" ;

	opt10 = G_define_option() ;
	opt10->key            = "basin" ;
	opt10->description    = "Output map: unique label for each watershed basin" ;
	opt10->required       = NO ;
	opt10->type           = TYPE_STRING ;
	opt10->gisprompt      = "new,cell,raster" ;

	opt11 = G_define_option() ;
	opt11->key            = "stream" ;
	opt11->description    = "Output map: stream segments" ;
	opt11->required       = NO ;
	opt11->type           = TYPE_STRING ;
	opt11->gisprompt      = "new,cell,raster" ;

	opt12 = G_define_option() ;
	opt12->key            = "half.basin" ;
	opt12->description    = "Output map: each half-basin is given a unique value";
	opt12->required       = NO ;
	opt12->type           = TYPE_STRING ;
	opt12->gisprompt      = "new,cell,raster" ;

	opt13 = G_define_option() ;
	opt13->key            = "visual" ;
	opt13->description    = "Output map: useful for visual display of results" ;
	opt13->required       = NO ;
	opt13->type           = TYPE_STRING ;
	opt13->gisprompt      = "new,cell,raster" ;

	opt14 = G_define_option() ;
	opt14->key            = "length.slope" ;
	opt14->description    = "Output map: slope length and steepness (LS) factor for USLE";
	opt14->required       = NO ;
	opt14->type           = TYPE_STRING ;
	opt14->gisprompt      = "new,cell,raster" ;

	opt15 = G_define_option() ;
	opt15->key            = "slope.steepness" ;
	opt15->description    = "Output map: slope steepness (S) factor for USLE" ;
	opt15->required       = NO ;
	opt15->type           = TYPE_STRING ;
	opt15->gisprompt      = "new,cell,raster" ;

	flag1 = G_define_flag() ;
	flag1->key            = 'm' ;
	flag1->description    = "Enable extend memory option: Operation is slow" ;

	flag2 = G_define_flag() ;
	flag2->key            = '4' ;
	flag2->description    = "Allow only horizontal and vertical flow of water" ;

	if (G_parser(argc, argv))
		exit(1) ;

/* Check option combinations */

	/* Check for some output map */
	if (   (opt8->answer == NULL)
		&& (opt9->answer == NULL)
		&& (opt10->answer == NULL)
		&& (opt11->answer == NULL)
		&& (opt12->answer == NULL)
		&& (opt13->answer == NULL)
		&& (opt14->answer == NULL)
		&& (opt15->answer == NULL))
	{
		fprintf(stderr,"\nSorry, you must choose some output map\n") ;
		exit(1) ;
	}

	err = 0 ;
	/* basin and basin.thresh */
		err += (opt10->answer != NULL && opt6->answer == NULL) ;
	/* stream and basin.thresh */
		err += (opt11->answer != NULL && opt6->answer == NULL) ;
	/* half.basin and basin.thresh */
		err += (opt12->answer != NULL && opt6->answer == NULL) ;
	/* slope and basin.thresh */
		err += (opt15->answer != NULL && opt6->answer == NULL) ;

	if (err)
	{
		fprintf(stderr,"\nSorry, if any of the following options are set:\n") ;
		fprintf(stderr,"    basin, stream, half.basin, slope, or lS\n") ;
		fprintf(stderr,"    you MUST provide a value for the basin threshold (basin.threshold)\n") ;
		G_usage() ;
		exit(1) ;
	}

	/* Build command line */
	const std::string engine = flag1->answer ? "seg" : "ram";
	const std::string program = std::string(G_gisbase()) + "/" +
	    GRASS_WATERSHED_ENGINE_DIRECTORY + "/" + engine +
	    GRASS_EXECUTABLE_SUFFIX;
	std::vector<std::string> arguments{program};
	if (flag2->answer)
	    arguments.emplace_back("-4");

	const Option *options[] = {
	    opt1, opt2, opt3, opt4, opt5, opt6, opt7, opt8,
	    opt9, opt10, opt11, opt12, opt13, opt14, opt15
	};
	const char *keys[] = {
	    "el=", "de=", "ov=", "r=", "ob=", "t=", "ms=", "ac=",
	    "dr=", "ba=", "se=", "ha=", "di=", "LS=", "S="
	};
	for (std::size_t index = 0; index < sizeof(keys) / sizeof(keys[0]); ++index) {
	    if (options[index]->answer)
	        arguments.emplace_back(std::string(keys[index]) + options[index]->answer);
	}

	fprintf(stderr, "Running: %s\n", program.c_str());
	const int status = run_command(program, arguments);
	if (status < 0)
	    G_fatal_error("Unable to run watershed engine %s", program.c_str());
	return status;
}
