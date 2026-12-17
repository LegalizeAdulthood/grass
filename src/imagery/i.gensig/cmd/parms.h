#define _l_parms_h

struct parms
{
	char *training_map;
	char *group;
	char *subgroup;
	char *sigfile;
};
int parse(int argc, char *argv[], struct parms *options);
int write_sigfile(struct parms *options, struct Signature *signatures);
