#include "imagery_training.h"

int compute_covariances(TrainingFiles *input, struct Signature *signatures);
int get_training_classes(TrainingFiles *input, struct Signature *signatures);
int initialize_signatures(TrainingFiles *input, struct Signature *signatures);
int compute_means(TrainingFiles *input, struct Signature *signatures);
