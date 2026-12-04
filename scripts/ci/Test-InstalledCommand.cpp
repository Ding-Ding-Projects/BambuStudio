#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "../../src/BambuStudio_install_path.hpp"
#include <cstdio>
#include <filesystem>
#include <stdexcept>

namespace fs = std::filesystem;
using namespace BambuStudioInstallPath;

static void require(bool condition, const char *description)
{
    if (!condition)
        throw std::runtime_error(description);
}

static DWORD run_command(const std::wstring &launcher)
{
    std::wstring command = L"\"" + launcher + L"\" \"path with spaces\" \"\" \"\u6e2c\u8a66\" \"a\\\"b\"";
    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process = {};
    require(CreateProcessW(launcher.c_str(), command.data(), nullptr, nullptr, FALSE, 0,
                           nullptr, nullptr, &startup, &process) != FALSE, "start installed command");
    CloseHandle(process.hThread);
    const DWORD wait = WaitForSingleObject(process.hProcess, 10000);
    DWORD exit_code = 0;
    const bool exited = wait == WAIT_OBJECT_0 && GetExitCodeProcess(process.hProcess, &exit_code);
    CloseHandle(process.hProcess);
    require(exited, "wait for installed command");
    return exit_code;
}

int wmain(int argc, wchar_t **argv)
{
    if (argc == 5 && wcscmp(argv[1], L"path with spaces") == 0 && wcscmp(argv[2], L"") == 0 &&
        wcscmp(argv[3], L"\u6e2c\u8a66") == 0 && wcscmp(argv[4], L"a\"b") == 0)
        return 73;
    if (argc != 2)
        return 2;

    const std::wstring nonce = L"BambuStudioPathTest-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
                               std::to_wstring(GetTickCount());
    const std::wstring registry = L"Software\\" + nonce;
    const std::wstring owner = registry + L"\\Owner";
    const fs::path sandbox = fs::temp_directory_path() / nonce;
    const std::wstring root = (sandbox / L"Studio \u6e2c\u8a66").wstring() + L"\\";
    const std::wstring directory = root.substr(0, root.size() - 1) + L"-command";
    const std::wstring launcher = directory + L"\\bambu-studio.exe";
    try {
        require(fs::create_directory(sandbox), "create private scratch directory");
        const auto prepare = [&](const wchar_t *folder) {
            const fs::path version = fs::path(root) / folder;
            fs::create_directories(version);
            const fs::path target = version / L"bambu-studio.exe";
            fs::copy_file(argv[0], target);
            fs::copy_file(argv[1], version / L"bambu-studio-command.bin");
            return target.wstring();
        };
        const std::wstring first = prepare(L"app-1.0.0");
        const std::wstring next = prepare(L"app-1.0.1");
        require(register_command(root, first, false, false, registry.c_str(), owner.c_str()) == ERROR_SUCCESS,
                "install with absent Path");
        RegistryKey key;
        require(RegOpenKeyExW(HKEY_CURRENT_USER, registry.c_str(), 0, KEY_QUERY_VALUE | KEY_SET_VALUE,
                              &key.value) == ERROR_SUCCESS, "open scratch key");
        PathValue path;
        require(read_path(key.value, path) == ERROR_SUCCESS && path.text == directory && path.type == REG_EXPAND_SZ,
                "create Path");
        require(run_command(launcher) == 73, "preserve quotes, Unicode, empty arguments and exit code");

        require(register_command(root, next, false, false, registry.c_str(), owner.c_str()) == ERROR_SUCCESS,
                "update");
        fs::remove(first);
        path = {};
        require(read_path(key.value, path) == ERROR_SUCCESS && path.text == directory, "one Path entry after update");
        require(run_command(launcher) == 73, "start new version after removal of original");
        require(register_command(root, next, true, false, registry.c_str(), owner.c_str()) == ERROR_SUCCESS,
                "uninstall when Path had been absent");
        path = {};
        require(read_path(key.value, path) == ERROR_SUCCESS && !path.exists && !fs::exists(launcher), "restore absent Path");

        const std::wstring long_path = L"%SystemRoot%\\Test;;" + std::wstring(2048, L'x') + L";";
        require(write_path(key.value, {long_path, REG_SZ, true}) == ERROR_SUCCESS, "seed long Path");
        require(register_command(root, next, false, false, registry.c_str(), owner.c_str()) == ERROR_SUCCESS,
                "register long Path");
        path = {};
        require(read_path(key.value, path) == ERROR_SUCCESS && path.text == long_path + L";" + directory &&
                path.type == REG_SZ, "preserve long Path, variables, empty components and type");
        fs::remove(launcher);
        fs::copy_file(next, launcher);
        require(register_command(root, next, false, false, registry.c_str(), owner.c_str()) == ERROR_ALREADY_EXISTS,
                "preserve replacement");
        require(register_command(root, next, true, false, registry.c_str(), owner.c_str()) == ERROR_SUCCESS,
                "uninstall after target replaced");
        path = {};
        require(read_path(key.value, path) == ERROR_SUCCESS && path.text == long_path &&
                path.type == REG_SZ && fs::exists(launcher), "restore bytes and leave replacement");

        const DWORD invalid = 4;
        require(RegSetValueExW(key.value, L"Path", 0, REG_DWORD, reinterpret_cast<const BYTE *>(&invalid),
                              sizeof(invalid)) == ERROR_SUCCESS, "seed invalid Path type");
        fs::remove(launcher);
        require(register_command(root, next, false, false, registry.c_str(), owner.c_str()) == ERROR_INVALID_DATA &&
                !fs::exists(launcher), "reject unexpected registry type");
    } catch (const std::exception &error) {
        fprintf(stderr, "%s\n", error.what());
        fs::remove_all(sandbox);
        RegDeleteTreeW(HKEY_CURRENT_USER, registry.c_str());
        return 1;
    }
    fs::remove_all(sandbox);
    RegDeleteTreeW(HKEY_CURRENT_USER, registry.c_str());
    puts("Scratch PATH lifecycle and native launcher checks passed.");
    return 0;
}
