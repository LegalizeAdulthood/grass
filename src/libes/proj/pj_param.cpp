/* put parameters in linked list and retrieve */
#ifndef lint
static const char SCCSID[]="@(#)pj_param.c	4.4	93/06/12	GIE	REL";
#endif
#include "projects.h"
#include <stdio.h>
#include <string.h>
	paralist * /* create parameter list entry */
pj_mkparam(const char *str) {
	paralist *parameter;

	if (parameter = (paralist *)pj_malloc(sizeof(paralist) + strlen(str))) {
		parameter->used = 0;
		parameter->next = 0;
		if (*str == '+')
			++str;
		(void)strcpy(parameter->param, str);
	}
	return parameter;
}

/************************************************************************/
/*                              pj_param()                              */
/*                                                                      */
/*      Test for presence or get parameter value.  The first            */
/*      character in `opt' is a parameter type which can take the       */
/*      values:                                                         */
/*                                                                      */
/*       `t' - test for presence, return TRUE/FALSE in PVALUE.i         */
/*       `i' - integer value returned in PVALUE.i                       */
/*       `d' - simple valued real input returned in PVALUE.f            */
/*       `r' - degrees (DMS translation applied), returned as           */
/*             radians in PVALUE.f                                      */
/*       `s' - string returned in PVALUE.s                              */
/*       `b' - test for t/T/f/F, return in PVALUE.i                     */
/*                                                                      */
/************************************************************************/

	PVALUE /* test for presence or get parameter value */
pj_param(paralist *pl, const char *opt) {
	int type;
	unsigned l;
	PVALUE value;
	char *argument;

	type = *opt++;
	/* simple linear lookup */
	l = strlen(opt);
	while (pl && !(!strncmp(pl->param, opt, l) &&
	  (!pl->param[l] || pl->param[l] == '=')))
		pl = pl->next;
	if (type == 't')
		value.i = pl != 0;
	else if (pl) {
		pl->used |= 1;
		argument = pl->param + l;
		if (*argument == '=')
			++argument;
		switch (type) {
		case 'i':	/* integer input */
			value.i = atoi(argument);
			break;
		case 'd':	/* simple real input */
			value.f = atof(argument);
			break;
		case 'r':	/* degrees input */
			value.f = dmstor(argument, 0);
			break;
		case 's':	/* char string */
			value.s = argument;
			break;
		case 'b':	/* boolean */
			switch (*argument) {
			case 'F': case 'f':
				value.i = 0;
				break;
			case '\0': case 'T': case 't':
				value.i = 1;
				break;
			default:
				pj_errno = -8;
				value.i = 0;
				break;
			}
			break;
		default:
bum_type:	/* note: this is an error in parameter, not a user error */
			fprintf(stderr, "invalid request to pj_param, fatal\n");
			exit(1);
		}
	} else /* not given */
		switch (type) {
		case 'b':
		case 'i':
			value.i = 0;
			break;
		case 'd':
		case 'r':
			value.f = 0.;
			break;
		case 's':
			value.s = 0;
			break;
		default:
			goto bum_type;
		}
	return value;
}
