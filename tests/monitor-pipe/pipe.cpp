#include <array>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>
#include "monitor_pipe.h"
#include "graph.h"
#include "raster.h"

namespace
{
bool serve_client(HANDLE endpoint)
{
    if (!ConnectNamedPipe(endpoint, nullptr) && GetLastError() != ERROR_PIPE_CONNECTED)
        return false;

    std::array<unsigned char, 2> request = {};
    DWORD size = 0;
    if (!ReadFile(endpoint, request.data(), static_cast<DWORD>(request.size()), &size, nullptr) ||
        size != request.size() || request[0] != COMMAND_ESC || request[1] != BEGIN)
        return false;

    std::array<unsigned char, BEGIN_SYNC_COUNT + 1> response = {};
    response.back() = COMMAND_ESC;
    if (!WriteFile(endpoint, response.data(), static_cast<DWORD>(response.size()), &size, nullptr) ||
        size != response.size())
        return false;
    return FlushFileBuffers(endpoint) && DisconnectNamedPipe(endpoint);
}
}

int main()
{
    const std::string name = "fixture-" + std::to_string(GetCurrentProcessId());
    const std::filesystem::path base =
        std::filesystem::temp_directory_path() / ("grass pipe " + name);
    std::filesystem::create_directories(base / "etc");
    std::ofstream profile(base / "etc/monitorcap");
    profile << name << ":fixture:Named pipe test:unused::none\n";
    profile.close();
    if (!profile || _putenv_s("GISBASE", base.string().c_str()) ||
        _putenv_s("MONITOR_OVERRIDE", name.c_str()))
        return 1;

    const HANDLE endpoint = monitor_pipe_listen(name.c_str());
    if (endpoint == INVALID_HANDLE_VALUE)
        return 1;
    bool server_ok = false;
    std::thread server([&] {
        server_ok = serve_client(endpoint) && serve_client(endpoint);
        CloseHandle(endpoint);
    });

    R_open_quiet();
    const int first = R_open_driver();
    if (!first)
        R_release_driver();
    R_open_quiet();
    const int second = R_open_driver();
    if (!second)
        R_release_driver();
    server.join();

    R_parse_monitorcap(MON_CLOSE, nullptr);
    std::filesystem::remove_all(base);
    return !first && !second && server_ok ? 0 : 1;
}
