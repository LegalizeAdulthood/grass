/* 01/21/93 */
/*Preliminary step to converting an Atlas BNA file to GRASS.*/
/*It eliminates all duplicate arcs from the geo file.*/

/* grfix.c */

#include "atlas.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

static char inbuf2[2000];
static std::string label_columns;
static double x1pts[4096], y1pts[4096], x2pts[4096], y2pts[4096];
static int aa[4096], ab[4096], a1, a2, q=0, x=0, b3, b23, bs=0;
static FILE *fp1, *fp2, *fp3, *logfile;

static void print_time();
static bool fswitch(const char *ar1, const char *ar3);
static int match();
static void fix(int i, int j, int k, int m);

int grfix(const char *inp, const char *out, const char *tmp)
{
	std::string secondary_columns, label;
	int i, n, m, notdone;
	int done=0, w=0;

	if((logfile=fopen("log","a"))==NULL)
	{	return(-1);
	}
	if((fp1=fopen(inp,"r"))==NULL)
	{	printf("ERROR - see log\n");
		fprintf(logfile,"USAGE: grfix input-file output-file temp-file\n");
		fprintf(logfile,"cannot find input-file %s\n",inp);
		fprintf(logfile,"***********************************\n");
		return(-1);
	}
	if((fp2=fopen(out,"w"))==NULL)
	{	printf("ERROR - see log\n");
		fprintf(logfile,"USAGE: grfix input-file output-file temp-file\n");
		fprintf(logfile,"cannot create output-file %s\n",out);
		fprintf(logfile,"***********************************\n");
		return(-1);
	}
	if((fp3=fopen(tmp,"w"))==NULL)
	{	printf("ERROR - see log\n");
		fprintf(logfile,"USAGE: grfix input-file output-file temp-file\n");
		fprintf(logfile,"cannot create temp-file %s\n",tmp);
		fprintf(logfile,"***********************************\n");
		return(-1);
	}
	fprintf(logfile,"%s START GRFIX.\n",out);
	print_time();

	while(!done)
	{
	while(fgets(inbuf2, sizeof(inbuf2), fp1)!=NULL)
	{
		w=0;
		/* Read in Area A1*/
		/* changed if to while 10-01-91*/
		while (inbuf2[0] != 34)
			if (!fgets(inbuf2, sizeof(inbuf2), fp1)) return -1;
		if (!atlas_header(inbuf2, label, b3))
			return -1;
		label_columns.assign(inbuf2, static_cast<size_t>(strrchr(inbuf2, ',') - inbuf2));
		bs = b3 < 0 ? -1 : 1;
		b3 = abs(b3);
		if(b3 > 4096)
		{	printf("ERROR - see log\n");
			fprintf(logfile,"Maximum Points in an Area (4096) exceeded\n");
			fprintf(logfile,"***********************************\n");
			return(-1);
		}

/*printf("REMOVE DUP ARCS--Area: b1= %s, b2= %s, b3= %d\n",b1,b2,b3);*/

		for(i=0; i<b3; i++)
		{
			if (!fgets(inbuf2, sizeof(inbuf2), fp1) ||
			    !atlas_coordinate(inbuf2, x1pts[i], y1pts[i]))
				return -1;
		}
		a1=0;
		while(fgets(inbuf2, sizeof(inbuf2), fp1)!=NULL)
		{
			/* Read in area A2*/
		/* changed if to while 10-01-91*/
			while (inbuf2[0] != 34)
			if (!fgets(inbuf2, sizeof(inbuf2), fp1)) return -1;
			if (!atlas_header(inbuf2, label, b23))
				return -1;
			secondary_columns.assign(inbuf2, static_cast<size_t>(strrchr(inbuf2, ',') - inbuf2));
			const int sign = b23 < 0 ? -1 : 1;
			b23 = abs(b23);
			if(b23 > 4096)
			{	printf("ERROR - see log\n");
				fprintf(logfile,"Maximum Points in an Area (4096) exceeded\n");
				fprintf(logfile,"**************************\n");
				return(-1);
			}

			for(i=0; i<b23; i++)
			{
				if (!fgets(inbuf2, sizeof(inbuf2), fp1) ||
				    !atlas_coordinate(inbuf2, x2pts[i], y2pts[i]))
					return -1;
			}
			/* The two records may share a category and still overlap. */
			notdone=1; a2=0;
			while(notdone)
			{
				m = match();
				if(a1<b3-1 && m!=0 && a2<b23-1) continue;
				if(a2<b23-1)  /*must be 2 or more points*/
				{
					fprintf(fp3, "%s,%d\n",secondary_columns.c_str(), sign * (b23 - a2));
/*printf("After match call %s: b23=%d\n",b21,b23); */
					for(n=a2; n<b23; n++)
						fprintf(fp3,"%lf,%lf\n",x2pts[n],y2pts[n]);
				}
				while(q>0 && a1>=b3-1)
				{
					q--;
					a2=aa[q];
					b23=ab[q];
					if(a2<b23-1)  /*must be 2 or more points*/
					{
/*printf("From q-stack %s: a2=%d b23=%d\n",b21,a2,b23); */
						fprintf(fp3, "%s,%d\n",secondary_columns.c_str(), sign * (b23 - a2));
						for(n=a2; n<b23; n++)
							fprintf(fp3,"%lf,%lf\n",x2pts[n],y2pts[n]);
					}
				}
				if(q>0 && a1<b3-1)
				{
					q--;
					a2=aa[q];
					b23=ab[q];
					continue;
				}
				notdone = 0;
			}
			if(m!=0 && a1<b3-1) continue;
			a2=0;
			/*added on 10-02-91*/
			if(a1>=b3-1) break;
		}
		/*if A1 is gone, continue;*/
		if(a1>=b3-1) 
		{
			a1=0;
			/*added on 10-02-91*/
			while(fgets(inbuf2, sizeof(inbuf2), fp1)!=NULL)
				fprintf(fp3,"%s",inbuf2);
			if (!fswitch(inp, tmp)) return -1;
			w=1;
			/*end add*/
			continue;
		}
/* Write rest of A1 to output file.*/
		fprintf(fp2, "%s,%d\n", label_columns.c_str(), bs * (b3 - a1));
/*printf("At end: a1= %d\n",a1);*/
		for(n=a1; n<b3; n++)
			fprintf(fp2,"%lf,%lf\n",x1pts[n],y1pts[n]);
		a1=0;
		if (!fswitch(inp, tmp)) return -1;
		w=1;
	}	

	if(w==0)
	{
		if (!fswitch(inp, tmp)) return -1;
		w=1;
	}
	else done=1;
	}

/* Final close of all files.*/
	fclose(fp1);
	fclose(fp2);
	fclose(fp3);
	print_time();
	fprintf(logfile,"%s END OF GRFIX.\n",out);
	fclose(logfile);
	return(0);
}

static void print_time()
{
	int sec, min, hour, day, mon, yr;
	struct tm *curr;
	time_t ltime;

	time(&ltime);
	curr = localtime(&ltime);
	hour = curr->tm_hour;
	min = curr->tm_min;
	sec = curr->tm_sec;
	day = curr->tm_mday;
	mon = curr->tm_mon + 1;
	yr = curr->tm_year;
	fprintf(logfile,"Date %i-%i-%i Time %i:%i:%i\n",mon,day,yr,hour,min,sec);
}

/* Close input and temp files.*/
static bool fswitch(const char *ar1, const char *ar3)
{
	fclose(fp1);
	fclose(fp3);
	if(x==0)
	{
		fp3=fopen(ar1,"w");
		fp1=fopen(ar3,"r");
		x=1;
	}
	else
	{
		fp1=fopen(ar1,"r");
		fp3=fopen(ar3,"w");
		x=0;
	}
	return fp1 && fp3;
}

static int match()
{
	int i, j, k=0, m=0;

	for (i=a1; i<b3-1; i++)
	{
		for(j=a2; j<b23; j++)
		{
			if(x1pts[i] == x2pts[j] && y1pts[i] == y2pts[j])
			{
				if(j < b23 - 1 && x1pts[i+1] == x2pts[j+1] && y1pts[i+1] == y2pts[j+1])
				{
					k=2; m=1;
					while(i+k < b3 && j+k < b23)
					{
						if(x1pts[i+k] == x2pts[j+k] && y1pts[i+k] == y2pts[j+k])
						{
							k++;	
						}
						else break;
					}
					fix(i,j,k-1,m);
					return m;
				}
				else if (j==0) continue;
				else if (x1pts[i+1] == x2pts[j-1] && y1pts[i+1] == y2pts[j-1])
				{
					k=2; m=-1;
					while(i+k < b3 && j-k >= 0)
					{
						if(x1pts[i+k] == x2pts[j-k] && y1pts[i+k] == y2pts[j-k])
						{
							k++;
						}
						else break;
					}
/*printf("In match: j= %d\n",j); */
					fix(i,j,k-1,m);
					return m;
				}
			}
		}
	}
	return m;
}

static void fix(int i, int j, int k, int m)
{
	int n;

/*printf("Write to output: %s\n",b1);*/
	fprintf(fp2, "%s,%d\n", label_columns.c_str(), bs * (k + 1));
	for(n=i; n<=i+k; n++)
		fprintf(fp2,"%lf,%lf\n",x1pts[n],y1pts[n]);

	if(i>a1)
	{
		fprintf(fp3, "%s,%d\n", label_columns.c_str(), bs * (i + 1 - a1));
		for(n=a1; n<=i; n++)
			fprintf(fp3,"%lf,%lf\n",x1pts[n],y1pts[n]);
	}
	a1 = i+k;
/*printf("In fix: j= %d\n",j); */

	if(j>a2 && m==1)
	{
		/* save limits of A2c for later*/
		if(j+k+1<b23) 
		{	
			aa[q]=j+k;
			ab[q]=b23;
			q++;
		}
		b23 = j+1;	
	}
	if(j-k>a2 && m==-1)
	{
		if(j+1<b23)
		{	
			aa[q]=j;
			ab[q]=b23;
			q++;
		}
		b23 = j-k+1;	
	}

	if(m==1 && j==a2)
		a2 = k;
	if(m==-1 && j-k==a2)
		a2 = j;
}
