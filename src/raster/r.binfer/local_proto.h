/* gram.c */
int yyparse(void);
/* main.c */
int yyerror(const char *message);
int parse_arglist(int argc, char **argv);
/* misc.c */
int nonfatal(const char *message);
int fatal(const char *message);
char *strip_quotes(char *text);
/* symtab.c */
int init(void);
[[noreturn]] void yyfatal(const char *message);
int add_name(char *name);
int add_prob_list(char *list);
int ExecuteReclass(char *file);
/* yywrap.c */
extern "C" int yywrap(void);
