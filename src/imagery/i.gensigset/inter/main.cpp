#include "imagery_frontend.h"

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    return run_training_frontend("i.gensigset", I_ask_sigset_file_any);
}
