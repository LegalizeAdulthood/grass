#include <chrono>
#include <cstdlib>
#include <thread>
#include "help_proto.h"
#include "menu.h"

[[noreturn]] void do_leave()
{
	P_writowin(PlanetW, "Exiting GRASS help system", 1, 1, 1);
	std::this_thread::sleep_for(std::chrono::seconds(1));
	P_menuexit();
	std::exit(0);
}
