struct parms
{
	char *training_map;
	char *group;
	char *subgroup;
	char *sigfile;
	int maxsubclasses;
};

/* parse.c */
int parse(int argc, char *argv[], struct parms *options);
/* write_sig.c */
int write_sigfile(struct parms *options, struct SigSet *signatures);
