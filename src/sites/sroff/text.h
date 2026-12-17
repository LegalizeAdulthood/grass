#define TEXT struct _text
#define TEXT_LIST struct _textlist
TEXT
{
	char *buf;
	TEXT *next;
};
TEXT_LIST
{
	TEXT *first;
	TEXT *last;
	TEXT *cur;
};
/* text.c */
int add_text(TEXT_LIST *text, char *buffer);
int initialize_text_list(TEXT_LIST *text);
int rewind_text_list(TEXT_LIST *text);
int next_text(TEXT_LIST *text, char **buffer);
int free_text_list(TEXT_LIST *text);
int count_text(TEXT_LIST *text);
int output_text(TEXT_LIST *text);
