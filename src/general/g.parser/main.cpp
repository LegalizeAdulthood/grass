#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#ifdef HAVE_EXECV
#include <unistd.h>
#elif defined(HAVE_SPAWNVP)
#include <process.h>
#include "process_argument.h"
#endif

#include "gis.h"

enum state
{
    S_TOPLEVEL,
    S_MODULE,
    S_FLAG,
    S_OPTION
};

struct context {
    struct GModule *module;
    struct Option *option;
    struct Flag *flag;
    struct Option *first_option;
    struct Flag *first_flag;
    int state;
    FILE *fp;
    int line;
};

static void parse_toplevel(struct context *ctx, const char *cmd)
{
    if (G_strcasecmp(cmd, "module") == 0)
    {
	ctx->state = S_MODULE;
	ctx->module = G_define_module();
	return;
    }

    if (G_strcasecmp(cmd, "flag") == 0)
    {
	ctx->state = S_FLAG;
	ctx->flag = G_define_flag();
	if (!ctx->first_flag)
	    ctx->first_flag = ctx->flag;
	return;
    }

    if (G_strcasecmp(cmd, "option") == 0)
    {
	ctx->state = S_OPTION;
	ctx->option = G_define_option();
	if (!ctx->first_option)
	    ctx->first_option = ctx->option;
	return;
    }

    fprintf(stderr, "Unknown command \"%s\" at line %d\n",
	    cmd, ctx->line);
}

static void parse_module(struct context *ctx, const char *cmd, const char *arg)
{
    if (G_strcasecmp(cmd, "description") == 0)
    {
	ctx->module->description = G_store(arg);
	return;
    }

    if (G_strcasecmp(cmd, "end") == 0)
    {
	ctx->state = S_TOPLEVEL;
	return;
    }

    fprintf(stderr, "Unknown module parameter \"%s\" at line %d\n",
	    cmd, ctx->line);
}

static void parse_flag(struct context *ctx, const char *cmd, const char *arg)
{
    if (G_strcasecmp(cmd, "key") == 0)
    {
	ctx->flag->key = arg[0];
	return;
    }

    if (G_strcasecmp(cmd, "answer") == 0)
    {
	ctx->flag->answer = atoi(arg);
	return;
    }

    if (G_strcasecmp(cmd, "description") == 0)
    {
	ctx->flag->description = G_store(arg);
	return;
    }

    if (G_strcasecmp(cmd, "end") == 0)
    {
	ctx->state = S_TOPLEVEL;
	return;
    }

    fprintf(stderr, "Unknown flag parameter \"%s\" at line %d\n",
	    cmd, ctx->line);
}

static int parse_type(struct context *ctx, const char *arg)
{
    if (G_strcasecmp(arg, "integer") == 0)
	return TYPE_INTEGER;

    if (G_strcasecmp(arg, "double") == 0)
	return TYPE_DOUBLE;

    if (G_strcasecmp(arg, "string") == 0)
	return TYPE_STRING;

    fprintf(stderr, "Unknown type \"%s\" at line %d\n",
	    arg, ctx->line);

    return TYPE_STRING;
}

static int parse_boolean(struct context *ctx, const char *arg)
{
    if (G_strcasecmp(arg, "yes") == 0)
	return YES;

    if (G_strcasecmp(arg, "no") == 0)
	return NO;

    fprintf(stderr, "Unknown boolean value \"%s\" at line %d\n",
	    arg, ctx->line);

    return NO;
}

static void parse_option(struct context *ctx, const char *cmd, const char *arg)
{
    if (G_strcasecmp(cmd, "key") == 0)
    {
	ctx->option->key = G_store(arg);
	return;
    }

    if (G_strcasecmp(cmd, "type") == 0)
    {
	ctx->option->type = parse_type(ctx, arg);
	return;
    }

    if (G_strcasecmp(cmd, "required") == 0)
    {
	ctx->option->required = parse_boolean(ctx, arg);
	return;
    }

    if (G_strcasecmp(cmd, "multiple") == 0)
    {
	ctx->option->multiple = parse_boolean(ctx, arg);
	return;
    }

    if (G_strcasecmp(cmd, "options") == 0)
    {
	ctx->option->options = G_store(arg);
	return;
    }

    if (G_strcasecmp(cmd, "key_desc") == 0)
    {
	ctx->option->key_desc = G_store(arg);
	return;
    }

    if (G_strcasecmp(cmd, "description") == 0)
    {
	ctx->option->description = G_store(arg);
	return;
    }

    if (G_strcasecmp(cmd, "answer") == 0)
    {
	ctx->option->answer = G_store(arg);
	return;
    }

    if (G_strcasecmp(cmd, "gisprompt") == 0)
    {
	ctx->option->gisprompt = G_store(arg);
	return;
    }

    if (G_strcasecmp(cmd, "end") == 0)
    {
	ctx->state = S_TOPLEVEL;
	return;
    }

    fprintf(stderr, "Unknown option parameter \"%s\" at line %d\n",
	    cmd, ctx->line);
}

static bool set_script_option(const std::string &name, const char *value)
{
#ifdef HAVE_SETENV
    const int result = setenv(name.c_str(), value, 1);
#elif defined(HAVE_PUTENV_S)
    const int result = _putenv_s(name.c_str(), value);
#else
    const std::string assignment = name + '=' + value;
    const int result = putenv(G_store(assignment.c_str()));
#endif
    if (result != 0)
        perror(name.c_str());
    return result == 0;
}

static int run_script(char *filename, const std::string &interpreter_line)
{
#ifdef HAVE_EXECV
    (void)interpreter_line;
    char parsed[] = "@ARGS_PARSED@";
    char *const arguments[] = {filename, parsed, nullptr};
    execv(filename, arguments);
#elif defined(HAVE_SPAWNVP)
    const std::string script(filename);
    const bool python = interpreter_line.find("python") != std::string::npos ||
                        (script.size() >= 3 && script.compare(script.size() - 3, 3, ".py") == 0);
    const char *program = python ? getenv("GRASS_PYTHON") : nullptr;
    if (!program || !*program)
        program = python ? "python" : "sh";
    const std::string script_argument = process_argument(filename);
    const char *const arguments[] = {python ? "python" : "sh",
                                    script_argument.c_str(), "@ARGS_PARSED@", nullptr};
    const intptr_t result = _spawnvp(_P_WAIT, program, arguments);
    if (result >= 0)
        return static_cast<int>(result);
#endif
    perror(filename);
    return 1;
}

int main(int argc, char *argv[])
{
    struct context ctx;
    struct Option *option;
    struct Flag *flag;
    char *filename;
    std::string interpreter_line;

    ctx.module = NULL;
    ctx.option = NULL;
    ctx.flag = NULL;
    ctx.first_option = NULL;
    ctx.first_flag = NULL;
    ctx.state = S_TOPLEVEL;

    if (argc < 2)
    {
	fprintf(stderr, "Usage: %s <filename> [<argument> ...]\n", argv[0]);
	return 1;
    }

    filename = argv[1];

    ctx.fp = fopen(filename, "r");
    if (!ctx.fp)
    {
	perror("Unable to open script file");
	return 1;
    }

    G_gisinit(filename);

    for (ctx.line = 1; ; ctx.line++)
    {
	char buff[4096];
	char *cmd, *arg;
	char empty_value[] = "";

	if (!fgets(buff, sizeof(buff), ctx.fp))
	    break;
	if (ctx.line == 1 && strncmp(buff, "#!", 2) == 0)
	    interpreter_line = buff;

	arg = strchr(buff, '\n');
	if (!arg)
	{
	    fprintf(stderr, "Line too long or missing newline at line %d\n", ctx.line);
	    return 1;
	}
	*arg = '\0';

	if (buff[0] != '#' || buff[1] != '%')
	    continue;

	cmd = buff + 2;
	G_strip(cmd);

	arg = strchr(cmd, ':');

	if (arg)
	{
	    *(arg++) = '\0';
	    G_strip(cmd);
	    G_strip(arg);
	}
	else
	    arg = empty_value;

	switch (ctx.state)
	{
	case S_TOPLEVEL:	parse_toplevel(&ctx, cmd);	break;
	case S_MODULE:		parse_module  (&ctx, cmd, arg);	break;
	case S_FLAG:		parse_flag    (&ctx, cmd, arg);	break;
	case S_OPTION:		parse_option  (&ctx, cmd, arg);	break;
	}
    }

    if (fclose(ctx.fp) != 0)
    {
	perror("Error closing script file");
	return 1;
    }

    if (G_parser(argc - 1, argv + 1) < 0)
	return 1;

    for (flag = ctx.first_flag; flag; flag = flag->next_flag)
    {
        const std::string name = std::string("GIS_FLAG_") + flag->key;
        if (!set_script_option(name, flag->answer ? "1" : "0"))
            return 1;
    }

    for (option = ctx.first_option; option; option = option->next_opt)
    {
        const std::string name = std::string("GIS_OPT_") + option->key;
        if (!set_script_option(name, option->answer ? option->answer : "(null)"))
            return 1;
    }

    return run_script(filename, interpreter_line);
}
