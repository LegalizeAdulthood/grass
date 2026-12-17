#include "imagery.h"
#include "bouman.h"

int create_output_labels (struct SigSet *S, struct files *files)
{
    int n;
    struct ClassSig *C;

    char empty_title[] = "";
    G_init_cats(0, S->title ? S->title : empty_title, &files->output_labels);
    for (n = 0; n < S->nclasses; n++)
    {
        C = &S->ClassSig[n];
        G_set_cat(static_cast<CELL>(C->classnum), C->title ? C->title : empty_title,
                  &files->output_labels);
    }

    return 0;
}
