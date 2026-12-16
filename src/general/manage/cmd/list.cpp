#define MAIN
#include <stdlib.h>
#include <string.h>
#include "local_proto.h"
#include <filesystem>
#include <string>
#ifdef HAVE_EXECV
#include <unistd.h>
#elif defined(HAVE_SPAWNV)
#include <process.h>
#endif
#include "list.h"

static struct Option *element;

#if defined(HAVE_SPAWNV) && !defined(HAVE_EXECV)
static std::string process_argument(const char *value)
{
    std::string argument = "\"";
    size_t backslashes = 0;
    for (const char *character = value; *character; ++character)
    {
        if (*character == '\\')
        {
            ++backslashes;
            continue;
        }
        argument.append(backslashes, '\\');
        if (*character == '"')
            argument.append(backslashes + 1, '\\');
        argument += *character;
        backslashes = 0;
    }
    argument.append(backslashes * 2, '\\');
    argument += '"';
    return argument;
}
#endif

static int full_listing(const char *element_name, char *mapset)
{
    const std::filesystem::path path = std::filesystem::path(G_gisbase()) /
        "etc" / "lister" / (std::string(element_name) + GRASS_EXECUTABLE_SUFFIX);
    const std::string program = path.string();
    /* The launcher checks execute permission. Fall back to the short list
     * if no executable lister is available for this element. */
#ifdef HAVE_EXECV
    char command[] = "g.list";
    char *const arguments[] = {command, mapset, nullptr};
    execv(program.c_str(), arguments);
#elif defined(HAVE_SPAWNV)
    const std::string argument = process_argument(mapset);
    const char *const arguments[] = {"g.list", argument.c_str(), nullptr};
    return static_cast<int>(_spawnv(_P_WAIT, program.c_str(), arguments));
#endif
    return -1;
}

int
main (int argc, char *argv[])
{
	int n;
	struct GModule *module;
	struct Option *mapset;
	struct Flag *full;

	init (argv[0]);

	module = G_define_module();
	module->description =
		"Lists available GRASS data base files "
		"of the user-specified data type to standard output.";

	element = G_define_option();
	element->key =      "type";
	element->key_desc = "datatype";
	element->type     = TYPE_STRING;
	element->required = YES;
	element->multiple = NO;
	element->description = "data type";
	std::string aliases;
	for (n = 0; n < nlist; ++n)
	{
	    if (n)
		aliases += ',';
	    aliases += list[n].alias;
	}
	element->options = G_store(aliases.c_str());

	mapset = G_define_option();
	mapset->key = "mapset";
	mapset->type = TYPE_STRING;
	mapset->required = NO;
	mapset->multiple = NO;
	mapset->description = "mapset to list (default: current search path)";

	full = G_define_flag();
	full->key = 'f';
	full->description = "verbose listing (also list map titles)";

	n = parse(argc, argv);

	char default_mapset[] = "";
	char *selected_mapset = mapset->answer ? mapset->answer : default_mapset;
	if (strcmp(selected_mapset, ".") == 0)
		selected_mapset = G_mapset();
	if (full->answer)
	{
		const int result = full_listing(list[n].element[0], selected_mapset);
		if (result >= 0)
			return result;
	}
	do_list(n, selected_mapset);
	return 0;
}

int
parse (int argc, char *argv[])
{
	int n;

	if (G_parser(argc, argv))
	{
		fprintf (stderr, "\nWhere %s is one of:\n", element->key);
		show_elements();
		exit(1);
	}
	for (n = 0 ; n < nlist; n++)
	{
		if (strcmp (list[n].alias, element->answer) == 0)
			break;
	}

	if (n >= nlist)
	{
		fprintf (stderr, "%s: - no such database %s\n",
		    element->answer, element->key);
		G_usage();
		fprintf (stderr, "\nWhere %s is one of:\n", element->key);
		show_elements();
		exit(1);
	}
	return n;
}
