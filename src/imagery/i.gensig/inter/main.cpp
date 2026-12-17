#include "imagery_frontend.h"

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    return run_training_frontend("i.gensig", I_ask_signature_file_any);
}
