#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <io.h>
#include <string>
#include <string_view>
#include "monitor_pipe.h"
#include "graph.h"
#include "process_argument.h"

int main(int argc, char *argv[])
{
    if (argc != 3)
        return 1;

    const std::string name = "event-fixture-" + std::to_string(GetCurrentProcessId());
    const std::filesystem::path signal = std::filesystem::temp_directory_path() / name;
    std::filesystem::remove(signal);
    if (_putenv_s("GRASS_MONITOR_EVENT_FILE", signal.string().c_str()))
        return 1;

    std::string command = process_argument(argv[1]) + " " + name + " - unused";
    STARTUPINFOA startup = {};
    startup.cb = sizeof startup;
    PROCESS_INFORMATION child = {};
    if (!CreateProcessA(argv[1], command.data(), nullptr, nullptr, FALSE,
                        CREATE_NO_WINDOW, nullptr, nullptr, &startup, &child))
        return 1;
    CloseHandle(child.hThread);

    int client = -1;
    const bool active = std::string_view(argv[2]) == "connection";
    const ULONGLONG deadline = GetTickCount64() + 5000;
    while (!monitor_pipe_exists(name.c_str()) && GetTickCount64() < deadline)
        Sleep(5);
    const bool listening = monitor_pipe_exists(name.c_str());
    bool connected = !active;
    if (listening && active)
    {
        client = monitor_pipe_connect(name.c_str());
        if (client >= 0)
        {
            const unsigned char begin[] = {COMMAND_ESC, BEGIN};
            connected = _write(client, begin, sizeof begin) == sizeof begin;
            while (connected)
            {
                unsigned char reply = 0;
                connected = monitor_pipe_wait_for_data(client, 1000) && _read(client, &reply, 1) == 1;
                if (reply == COMMAND_ESC)
                    break;
            }
        }
    }

    {
        const std::ofstream event(signal);
    }
    const bool stopped = WaitForSingleObject(child.hProcess, 5000) == WAIT_OBJECT_0;
    DWORD status = 1;
    if (stopped)
        GetExitCodeProcess(child.hProcess, &status);
    else
        TerminateProcess(child.hProcess, 1);
    if (client >= 0)
        _close(client);
    CloseHandle(child.hProcess);
    std::filesystem::remove(signal);
    return listening && connected && stopped && status == 0 ? 0 : 1;
}
