#define  G_HELP_MAIN
#include <string.h>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>
#include <vector>
#include "gis.h"
#include "main.h"
#include "menu.h"
#include "help_proto.h"

static std::vector<std::string> phrases;
static std::vector<std::string> files;
#define MAX_FILE 100

static void init_phrases();
static const char *get_file_name(const char *phrase);

int main(int argc, char **argv)
{
	int	choice[1] ;
	int	menu_state ;
	char response[256] ;
	int Length ;
	int Prob ;
	char *Tablbuf ;
	char file_stack[MAX_FILE][512] ;
	char response_stack[MAX_FILE][80] ;
	int cur_line[MAX_FILE] ;
	int cur_hilite[MAX_FILE] ;
	int stack_ptr ;
	const char *file_name;
	char errbuf[600];

	const std::filesystem::path help =
	    std::filesystem::path(G_gisbase()) / "etc" / "help";
	std::error_code error;
	std::filesystem::current_path(help, error);
	if (error)
	    G_fatal_error("Directory: %s unavailable", help.string().c_str());

/*** Initialize the phrase to file lookup table ***/
	init_phrases() ;

/*** Initialize the menu   */
	P_menuinit();
	menu_state = MINIRESP ;

	strcpy(file_stack[0], INDEX_FILE) ;
	strcpy(response_stack[0],
	"GRASS ON-LINE HELP                     Press [q]uit to exit program");
	cur_hilite[0] = 1 ;
	cur_line[0] = 1 ;
	stack_ptr = 0 ;

	Prob = F_fetchfile (VERBOSE_FILE, &Tablbuf, &Length);
	P_writowin (TablW, Tablbuf, 1, Length, 4);

/*** Main loop */

	for(;;)
	{
		*response = 0 ;
		P_writowin(PlanetW, response_stack[stack_ptr], 1, 1, 1);

		F_menu(file_stack[stack_ptr], HELP_FILE, choice, response,
			&menu_state, &cur_line[stack_ptr], &cur_hilite[stack_ptr]  );

		if(*response == '\0')
			continue ;

		if(ESC == *response)
		{
			if (stack_ptr > 0)
				stack_ptr-- ;
			else
				do_leave() ;
			continue ;
		}

		file_name = get_file_name(response) ;

		if ( file_name == NULL )
		{
			snprintf(errbuf, sizeof(errbuf), "<%s> does not map to a file name", response) ;
			P_writowin (ErrorW, errbuf, 1, 1, 1);
			std::this_thread::sleep_for(std::chrono::seconds(5));
		}
		else if (stack_ptr >= MAX_FILE - 1)
		{
			P_writowin (ErrorW, "Too many help levels active", 1, 1, 1);
			std::this_thread::sleep_for(std::chrono::seconds(5));
		}
		else if (!std::ifstream(file_name))
		{
			snprintf(errbuf, sizeof(errbuf), "File <%s> not accessible", file_name) ;
			P_writowin (ErrorW, errbuf, 1, 1, 1);
			std::this_thread::sleep_for(std::chrono::seconds(5));
		}
		else
		{
			stack_ptr++ ;
			snprintf(file_stack[stack_ptr], sizeof(file_stack[stack_ptr]), "%s", file_name);
			snprintf(response_stack[stack_ptr], sizeof(response_stack[stack_ptr]), "%s", response);
			cur_line[stack_ptr] = 1 ;
			cur_hilite[stack_ptr] = 1 ;
		}
	}
}

static const char *get_file_name(const char *phrase)
{
    for (std::size_t i = 0; i < phrases.size(); ++i)
        if (phrases[i] == phrase)
            return files[i].c_str();
    return nullptr;
}

static void init_phrases()
{
    std::ifstream lookup(LOOKUP);
    if (!lookup)
        G_fatal_error("lookup-file <%s> unavailable.", LOOKUP);

    std::string phrase;
    std::string file;
    while (std::getline(lookup, phrase) && std::getline(lookup, file))
    {
        if (!phrase.empty() && phrase.back() == '\r')
            phrase.pop_back();
        if (!file.empty() && file.back() == '\r')
            file.pop_back();
        phrases.push_back(phrase);
        files.push_back(file);
    }
}
