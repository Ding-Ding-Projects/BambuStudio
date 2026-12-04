#pragma once

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif

namespace Slic3r::GUI::ProfileCopy {
namespace fs = std::filesystem;

inline void check_local(const fs::path &path)
{
    if (!path.is_absolute() || path == path.root_path())
        throw std::runtime_error("Select an absolute folder below the filesystem root.");
#ifdef _WIN32
    if (GetDriveTypeW(path.root_path().c_str()) != DRIVE_FIXED)
        throw std::runtime_error("Choose a folder on a local fixed drive.");
#endif
    for (auto p = path; p.has_relative_path(); p = p.parent_path()) {
        if (fs::is_symlink(fs::symlink_status(p)))
            throw std::runtime_error("Symbolic links are not supported for profile copies.");
#ifdef _WIN32
        const auto flags = GetFileAttributesW(p.c_str());
        if (flags != INVALID_FILE_ATTRIBUTES && (flags & FILE_ATTRIBUTE_REPARSE_POINT))
            throw std::runtime_error("Linked or cloud-managed folders cannot hold a profile copy.");
#endif
    }
}

inline bool within(const fs::path &folder, const fs::path &ancestor)
{
    for (auto p = folder; !p.empty(); p = p.parent_path()) {
        if (fs::exists(p) && fs::equivalent(p, ancestor))
            return true;
        if (p == p.root_path()) break;
    }
    return false;
}

inline bool same_bytes(const fs::path &one, const fs::path &two)
{
    std::ifstream left(one, std::ios::binary), right(two, std::ios::binary);
    std::array<char, 32768> a, b;
    do {
        left.read(a.data(), a.size());
        right.read(b.data(), b.size());
        if (left.bad() || right.bad() || left.gcount() != right.gcount() ||
            !std::equal(a.begin(), a.begin() + left.gcount(), b.begin()))
            return false;
    } while (left && right);
    return left.eof() && right.eof();
}

// A new directory is reserved exclusively. Failed or interrupted copies are
// never activated, overwritten, or removed automatically.
inline void verified_copy(const fs::path &source, const fs::path &target)
{
    check_local(source);
    check_local(target);
    if (!fs::is_directory(source) || !fs::is_directory(target.parent_path()) ||
        within(target, source) || fs::exists(target))
        throw std::runtime_error("Choose a new profile destination outside the current profile.");
    if (fs::is_regular_file(source / ".git") || fs::exists(source / ".git" / "commondir") ||
        fs::exists(source / ".git" / "objects" / "info" / "alternates"))
        throw std::runtime_error("The profile history uses external storage and cannot be moved safely.");
    std::uintmax_t total = 0;
    for (const auto &entry : fs::recursive_directory_iterator(source)) {
        check_local(entry.path());
        if (entry.is_regular_file()) total += entry.file_size();
        else if (!entry.is_directory()) throw std::runtime_error("Unsupported profile entry.");
    }
    if (fs::space(target.parent_path()).available < total)
        throw std::runtime_error("Insufficient free space for the profile.");
    if (!fs::create_directory(target))
        throw std::runtime_error("The destination already exists.");
    fs::permissions(target, fs::perms::owner_all, fs::perm_options::replace);
    std::size_t copied = 0;
    for (const auto &entry : fs::recursive_directory_iterator(source)) {
        const auto dest = target / entry.path().lexically_relative(source);
        check_local(entry.path());
        check_local(dest);
        if (entry.is_directory()) {
            if (!fs::create_directory(dest)) throw std::runtime_error("Destination changed during copy.");
        } else if (!entry.is_regular_file() || !fs::copy_file(entry.path(), dest)) {
            throw std::runtime_error("Could not copy a profile file.");
        }
        ++copied;
    }
    std::size_t verified = 0;
    for (const auto &entry : fs::recursive_directory_iterator(source)) {
        const auto dest = target / entry.path().lexically_relative(source);
        check_local(entry.path());
        check_local(dest);
        if (entry.is_directory() ? !fs::is_directory(dest) :
            (!entry.is_regular_file() || !fs::is_regular_file(dest) || !same_bytes(entry.path(), dest)))
            throw std::runtime_error("Profile changed during copy or verification failed.");
        ++verified;
    }
    if (verified != copied || verified != static_cast<std::size_t>(
            std::distance(fs::recursive_directory_iterator(target), fs::recursive_directory_iterator())))
        throw std::runtime_error("Profile inventory changed during verification.");
}
}
