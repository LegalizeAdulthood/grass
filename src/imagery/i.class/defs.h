#include <signal.h>
#include "imagery.h"
#include <curses.h>
#include "point.h"

/* this is a curses structure */
typedef struct
{
    int top, left, bottom, right;
} Window;

/* this is a graphics structure */
typedef struct
{
    int top, bottom ,left, right;
    int nrows, ncols;
    struct
    {
	int configured;
	struct Cell_head head;
	char name[30];
	char mapset[30];
	int top, bottom ,left, right;
	double ew_res, ns_res;	/* original map resolution */
    } cell;
} View;


typedef struct
{
    int   type;         /* object type */
    int (*menu_handler)(void);	/* routine to handle the event */
    int (*pointer_handler)(int x, int y, int button);
    const char *label;	/* label to display if MENU or OPTION */
    int   binding;      /* OPTION bindings */
    int  *status;	/* MENU,OPTION status */
    int top,bottom,left,right;
} Objects;

#define MENU_OBJECT 1
#define OPTION_OBJECT 2
#define INFO_OBJECT 3
#define OTHER_OBJECT 4


#define MENU(label,handler,status) \
	{MENU_OBJECT,handler,NULL,label,0,status,0,0,0,0}
#define OPTION(label,binding,status) \
	{OPTION_OBJECT,NULL,NULL,label,binding,status,0,0,0,0}
#define INFO(label,status) \
	{INFO_OBJECT,NULL,NULL,label,0,status,0,0,0,0}
#define OTHER(handler,status) \
	{OTHER_OBJECT,NULL,handler,NULL,0,status,0,0,0,0}


struct signalflag
{
	volatile sig_atomic_t interrupt;
};

#define OVER_WRITE 1
#define OVER_LAY 0

#define MAX_VERTEX 100
struct region
{
        struct
        {
                int define;
                int completed;
                int filled;
		int saved;
        } area;

        int npoints;
        POINT point[MAX_VERTEX];
	View *view;

        int saved_npoints;
        POINT saved_point[MAX_VERTEX];
	View *saved_view;

        int vertex_npoints;
        POINT vertex[MAX_VERTEX];

        int perimeter_npoints;
        POINT *perimeter;

} ;
extern int edge_order(const void *left, const void *right);

/* the mouse buttons and the numbers they return */
#define LEFT_BUTTON 1
#define MIDDLE_BUTTON 2
#define RIGHT_BUTTON 3

#define MAX_CATS 256

#define NORMAL_FONT "romans"
#define GREEK_FONT "greeks"
#define NORMAL_TEXT_SIZE 15

#define AFTER_STD 1
#define BEFORE_STD 0

#define MASK "MASK"
