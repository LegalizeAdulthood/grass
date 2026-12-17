#include <cstdlib>

#include "imagery.h"
#include "files.h"
#include "parms.h"
#include "local_proto.h"
#include <vector>

int main (int argc, char *argv[])
{
    struct parms parms{}; /* command line parms */
    TrainingFiles files{}; /* file descriptors, io, buffers */
    SigSet S{};
    int i;
    int junk;
        struct GModule *module;

    G_gisinit (argv[0]);

        module = G_define_module();
        module->description =
                "Generate statistics for i.smap from raster map layer.";

    parse (argc,argv, &parms);
    open_training_files(parms.group, parms.subgroup, parms.training_map, &files);
    read_training_labels(parms.training_map, &files);

    get_training_classes (&parms, &files, &S);
    read_data (&files, &S);

    std::vector<int> allocated(S.nclasses);
    for (i = 0; i < S.nclasses; i++)
    {
        fprintf (stderr, "Clustering class %d, with %d pixels\n",
                i+1, S.ClassSig[i].ClassData.npixels);
        allocated[i] = S.ClassSig[i].nsubclasses;
        subcluster(&S, i, &junk, parms.maxsubclasses);
        fprintf (stderr, " Solution: Number of subclasses is %d\n", S.ClassSig[i].nsubclasses);
    }
    if (I_SigSetNClasses(&S) == 0)
        G_fatal_error("No usable mixture training classes");
    write_sigfile(&parms, &S);
    close_training_files(&files);
    for (int index = 0; index < S.nclasses; index++)
    {
        ClassSig &signature = S.ClassSig[index];
        G_free(signature.title);
        G_free_matrix(signature.ClassData.x);
        G_free_matrix(signature.ClassData.p);
        for (int subclass = 0; subclass < allocated[index]; subclass++)
        {
            SubSig &model = signature.SubSig[subclass];
            G_free(model.means);
            G_free(model.R[0]);
            G_free(model.R);
            G_free(model.Rinv[0]);
            G_free(model.Rinv);
        }
        G_free(signature.SubSig);
    }
    G_free(S.ClassSig);
    G_free(S.title);
    return EXIT_SUCCESS;
}
