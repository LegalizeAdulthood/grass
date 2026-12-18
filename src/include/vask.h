#ifndef GRASS_VASK_H
#define GRASS_VASK_H

#include	<signal.h>
#include	<curses.h>

#ifdef MAKE_VASK_LIB
#define 	MAX_ANSW	80
#define 	MAX_CONST	80
#define 	MAX_LINE	23

/**
*** target contains all the variable type that we will want to
*** be looking for.
**/
union target {
	char *c ;
	short *h ;
	int *i ;
	long *l ;
	float *f ;
	double *d ;
	double for_alignement;
};

static inline union target V_make_target(void *value, char type)
{
    union target result = {0};

    switch (type)
    {
    case 's': result.c = (char *)value; break;
    case 'i': result.i = (int *)value; break;
    case 'l': result.l = (long *)value; break;
    case 'f': result.f = (float *)value; break;
    case 'd': result.d = (double *)value; break;
    }

    return result;
}

/**
*** ans_rec contains all the information needed to go
*** and get an answer from the screen.
**/
struct ans_rec {
	union target targetptr ; 	/* pointer to value	*/
	int   var_type         ;	/* value type		*/
	int   row              ;	/* row position		*/
	int   col              ;	/* column position	*/
	int   length           ;	/* length of entry	*/
	int   decimal_places   ;	/* number of decimal places */
};

/**
*** page is an array of pointers to lines on a page.
**/
struct page {
	const char *line[MAX_LINE] ;
};

struct V_internal_
{
	struct	ans_rec	usr_answ[MAX_ANSW];
	struct	ans_rec	constant[MAX_CONST] ;

	struct	page	page;

	int	NUM_ANSW;
	int	NUM_CONST;
	int	NUM_LINE ;

	int	decimal_places;
	char    interrupt_msg[80];
};

/* one of the library routines (V_call) will define this struct */
extern struct V_internal_ V_internal_ ;

#endif

#ifdef __cplusplus
extern "C" {
#endif

int V_float_accuracy(int digits);
int V_call(void);
int V_intrpt_ok(void);
int V_intrpt_msg(const char *message);
int V_clear(void);
int V_const(void *value, char type, int row, int column, int length);
int V_error(const char *message);
int V_exit(void);
int V_init(void);
int V_init_screen(void);
int V_line(int line, const char *text);
int V_ques(void *value, char type, int row, int column, int length);
int V_dump_window(void);
int V_remove_trail(int length, char *answer);
int V_trim_decimal(char *text);

#ifdef __cplusplus
}
#endif

#endif
