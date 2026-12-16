/***************************************************************/
/*                                                             */
/*        cost.h    in   ~/src/Gcost                           */
/*                                                             */
/*      This header file defines the data structure of a       */
/*      point structure containing various attributes of       */
/*      a grid cell.                                           */
/*                                                             */
/***************************************************************/

struct cost{
    double  min_cost;
    int row;
    int col;
    struct cost *lower;
    struct cost *higher;
    struct cost *above;
};

/* btree.cpp */
struct cost *insert(double, int, int);
struct cost *find(double, int, int);
struct cost *get_lowest(void);
int show(struct cost *cell);
int show_all();
int delete_cost(struct cost *cell);
int check(char *, struct cost *cell);
/***************************************************************/
