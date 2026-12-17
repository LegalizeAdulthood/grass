/**********************************************************************
 *
 *   G_clear_screen()
 *
 *   clears the terminal screen
 *
 **********************************************************************/
#include <cstdlib>
#include "config.h"
#include "gis.h"
#include <gis/gis_terminal.h>

#ifdef HAVE_CONSOLE_SCREEN_BUFFER
#include <windows.h>
#endif

int G_clear_screen()
{
    if (!gis_isatty(1))
        return 0;

#ifdef HAVE_CONSOLE_SCREEN_BUFFER
    const HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(output, &info))
    {
        const COORD origin = {0, 0};
        const DWORD cells = static_cast<DWORD>(info.dwSize.X) * info.dwSize.Y;
        DWORD written;
        FillConsoleOutputCharacterA(output, ' ', cells, origin, &written);
        FillConsoleOutputAttribute(output, info.wAttributes, cells, origin, &written);
        SetConsoleCursorPosition(output, origin);
    }
#else
    std::system("clear");
#endif

    return 0;
}
