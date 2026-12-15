#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"
#if defined(HAVE_UNISTD_H)
#include <unistd.h>
#elif defined(HAVE_IO_H)
#include <io.h>
#endif
#include "gis.h"

int main(int argc, char *argv[])
{
    int n;
    char *name, *value, *ptr;
    struct Option *get, *set;
    struct GModule *module;
    
    G_set_program_name(argv[0]);
    G_no_gisinit();

    module = G_define_module();
    static char module_description[] = "Outputs the user's current GRASS variable settings.";
    module->description = module_description;

    get               = G_define_option() ;
    static char get_key[] = "get";
    get->key = get_key;
    get->type         = TYPE_STRING ;
    static char get_description[] = "GRASS variable to get";
    get->description = get_description;
    static char get_key_desc[] = "VARIABLE";
    get->key_desc = get_key_desc;
    get->required     = NO;

    set               = G_define_option() ;
    static char set_key[] = "set";
    set->key = set_key;
    set->type         = TYPE_STRING ;
    static char set_description[] = "GRASS variable to set";
    set->description = set_description;
    static char set_key_desc[] = "\"VARIABLE=value\"";
    set->key_desc = set_key_desc;
    set->required     = NO;
    
    /* Print or optionally set environment variables */
    if (argc == 1)
    {
#if defined(HAVE_UNISTD_H)
        const bool tty = isatty(fileno(stdout)) != 0;
#elif defined(HAVE_IO_H)
        const bool tty = _isatty(_fileno(stdout)) != 0;
#else
        const bool tty = false;
#endif
        for (n=0; (name = G_env_name (n)); n++)
        {
            if ((value = G_getenv_optional(name)))
            {
                if (tty)
                    fprintf (stdout,"%s=%s\n", name, value);
                else
                {
                    fprintf(stdout, "%s='", name);
                    for (const char *character = value; *character; ++character)
                    {
                        if (*character == '\'')
                            fputs("'\\''", stdout);
                        else
                            fputc(*character, stdout);
                    }
                    fputs("';\n", stdout);
                }
            }
        }
        return 0;
    }

    if (G_parser(argc, argv) < 0)
       exit(-1);

    if (get->answer != NULL)
    {
	value = G_getenv_optional (get->answer) ;
	if (value != NULL)
	    fprintf (stdout, "%s\n", value);
	return 0;
    }

    if (set->answer != NULL)
    {
	value = NULL ;
	name = set->answer ;
	ptr = strchr (name, '=') ;
	if (ptr != NULL)
	{ 
	    *ptr = '\0';
	    value = ptr + 1;
	}
	/* Allow unset without '=' sign */
	if (value != NULL && *value == '\0')
	  value = NULL ;
	  
        G_setenv (name, value) ;

	return 0;
    }
	
    /* Something's wrong if we got this far */
    G_usage();
    return -1;
}
