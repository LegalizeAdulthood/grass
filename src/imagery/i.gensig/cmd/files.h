struct files
{
    int train_fd;
    CELL *train_cell;
    int ncats;
    CELL *training_cats;
    struct Categories training_labels;

    int *band_fd;
    CELL **band_cell;
    int nbands;
};
int closefiles(struct files *input);
int compute_covariances(struct files *input, struct Signature *signatures);
int get_training_classes(struct files *input, struct Signature *signatures);
int initialize_signatures(struct files *input, struct Signature *signatures);
int compute_means(struct files *input, struct Signature *signatures);
void read_complete_training_row(int row, struct files *input);
int read_training_map(CELL *classes, int row, int columns, struct files *input);
#ifdef _l_parms_h
int read_training_labels(struct parms *options, struct files *input);
int openfiles(struct parms *options, struct files *input);
#endif
