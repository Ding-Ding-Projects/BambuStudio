#pragma once

#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

namespace BambuStudioInstallPath {

struct RegistryKey
{
    HKEY value = nullptr;
    ~RegistryKey() { if (value) RegCloseKey(value); }
};

struct CommandLock
{
    HANDLE handle = CreateMutexW(nullptr, FALSE, L"Local\\BambuStudioCommandPath");
    DWORD wait_result = handle ? WaitForSingleObject(handle, 1000) : WAIT_FAILED;
    ~CommandLock()
    {
        if (wait_result == WAIT_OBJECT_0 || wait_result == WAIT_ABANDONED)
            ReleaseMutex(handle);
        if (handle)
            CloseHandle(handle);
    }
};

struct PathValue
{
    std::wstring text;
    DWORD type = REG_EXPAND_SZ;
    bool exists = false;
};

inline DWORD read_path(HKEY key, PathValue &path)
{
    DWORD bytes = 0;
    DWORD status = RegQueryValueExW(key, L"Path", nullptr, &path.type, nullptr, &bytes);
    if (status == ERROR_FILE_NOT_FOUND) {
        path.type = REG_EXPAND_SZ;
        return ERROR_SUCCESS;
    }
    if (status != ERROR_SUCCESS)
        return status;
    if ((path.type != REG_SZ && path.type != REG_EXPAND_SZ) || bytes % sizeof(wchar_t) != 0)
        return ERROR_INVALID_DATA;

    std::vector<wchar_t> buffer(bytes / sizeof(wchar_t) + 1);
    status = RegQueryValueExW(key, L"Path", nullptr, &path.type, reinterpret_cast<BYTE *>(buffer.data()), &bytes);
    if (status != ERROR_SUCCESS)
        return status;
    if ((path.type != REG_SZ && path.type != REG_EXPAND_SZ) || bytes % sizeof(wchar_t) != 0 ||
        bytes / sizeof(wchar_t) != wcslen(buffer.data()) + 1)
        return ERROR_INVALID_DATA;
    path.text.assign(buffer.data());
    path.exists = true;
    return ERROR_SUCCESS;
}

inline DWORD write_path(HKEY key, const PathValue &path)
{
    if (!path.exists)
        return RegDeleteValueW(key, L"Path");
    return RegSetValueExW(key, L"Path", 0, path.type, reinterpret_cast<const BYTE *>(path.text.c_str()),
                          static_cast<DWORD>((path.text.size() + 1) * sizeof(wchar_t)));
}

inline std::wstring normalize_entry(std::wstring entry)
{
    if (entry.size() >= 2 && entry.front() == L'"' && entry.back() == L'"')
        entry = entry.substr(1, entry.size() - 2);
    const DWORD length = ExpandEnvironmentStringsW(entry.c_str(), nullptr, 0);
    if (length > 0 && length <= 32767) {
        std::vector<wchar_t> expanded(length);
        if (ExpandEnvironmentStringsW(entry.c_str(), expanded.data(), length) == length)
            entry.assign(expanded.data());
    }
    std::replace(entry.begin(), entry.end(), L'/', L'\\');
    while (entry.size() > 3 && entry.back() == L'\\')
        entry.pop_back();
    return entry;
}

inline std::vector<std::wstring> split_entries(const std::wstring &path)
{
    std::vector<std::wstring> entries;
    size_t start = 0;
    while (start <= path.size()) {
        const size_t separator = path.find(L';', start);
        entries.push_back(path.substr(start, separator == std::wstring::npos ? separator : separator - start));
        if (separator == std::wstring::npos)
            break;
        start = separator + 1;
    }
    return entries;
}

inline bool contains_entry(const PathValue &path, const std::wstring &directory)
{
    for (const auto &entry : split_entries(path.text))
        if (_wcsicmp(normalize_entry(entry).c_str(), directory.c_str()) == 0)
            return true;
    return false;
}

inline bool contains_other_command(const PathValue &path, const std::wstring &directory)
{
    wchar_t pathext[1024] = {};
    const DWORD length = GetEnvironmentVariableW(L"PATHEXT", pathext, 1024);
    const auto extensions = split_entries(length > 0 && length < 1024 ? pathext : L".COM;.EXE;.BAT;.CMD");
    for (const auto &entry : split_entries(path.text)) {
        const std::wstring folder = normalize_entry(entry);
        if (folder.empty() || _wcsicmp(folder.c_str(), directory.c_str()) == 0)
            continue;
        for (const auto &ext : extensions) {
            const DWORD attributes = GetFileAttributesW((folder + L"\\bambu-studio" + ext).c_str());
            if (attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY))
                return true;
        }
    }
    return false;
}

inline constexpr wchar_t target_stream[] = L":BambuStudioCommand";
inline constexpr wchar_t path_owner_value[] = L"BambuStudioCommandPath";

inline std::wstring launcher_target(const std::wstring &launcher, const std::wstring &root)
{
    HANDLE stream = CreateFileW((launcher + target_stream).c_str(), GENERIC_READ,
                                FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (stream == INVALID_HANDLE_VALUE)
        return {};
    wchar_t target[MAX_PATH] = {};
    DWORD read = 0;
    const bool valid = ReadFile(stream, target, sizeof(target) - sizeof(wchar_t), &read, nullptr) &&
                       read > (root.size() + 4) * sizeof(wchar_t) &&
                       read % sizeof(wchar_t) == 0 && wcslen(target) == read / sizeof(wchar_t) &&
                       _wcsnicmp(target, root.c_str(), root.size()) == 0 &&
                       wcsncmp(target + root.size(), L"app-", 4) == 0;
    CloseHandle(stream);
    return valid ? target : L"";
}

inline DWORD publish_launcher(const std::wstring &source, const std::wstring &target,
                              const std::wstring &directory, const std::wstring &launcher, bool replace)
{
    wchar_t temp[MAX_PATH] = {};
    if (!GetTempFileNameW(directory.c_str(), L"bbs", 0, temp))
        return GetLastError();
    DWORD status = ERROR_SUCCESS;
    if (!CopyFileW(source.c_str(), temp, FALSE)) {
        status = GetLastError();
    } else {
        HANDLE stream = CreateFileW((std::wstring(temp) + target_stream).c_str(), GENERIC_WRITE, 0,
                                    nullptr, CREATE_NEW, 0, nullptr);
        if (stream == INVALID_HANDLE_VALUE) {
            status = GetLastError();
        } else {
            DWORD written = 0;
            const DWORD size = static_cast<DWORD>(target.size() * sizeof(wchar_t));
            if (!WriteFile(stream, target.data(), size, &written, nullptr))
                status = GetLastError();
            else if (written != size)
                status = ERROR_WRITE_FAULT;
            CloseHandle(stream);
        }
        if (status == ERROR_SUCCESS && !MoveFileExW(temp, launcher.c_str(), replace ? MOVEFILE_REPLACE_EXISTING : 0))
            status = GetLastError();
    }
    if (status != ERROR_SUCCESS)
        DeleteFileW(temp);
    return status;
}

inline void notify_path_changed()
{
    DWORD_PTR result = 0;
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"Environment"),
                        SMTO_ABORTIFHUNG, 100, &result);
}

inline DWORD register_command(const std::wstring &root, const std::wstring &target, bool uninstall,
                              bool retry_only = false,
                              const wchar_t *environment_key = L"Environment",
                              const wchar_t *owner_key = L"Software\\BambuStudio")
{
    const std::wstring directory = root.substr(0, root.size() - 1) + L"-command";
    if (directory.find_first_of(L";%") != std::wstring::npos || directory.size() >= MAX_PATH - 15 ||
        target.size() >= MAX_PATH - 1)
        return ERROR_BAD_PATHNAME;
    CommandLock lock;
    if (lock.wait_result != WAIT_OBJECT_0 && lock.wait_result != WAIT_ABANDONED)
        return lock.wait_result == WAIT_TIMEOUT ? ERROR_TIMEOUT : ERROR_LOCK_FAILED;
    const std::wstring launcher = directory + L"\\bambu-studio.exe";
    const DWORD previous_attributes = GetFileAttributesW(directory.c_str());
    if (previous_attributes != INVALID_FILE_ATTRIBUTES && (previous_attributes & FILE_ATTRIBUTE_REPARSE_POINT))
        return ERROR_BAD_PATHNAME;
    const std::wstring previous_target = launcher_target(launcher, root);
    const bool owned = !previous_target.empty();
    if (!uninstall && GetFileAttributesW(launcher.c_str()) != INVALID_FILE_ATTRIBUTES && !owned)
        return ERROR_ALREADY_EXISTS;

    RegistryKey environment, ownership;
    DWORD status = RegCreateKeyExW(HKEY_CURRENT_USER, environment_key, 0, nullptr, 0,
                                  KEY_QUERY_VALUE | KEY_SET_VALUE, nullptr, &environment.value, nullptr);
    if (status != ERROR_SUCCESS)
        return status;
    status = RegCreateKeyExW(HKEY_CURRENT_USER, owner_key, 0, nullptr, 0,
                             KEY_QUERY_VALUE | KEY_SET_VALUE, nullptr, &ownership.value, nullptr);
    if (status != ERROR_SUCCESS)
        return status;
    PathValue path;
    status = read_path(environment.value, path);
    if (status != ERROR_SUCCESS)
        return status;

    // State is the exact directory with a prefix denoting whether the original Path was absent.
    const std::wstring owner_prefix = directory + L"|";
    wchar_t owner[MAX_PATH + 8] = {};
    DWORD owner_type = 0, owner_bytes = sizeof(owner);
    status = RegQueryValueExW(ownership.value, path_owner_value, nullptr, &owner_type,
                              reinterpret_cast<BYTE *>(owner), &owner_bytes);
    if (status != ERROR_SUCCESS && status != ERROR_FILE_NOT_FOUND)
        return status;
    const bool have_owner = status == ERROR_SUCCESS;
    if (have_owner && (owner_type != REG_SZ || owner_bytes % sizeof(wchar_t) != 0 ||
                       owner_bytes >= sizeof(owner) || owner_bytes / sizeof(wchar_t) != wcslen(owner) + 1 ||
                       (owner_prefix + L"0" != owner && owner_prefix + L"1" != owner)))
        return ERROR_INVALID_DATA;

    if (uninstall) {
        if (have_owner && path.exists) {
            // Prefer the appended occurrence. Never delete an equivalent spelling somebody typed.
            auto entries = split_entries(path.text);
            const auto entry = std::find(entries.rbegin(), entries.rend(), directory);
            if (entry != entries.rend()) {
                entries.erase(std::next(entry).base());
                path.text.clear();
                for (size_t i = 0; i < entries.size(); ++i) {
                    if (i)
                        path.text += L';';
                    path.text += entries[i];
                }
                path.exists = !entries.empty() || owner_prefix + L"1" == owner;
                status = write_path(environment.value, path);
                if (status != ERROR_SUCCESS)
                    return status;
                if (wcscmp(environment_key, L"Environment") == 0)
                    notify_path_changed();
            }
        }
        if (owned && !DeleteFileW(launcher.c_str()))
            return GetLastError();
        if (have_owner) {
            status = RegDeleteValueW(ownership.value, path_owner_value);
            if (status != ERROR_SUCCESS)
                return status;
        }
        if (owned)
            RemoveDirectoryW(directory.c_str()); // Leaves another file alone.
        return ERROR_SUCCESS;
    }

    RegistryKey machine;
    PathValue machine_path;
    status = RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Environment",
                           0, KEY_QUERY_VALUE, &machine.value);
    if (status != ERROR_SUCCESS)
        return status;
    status = read_path(machine.value, machine_path);
    if (status != ERROR_SUCCESS)
        return status;
    const bool has_entry = contains_entry(path, directory) || contains_entry(machine_path, directory);
    if (retry_only && owned && has_entry && GetFileAttributesW(previous_target.c_str()) != INVALID_FILE_ATTRIBUTES)
        return ERROR_SUCCESS;
    if (contains_other_command(machine_path, directory) || contains_other_command(path, directory))
        return ERROR_ALREADY_EXISTS;
    if (!CreateDirectoryW(directory.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS)
        return GetLastError();
    const DWORD attributes = GetFileAttributesW(directory.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES || !(attributes & FILE_ATTRIBUTE_DIRECTORY) ||
        (attributes & FILE_ATTRIBUTE_REPARSE_POINT))
        return ERROR_BAD_PATHNAME;

    const size_t slash = target.find_last_of(L'\\');
    if (slash == std::wstring::npos)
        return ERROR_BAD_PATHNAME;
    status = publish_launcher(target.substr(0, slash + 1) + L"bambu-studio-command.bin", target,
                              directory, launcher, owned);
    if (status != ERROR_SUCCESS)
        return status;
    if (has_entry)
        return ERROR_SUCCESS;

    const std::wstring new_owner = owner_prefix + (path.exists ? L"1" : L"0");
    status = RegSetValueExW(ownership.value, path_owner_value, 0, REG_SZ,
                           reinterpret_cast<const BYTE *>(new_owner.c_str()),
                           static_cast<DWORD>((new_owner.size() + 1) * sizeof(wchar_t)));
    if (status != ERROR_SUCCESS)
        return status;
    // A separator before an existing empty component intentionally preserves it on removal.
    if (path.exists)
        path.text += L';';
    path.text += directory;
    path.exists = true;
    status = write_path(environment.value, path);
    if (status == ERROR_SUCCESS && wcscmp(environment_key, L"Environment") == 0)
        notify_path_changed();
    return status;
}

} // namespace BambuStudioInstallPath
