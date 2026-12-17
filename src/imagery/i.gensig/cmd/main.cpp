#include <cstdlib>

#include "imagery.h"
#include "signature.h"
#include "parms.h"
#include "files.h"
#include "local_proto.h"

int main (int argc, char *argv[])
{
    struct parms parms{}; /* command line parms */
    TrainingFiles files{}; /* file descriptors, io, buffers */
    struct Signature S{};
        struct GModule *module;

    G_gisinit (argv[0]);

        module = G_define_module();
        module->description =
                "Generates statistics for i.maxlik "
                "from raster map layer.";

    parse (argc,argv, &parms);
    open_training_files(parms.group, parms.subgroup, parms.training_map, &files);
    read_training_labels(parms.training_map, &files);

    get_training_classes (&files, &S);
    compute_means (&files, &S);
    compute_covariances (&files, &S);
    check_signatures (&S);
    bool valid = false;
    for (int index = 0; index < S.nsigs; index++)
        valid = valid || S.sig[index].status == 1;
    if (!valid)
        G_fatal_error("No valid training signatures");
    write_sigfile (&parms, &S);
    I_free_signatures(&S);
    close_training_files(&files);
    return EXIT_SUCCESS;
}
