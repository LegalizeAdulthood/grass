#include "imagery_training.h"

struct parms;
int get_training_classes(struct parms *options, TrainingFiles *input, SigSet *signatures);
int read_data(TrainingFiles *input, SigSet *signatures);
