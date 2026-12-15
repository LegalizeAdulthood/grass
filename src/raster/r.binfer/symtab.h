/*
**                               
** Filename: symtab.h
**                                 
**                                  
** Author: Kurt A. Buehler           
** Date: Fri Feb 10 08:41:42 EST 1989
** Version: 1.0                        
**                                      
*/


#include "gis.h"

#define AttributeSymbol    0
#define ValueSymbol        1
#define HeadSymbol         2


#define UnknownAttribute       0
#define LayerAttribute         1
#define ContextAttribute       2
#define SubjectiveAttribute    3
#define InferredAttribute      4

#define SYMMAP "unknown", "layer", "context", "subjective", "inferred"


#define AspectColors     0
#define GreyScale        1
#define HistoGreyScale   2
#define Rainbow          3
#define Ramp             4
#define Random           5
#define RYG              6
#define Wave             7


struct symtab {
    char *name;             
    int s_type;            
    union _element {
        struct attribute *att;    
        struct value     *val;    
    } element;
    char *question;    
    char reclass[256];    
    char reclassname[256];    
    int stripped;
    int colortable;
    struct symtab *next;        
};

struct attribute {
    char *name;    
    int a_type;    
    int fildes;
    char *mapset;
    CELL *cellbuf;
    CELL *cellptr;
    struct Cell_head window;
    int num_vals;   
    
    struct names *dets;    
};

struct value {
    char *name;    
    int v_type;    
    union _val {    
        struct layer_val *layer;
        struct context *cont;
        struct subjective *subj;
        struct inferred *infr;
    } desc;
};

struct layer_val {
    int truthflag;        
    CELL cat_num;         
    int first_assigned;        
    struct prob *list;    
};

struct context {
    int truthflag;        
    int first_assigned;        
    struct prob *list;    
};

struct subjective {
    int truthflag;        
    int first_assigned;        
    struct prob *list;    
};

struct inferred {
    double prior_prob;    
    double inf_prob;        
    int fildes;
    CELL *cellbuf;
    CELL *cellptr;
    struct Cell_head window;
};

struct list_o_probs {
    struct prob *prob;
    struct list_o_probs *next;
};

struct prob {
    double probability;    
    struct prob *next;    
};

struct names {
    char *name;        
    struct names *next;    
};

#ifdef MAIN
struct symtab yyparse_return;
#else
extern struct symtab yyparse_return;
#endif

struct symtab *s_create(char *name, int type, int data_type);
void v_create(struct symtab *symbol, int type);
struct symtab *s_find(char *name);
int dump_sym_tab(struct symtab *symbol);
char *strip_quotes(char *text);
char *strsave(const char *text);


/* engine.c */
int engine(struct symtab *symbol, char *result);
int open_files(struct symtab *symbol, char *result);
int get_maprows(struct symtab *symbol, int index);
struct prob *get_product_list(struct symtab *symbol, double *sum);
int free_product_list(struct prob *probabilities);
int store_final_prob(struct symtab *symbol, struct prob *probabilities, double sum, int column);
int write_maprow(struct symtab *symbol);
int close_files(struct symtab *symbol, char *result);
int write_support(struct symtab *symbol, char *result);
int do_cats(struct symtab *symbol, char *result);
/* flags.c */
int set_context_flags(struct symtab *symbol);
int set_subjective_flags(struct symtab *symbol);
int set_layer_flags(struct symtab *symbol);
int set_flags(struct symtab *symbol, int index);
int get_value(struct symtab *symbol);
/* misc.c */
struct symtab *index_to_att(struct symtab *symbol, int type, int offset);
struct symtab *index_to_val(struct symtab *symbol, int index);
/* reclass.c */
int do_reclass(struct symtab *symbol);
int cleanup_reclass(struct symtab *symbol);
/* table.c */
int check_table(struct symtab *symbol, int index);
int map_prob(struct symtab *symbol);
struct prob *string_to_list(char *text);
