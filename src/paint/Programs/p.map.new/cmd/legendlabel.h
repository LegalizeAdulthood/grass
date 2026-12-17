#pragma once

struct svrlabel
{
	char labeltype[60];
	int  nolabels;
};

struct catlbl
{
        double dmin, dmax;
	char label[60];
};
	
struct svlbl
{
	char labelname[60];
	char label[60];
};
	


extern struct svrlabel svrtmp[100];
extern struct svlbl	vtmp[100];
extern struct svlbl	stmp[100];
extern struct catlbl	cattmp[100];

extern char	reqramp[30];
extern char	ramporientation[30];


extern int count;
extern int  tcats, nocats;
extern int  tvects, novects;
extern int  tsites, nosites;
extern int  isramp;
