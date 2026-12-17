#ifndef GRASS_SITES_SWEEP_H
#define GRASS_SITES_SWEEP_H

#include <cstddef>

extern int triangulate, sorted, plot, debug;

struct	Freenode	{
struct	Freenode	*nextfree;
};
struct	Freelist	{
struct	Freenode	*head;
int			nodesize;
};

extern double xmin, xmax, ymin, ymax, deltax, deltay;


struct Point	{
double x,y;
};

/* structure used both for sites and for vertices */
struct Site	{
struct	Point	coord;
int		sitenbr;
int		refcnt;
};


extern struct	Site	*sites;
extern int		nsites;
extern int		siteidx;
extern int		sqrt_nsites;
extern int		nvertices;
extern struct 	Freelist sfl;
extern struct	Site	*bottomsite;


struct Edge	{
double		a,b,c;
struct	Site 	*ep[2];
struct	Site	*reg[2];
int		edgenbr;
};
#define le 0
#define re 1
extern int nedges;
extern struct	Freelist efl;

struct Halfedge;

/* sw_edgelist.cpp */
int ELinitialize(void);
Halfedge *HEcreate(Edge *edge, int side);
int ELinsert(Halfedge *left, Halfedge *entry);
Halfedge *ELgethash(int bucket);
Halfedge *ELleftbnd(Point *point);
int ELdelete(Halfedge *edge);
struct Halfedge *ELright(Halfedge *edge);
struct Halfedge *ELleft(Halfedge *edge);
struct Site *leftreg(Halfedge *edge);
struct Site *rightreg(Halfedge *edge);
/* sw_geometry.cpp */
int geominit(void);
Edge *bisect(Site *first, Site *second);
Site *intersect(Halfedge *left, Halfedge *right);
int right_of(Halfedge *edge, Point *point);
int endpoint(Edge *edge, int side, Site *site);
double dist(Site *first, Site *second);
int makevertex(Site *site);
int deref(Site *site);
int ref(Site *site);
/* sw_heap.cpp */
int PQinsert(Halfedge *edge, Site *vertex, double offset);
int PQdelete(Halfedge *edge);
int PQbucket(Halfedge *edge);
int PQempty(void);
struct Point PQ_min(void);
struct Halfedge *PQextractmin(void);
int PQinitialize(void);
/* sw_main.c */
int scomp(const void *left, const void *right);
struct Site *nextone(void);
int readsites(void);
struct Site *readone(void);
/* sw_memory.cpp */
int freeinit(Freelist *list, int size);
char *getfree(Freelist *list);
int makefree(Freenode *node, Freelist *list);
char *myalloc(std::size_t size);
/* sw_output.c */
int openpl(void);
int line(int x_start, int y_start, int x_end, int y_end);
int circle(int x, int y, int radius);
int range(int x_min, int y_min, int x_max, int y_max);
int out_bisector(Edge *edge);
int out_ep(Edge *edge);
int out_vertex(Site *site);
int out_site(Site *site);
int out_triple(Site *left, Site *right, Site *bottom);
int plotinit(void);
int clip_line(Edge *edge);
/* sw_voronoi.cpp */
int voronoi(int triangulate, Site *(*next_site)(void));

struct Halfedge {
struct Halfedge	*ELleft, *ELright;
struct Edge	*ELedge;
int		ELrefcnt;
    bool deleted;
char		ELpm;
struct	Site	*vertex;
double		ystar;
struct	Halfedge *PQnext;
};

extern struct   Freelist	hfl;
extern struct	Halfedge *ELleftend, *ELrightend;
extern int 	ELhashsize;
extern struct	Halfedge **ELhash;


extern int PQhashsize;
extern struct	Halfedge *PQhash;
extern int PQcount;
extern int PQmin;

#endif
