#include "monitor_pipe.h"

#include <fcntl.h>
#include <io.h>
#include <sddl.h>
#include <string>
#include <vector>

namespace
{
std::wstring current_user()
{
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return {};

    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    std::vector<unsigned char> buffer(size);
    const bool queried = size && GetTokenInformation(token, TokenUser, buffer.data(), size, &size);
    CloseHandle(token);
    if (!queried)
        return {};

    LPWSTR text = nullptr;
    const TOKEN_USER *user = reinterpret_cast<const TOKEN_USER *>(buffer.data());
    if (!ConvertSidToStringSidW(user->User.Sid, &text))
        return {};
    const std::wstring sid(text);
    LocalFree(text);
    return sid;
}

std::wstring pipe_name(const char *name, const std::wstring &user)
{
    if (!name || !*name || user.empty())
        return {};
    std::wstring path = L"\\\\.\\pipe\\grass-" + user + L"-";
    for (; *name; ++name)
    {
        const char character = *name;
        if (!((character >= 'a' && character <= 'z') ||
              (character >= 'A' && character <= 'Z') ||
              (character >= '0' && character <= '9') ||
              character == '_' || character == '-' || character == '.'))
            return {};
        path += character;
    }
    return path;
}
}

HANDLE monitor_pipe_listen(const char *name, DWORD flags)
{
    const std::wstring user = current_user();
    const std::wstring path = pipe_name(name, user);
    if (path.empty())
        return INVALID_HANDLE_VALUE;

    const std::wstring access = L"D:P(A;;GA;;;" + user + L")";
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(access.c_str(), SDDL_REVISION_1,
                                                             &descriptor, nullptr))
        return INVALID_HANDLE_VALUE;

    SECURITY_ATTRIBUTES security = {sizeof security, descriptor, FALSE};
    HANDLE pipe = CreateNamedPipeW(path.c_str(),
        PIPE_ACCESS_DUPLEX | FILE_FLAG_FIRST_PIPE_INSTANCE | flags,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS,
        1, 4096, 4096, 5000, &security);
    LocalFree(descriptor);
    return pipe;
}

int monitor_pipe_connect(const char *name)
{
    const std::wstring path = pipe_name(name, current_user());
    if (path.empty())
        return -1;
    HANDLE pipe = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE,
                              0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (pipe == INVALID_HANDLE_VALUE && GetLastError() == ERROR_PIPE_BUSY &&
        WaitNamedPipeW(path.c_str(), 1500))
        pipe = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE,
                           0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (pipe == INVALID_HANDLE_VALUE)
        return -1;

    const int descriptor = _open_osfhandle(reinterpret_cast<intptr_t>(pipe), _O_BINARY | _O_RDWR);
    if (descriptor < 0)
        CloseHandle(pipe);
    return descriptor;
}

bool monitor_pipe_exists(const char *name)
{
    const std::wstring path = pipe_name(name, current_user());
    return !path.empty() && (WaitNamedPipeW(path.c_str(), 1) || GetLastError() == ERROR_SEM_TIMEOUT);
}

bool monitor_pipe_wait_for_data(int descriptor, DWORD timeout)
{
    const HANDLE pipe = reinterpret_cast<HANDLE>(_get_osfhandle(descriptor));
    const ULONGLONG start = GetTickCount64();
    do
    {
        DWORD available = 0;
        if (!PeekNamedPipe(pipe, nullptr, 0, nullptr, &available, nullptr))
            return false;
        if (available)
            return true;
        Sleep(1);
    } while (GetTickCount64() - start < timeout);
    return false;
}
