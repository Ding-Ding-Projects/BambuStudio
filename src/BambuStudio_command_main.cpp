#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <string>
#include <vector>

int wmain()
{
    // The installer writes the exact versioned target to a stream on this launcher.
    wchar_t self[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, self, MAX_PATH);
    if (!length || length >= MAX_PATH)
        return ERROR_BAD_PATHNAME;

    const std::wstring stream = std::wstring(self, length) + L":BambuStudioCommand";
    HANDLE metadata = CreateFileW(stream.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                                  nullptr, OPEN_EXISTING, 0, nullptr);
    if (metadata == INVALID_HANDLE_VALUE) {
        fwprintf(stderr, L"Bambu Studio command target is unavailable. Run the installed application to repair it.\n");
        return ERROR_FILE_NOT_FOUND;
    }
    wchar_t target[MAX_PATH] = {};
    DWORD bytes = 0;
    const bool valid = ReadFile(metadata, target, sizeof(target) - sizeof(wchar_t), &bytes, nullptr) &&
                       bytes > sizeof(wchar_t) && bytes % sizeof(wchar_t) == 0;
    CloseHandle(metadata);
    if (!valid)
        return ERROR_INVALID_DATA;

    // Preserve the untouched command-line tail, including quoting, empty arguments and Unicode.
    const wchar_t *arguments = GetCommandLineW();
    if (*arguments == L'"') {
        ++arguments;
        while (*arguments && *arguments != L'"')
            ++arguments;
        if (*arguments)
            ++arguments;
    } else {
        while (*arguments && *arguments != L' ' && *arguments != L'\t')
            ++arguments;
    }
    const std::wstring command = std::wstring(L"\"") + target + L"\"" + arguments;
    std::vector<wchar_t> buffer(command.begin(), command.end());
    buffer.push_back(L'\0');

    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process = {};
    if (!CreateProcessW(target, buffer.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup, &process)) {
        const DWORD error = GetLastError();
        fwprintf(stderr, L"Bambu Studio could not be started (Windows error %lu).\n", error);
        return static_cast<int>(error);
    }
    CloseHandle(process.hThread);
    DWORD result = ERROR_GEN_FAILURE;
    if (WaitForSingleObject(process.hProcess, INFINITE) == WAIT_OBJECT_0)
        GetExitCodeProcess(process.hProcess, &result);
    CloseHandle(process.hProcess);
    return static_cast<int>(result);
}
