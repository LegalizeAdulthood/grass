#include <cstdio>
#include <cstdlib>

#include "orthophoto.h"

bool edit_exposure(Ortho_Camera_Exp_Init *exposure);

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s group\n", argv[0]);
        return EXIT_FAILURE;
    }
    G_gisinit(argv[0]);
    char *group = argv[1];
    if (G_legal_filename(group) < 0 || !I_find_group(group))
    {
        G_warning("Imagery group [%s] does not exist", group);
        return EXIT_FAILURE;
    }

    /* Give a new record the same standard deviations as the orientation fit. */
    Ortho_Camera_Exp_Init exposure{0, 0, 0, 0, 0, 0, INITIAL_X_VAR, INITIAL_Y_VAR,
        INITIAL_Z_VAR, INITIAL_OMEGA_VAR, INITIAL_PHI_VAR, INITIAL_KAPPA_VAR, 0};
    if (I_find_initial(group) && !I_get_init_info(group, &exposure))
        return EXIT_FAILURE;
    if (!edit_exposure(&exposure))
        return EXIT_SUCCESS;
    if (!I_put_init_info(group, &exposure))
        return EXIT_FAILURE;
    fprintf(stderr, "Saved the initial exposure for group [%s]\n", group);
    return EXIT_SUCCESS;
}
