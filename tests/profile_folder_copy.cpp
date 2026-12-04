#include "src/slic3r/GUI/ProfileCopy.hpp"
#include <cassert>

namespace copy = Slic3r::GUI::ProfileCopy;
namespace fs = std::filesystem;

int main(int argc, char **argv)
{
    assert(argc == 2);
    auto root = fs::canonical(argv[1]);
    auto source = root / "profile", target = root / "relocated";
    assert(fs::is_directory(source / ".git"));
    std::ofstream(source / "preferences.bin", std::ios::binary).write("a\0b", 3);
    fs::create_directories(source / "nested" / "empty");
    copy::verified_copy(source, target);
    assert(copy::same_bytes(source / "preferences.bin", target / "preferences.bin"));
    assert(fs::is_directory(target / "nested" / "empty"));
    auto rejects = [&](const fs::path &dest) {
        try { copy::verified_copy(source, dest); } catch (const std::exception &) { return true; }
        return false;
    };
    assert(rejects(target));
    assert(rejects(source / "nested" / "child"));
    auto interrupted = root / "interrupted";
    fs::create_directory(interrupted);
    std::ofstream(interrupted / "partial") << "retained";
    assert(rejects(interrupted) && fs::exists(interrupted / "partial"));
    std::ofstream(target / "preferences.bin", std::ios::binary).write("a\0c", 3);
    assert(!copy::same_bytes(source / "preferences.bin", target / "preferences.bin"));
}
