#define GLOBAL
#include "kappa.h"
#include <cstdlib>
#include <string>

static void layer(char *name);

int main(int argc, char *argv[])
{
 int i;
 char *mapf, *reff;
 struct GModule *module;
 struct {
   struct Option *map, *ref, *output, *titles;
 } parms;

 struct {
   struct Flag *n, *w, *q, *h;
 } flags;

 G_gisinit(argv[0]);

 module = G_define_module();
 module->description =
  "Calculate error matrix and kappa "
  "parameter for accuracy assessment of classification "
  "result.";

 parms.map = G_define_option();
 parms.map->key		="classification";
 parms.map->type	=TYPE_STRING;
 parms.map->required	=YES;
 parms.map->description	="File name of classification result";

 parms.ref = G_define_option();
 parms.ref->key		="reference";
 parms.ref->type	=TYPE_STRING;
 parms.ref->required	=YES;
 parms.ref->description	="File name of reference classes";

 parms.output = G_define_option();
 parms.output->key		="output";
 parms.output->type		=TYPE_STRING;
 parms.output->required		=NO;
 parms.output->description 	="Name of an output file containing of error matrix and kappa";

 parms.titles = G_define_option();
 parms.titles->key		="title";
 parms.titles->type		=TYPE_STRING;
 parms.titles->required		=NO;
 parms.titles->description	="Title for error matrix and kappa";
 parms.titles->answer		="ACCURACY ASSESSMENT";

 flags.w = G_define_flag();
 flags.w->key = 'w';
 flags.w->description = "wide report, 132 columns (default: 80)";

 flags.q = G_define_flag();
 flags.q->key	= 'q';
 flags.q->description = "quiet";

 flags.h = G_define_flag();
 flags.h->key = 'h';
 flags.h->description = "no header in the report";

 if (G_parser(argc, argv))
   exit (-1);

 G_get_window (&window);

 maps[0] = parms.ref->answer;
 maps[1] = parms.map->answer;
 for (i=0; i<2; i++)
   layer (maps[i]);

 output = parms.output->answer;

 title = parms.titles->answer;

 verbose = !flags.q->answer;

/* run r.stats to obtain statistics of map layers */
 stats(argv[0]);

/* print header of the output */
 if (!flags.h->answer)
   prn_header();

/* prepare the data for calculation */
 prn_error_mat(flags.w->answer?132:80, flags.h->answer);

/* generate the error matrix, kappa and variance */
 calc_kappa();
 for (i = 0; i < nstats; ++i)
   G_free(Gstats[i].cats);
 G_free(Gstats);
 G_free(rlst);
 for (i = 0; i < nlayers; ++i) {
   G_free_cats(&layers[i].labels);
   G_free(layers[i].name);
 }
 G_free(layers);
 return fflush(stdout) == 0 ? 0 : 1;
}

static void layer(char *name)
{
  char any_mapset[] = "";
  char *mapset = G_find_cell2(name, any_mapset);
  if (!mapset)
    G_fatal_error("Raster <%s> not found", name);
  const int index = nlayers++;
  layers = static_cast<LAYER *>(G_realloc(layers, nlayers * sizeof(LAYER)));
  layers[index].name = G_store(name);
  layers[index].mapset = mapset;
  if (G_read_cats(name, mapset, &layers[index].labels) < 0) {
    char empty_title[] = "";
    G_init_cats(0, empty_title, &layers[index].labels);
  }
}
