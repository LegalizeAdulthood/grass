#define         SHORT           short
#define         TRUE    1
#define         FALSE   0

#define MELEMENT        struct Melement
MELEMENT {
    short       x, y;   /* grid coordinates */
    int         value;
    MELEMENT    *next, *prior;  /* next and prior element in row list */
    };

#define NEIGHBOR        struct neighbor
NEIGHBOR {
    double      distance;
    MELEMENT    *Mptr,          /* pointer to data in linked lists of input */
                **searchptr;    /* row search pointer that identified this
                                   neighbor */
    NEIGHBOR    *next;
    };

/* structure for search pointers which access a row list of MELEMENTs */
/* if latitude-longitude, ealive and walive prevent search collisions on a
   circular, doubly-linked list; else, list is linear (NULL terminated) and
   pointers to MELEMENT are set NULL to indicate end of search in a direction */
#define EW              struct ew
EW {
    MELEMENT    *east,  /* next eastward search in this row */
                *west,  /* next westward search in this row */
                *start; /* starting point of east and west search in this row */
    short       ealive, walive; /* used only for latitude-longitude,
                                   TRUE if search is active in this direction */
    EW          *next;
    };

#ifdef MAIN

struct Cell_head        window ;
CELL                    *cell, *mask;
double                  *rowlook, *collook,
			*lat_diff,	/* distances between latitudes */
                        ew2;

short                   ll;     /* TRUE if latitude-longitude projection */

/* function pointers for LL function substitutes */

int first_west(EW *search, SHORT col);
int first_west_LL(EW *search, SHORT col);
int         (*init_row_search) (EW *search, SHORT col);  /* function pointer */

int completed_row(EW *search);
int completed_row_LL(EW *search);
 /* function pointer */
int         (*comp_row_search) (EW *search);

int find_neighbors(EW *search, NEIGHBOR *head, SHORT row, SHORT col, int count, SHORT *found);
int find_neighbors_LL(EW *search, NEIGHBOR *head, SHORT row, SHORT col, int count, SHORT *found);
 /* function pointer */
int         (*locate_neighbors) (EW *search, NEIGHBOR *head, SHORT row,
                                       SHORT col, int count, SHORT *found);

int exhaust_search(EW *search, NEIGHBOR *head, SHORT row, SHORT col);
int exhaust_search_LL(EW *search, NEIGHBOR *head, SHORT row, SHORT col);
/* function pointer */
int         (*exhaust_row) (EW *search, NEIGHBOR *head, SHORT row, SHORT col);

double offset_distance(SHORT offset);
double offset_distance_LL(SHORT offset);
double      (*check_offset) (SHORT offset);  /* function pointer */

#endif

/* dist.cpp */
int G_begin_geodesic_distance_l(short rows, double axis, double eccentricity);
double LL_set_geodesic_distance_lat(double latitude);
double set_sdlmr(double longitude_difference);
int LL_set_geodesic_distance(double *row_lookup, int target, int sample);
double LL_geodesic_distance(double sine_half_longitude);
int free_dist_params(void);
/* ll.cpp */
int extend_west(EW *search);
int extend_east(EW *search);
double distance_LL(SHORT row, SHORT col, MELEMENT *sample);
int LL_lookup_tables(SHORT rows, SHORT cols);
/* main.cpp */
int lookup_and_function_ptrs(SHORT rows, SHORT cols);
int interpolate(MELEMENT *rows, SHORT height, SHORT width, SHORT data_rows, int count, int output, int mask);
int make_neighbors_list(EW *first, EW *last, EW *current, SHORT row, SHORT col, NEIGHBOR *head, int count);
int search(EW **cursor, NEIGHBOR *head, SHORT row, SHORT col, int count, SHORT *found, EW *last, SHORT direction);
int exhaust(EW **cursor, NEIGHBOR *head, SHORT row, SHORT col);
EW *next_row(EW *row, EW *end, SHORT *advanced, SHORT direction);
double triangulate(MELEMENT *sample, SHORT row, SHORT col);
int add_neighbor(MELEMENT **sample, NEIGHBOR *head, double distance, int count);
int replace_neighbor(MELEMENT **sample, NEIGHBOR *head, double distance);
int sort_neighbors(NEIGHBOR *head, double distance);
int free_row_lists(MELEMENT *rows, SHORT count);
MELEMENT *row_lists(SHORT rows, SHORT cols, SHORT *data_rows, int *samples, int fd, CELL *buffer);
int lookup_tables(SHORT rows, SHORT cols);
