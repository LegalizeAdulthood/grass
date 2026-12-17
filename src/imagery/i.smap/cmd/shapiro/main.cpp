#include <cstdlib>

#include "imagery.h"
#include "bouman.h"

int main (int argc, char *argv[])
{
    struct parms parms{}; /* command line parms */
    struct files files{}; /* file descriptors, io, buffers */
    struct SigSet S{};
        struct GModule *module;

    G_gisinit (argv[0]);

        module = G_define_module();
        module->description =
                "An imagery function that performs contextual image classification "
                "using sequential maximum a posteriori (SMAP) estimation.";

    parse (argc,argv, &parms);
    read_signatures (&parms, &S);
    openfiles (&parms, &files);
    create_output_labels (&S, &files);

    if (segment(&S, &parms, &files) != 0)
        G_fatal_error("Cannot classify imagery group");

    closefiles(&parms, &files);
    for (int category = 0; category < S.nclasses; category++)
    {
        ClassSig &item = S.ClassSig[category];
        G_free(item.title);
        for (int subclass = 0; subclass < item.nsubclasses; subclass++)
        {
            SubSig &model = item.SubSig[subclass];
            G_free(model.means);
            G_free(model.R[0]);
            G_free(model.R);
            G_free(model.Rinv[0]);
            G_free(model.Rinv);
        }
        if (item.nsubclasses)
            G_free(item.SubSig);
    }
    G_free(S.title);
    G_free(S.ClassSig);
    return EXIT_SUCCESS;
}
