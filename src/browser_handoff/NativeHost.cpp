#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#include <iostream>
#include "Protocol.hpp"

namespace {
struct Delivery {
    std::wstring executable;
    std::string message;
    bool accepted = false;
};

BOOL CALLBACK visit_window(HWND window, LPARAM parameter)
{
    if (GetWindow(window, GW_OWNER) || !IsWindowVisible(window))
        return TRUE;
    auto &delivery = *reinterpret_cast<Delivery *>(parameter);
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
        return TRUE;
    wchar_t path[32768];
    DWORD length = 32768;
    const bool matches = QueryFullProcessImageNameW(process, 0, path, &length) &&
                         _wcsicmp(path, delivery.executable.c_str()) == 0;
    CloseHandle(process);
    if (!matches)
        return TRUE;
    COPYDATASTRUCT data = {BrowserHandoff::message_id, static_cast<DWORD>(delivery.message.size()),
                           const_cast<char *>(delivery.message.data())};
    DWORD_PTR answer = 0;
    delivery.accepted = SendMessageTimeoutW(window, WM_COPYDATA, 0, reinterpret_cast<LPARAM>(&data),
        SMTO_ABORTIFHUNG | SMTO_BLOCK, 1200, &answer) && answer == BrowserHandoff::message_id;
    return !delivery.accepted;
}

nlohmann::json handle(const nlohmann::json &input)
{
    if (input.value("type", std::string()) == "hello" && input.value("protocol", 0) == 1)
        return {{"type","hello"},{"protocol",1},{"app","Bambu Studio MD3"},{"version","1"}};
    auto id = input.value("captureId", std::string());
    nlohmann::json reply = {{"type","capture-result"},{"protocol",1},{"captureId",id},
                            {"status","declined"},{"reason","unsupported"}};
    if (!BrowserHandoff::valid_capture(input))
        return reply;
    wchar_t executable[32768];
    DWORD length = GetModuleFileNameW(nullptr, executable, 32768);
    if (!length || length >= 32768)
        return reply;
    std::wstring path(executable, length);
    Delivery delivery;
    delivery.executable = path.substr(0, path.find_last_of(L'\\') + 1) + L"bambu-studio.exe";
    delivery.message = input.dump();
    EnumWindows(visit_window, reinterpret_cast<LPARAM>(&delivery));
    if (delivery.accepted) {
        reply.erase("reason");
        reply["status"] = "queued";
        reply["queueItemId"] = id;
    } else {
        reply["reason"] = "busy";
    }
    return reply;
}
}

int main(int argc, char **argv)
{
    if (argc < 2 || std::string(argv[1]) != "chrome-extension://beapempohkjjpcjdfojdlngcbamofiok/")
        return 1;
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
    uint32_t length = 0;
    if (!std::cin.read(reinterpret_cast<char *>(&length), sizeof(length)) ||
        !length || length > BrowserHandoff::max_message)
        return 1;
    std::string bytes(length, '\0');
    if (!std::cin.read(&bytes[0], length))
        return 1;
    try {
        auto result = handle(nlohmann::json::parse(bytes)).dump();
        length = static_cast<uint32_t>(result.size());
        std::cout.write(reinterpret_cast<const char *>(&length), sizeof(length)).write(result.data(), length);
        return std::cout ? 0 : 1;
    } catch (const std::exception &) {
        return 1;
    }
}
