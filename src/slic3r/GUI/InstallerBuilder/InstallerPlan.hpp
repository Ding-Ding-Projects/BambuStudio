#ifndef slic3r_GUI_InstallerBuilder_InstallerPlan_hpp_
#define slic3r_GUI_InstallerBuilder_InstallerPlan_hpp_

// Local tools > Installer builder, without the window: one project describes
// an app once (name, version, publisher, files, shortcuts, file types), and
// each output format is a producer that turns the project into that tool's
// own source: an Inno Setup script, a WiX package, an NSIS script, or a
// PowerShell script that makes a portable zip. Projects save as portable JSON
// files and an existing Inno Setup script can be converted into a project.
// The build and the test install are PowerShell scripts too: the test runs
// the installer silently into a throwaway folder, checks every file against
// its source with SHA-256, uninstalls, and checks that the folder is gone.
// Nothing here starts a process or touches the disk. No wxWidgets; tested by
// tests/installer_builder_test.cpp.

#include <string>
#include <vector>

namespace Slic3r { namespace GUI { namespace InstallerBuilder {

enum class Scope { PerUser, PerMachine };
enum class Format { Inno, Wix, Nsis, PortableZip };

constexpr Format kFormats[] = {Format::Inno, Format::Wix, Format::Nsis, Format::PortableZip};

const char *format_name(Format format);      // "Inno Setup", "WiX (MSI)", "NSIS", "Portable zip"
const char *format_id(Format format);        // "inno", "wix", "nsis", "zip" (the project file's words)
const char *source_extension(Format format); // ".iss", ".wxs", ".nsi", ".ps1"
const char *output_extension(Format format); // ".exe", ".msi", ".exe", ".zip"
const char *compiler_name(Format format);    // "ISCC.exe", "wix", "makensis.exe", "PowerShell"
bool        parse_format(const std::string &id, Format &out);

struct FileEntry
{
    std::string source;      // an absolute file or folder path on this computer
    std::string target;      // a folder inside the install folder, "" for the install folder itself
    bool        folder = false; // the source is a folder, copied with everything under it
};

struct Association
{
    std::string extension;   // ".gcode"
    std::string description; // "G-code file"
};

struct Project
{
    std::string              name;
    std::string              version = "1.0.0";
    std::string              publisher;
    std::string              app_id;      // a GUID without braces; kept across versions so upgrades replace
    std::string              folder_name; // the install folder's name; the name when empty
    std::string              main_exe;    // the program inside the install folder, "bin\\App.exe"
    std::string              license;     // an optional license file shown before installing
    std::string              output_folder;
    Scope                    scope       = Scope::PerUser;
    bool                     start_menu  = true;
    bool                     desktop     = false;
    std::vector<FileEntry>   files;
    std::vector<Association> associations;
    std::vector<Format>      formats = {Format::Inno};
};

struct Validation
{
    std::vector<std::string> errors;   // the build cannot start
    std::vector<std::string> warnings; // the build can start, but read these
    bool ok() const { return errors.empty(); }
};

Validation validate(const Project &project);

// "1.2.3" style: one to four numbers, the first up to 255, the others up to 65535.
bool valid_version(const std::string &version);
// "8B5A3C1E-0D2F-4A6B-9C7D-1E2F3A4B5C6D": upper-case hex, no braces.
bool valid_app_id(const std::string &id);
// A new random app id.
std::string new_app_id();

std::string install_folder_name(const Project &project); // folder_name, or the name made safe for a folder
// The file each format builds, in the output folder: "Name-1.2.3-setup.exe"
// (Inno Setup), "Name-1.2.3.msi", "Name-1.2.3-nsis-setup.exe", "Name-1.2.3-portable.zip".
std::string output_file(const Project &project, Format format);

// Where each source lands, relative to the install folder: "bin\\App.exe";
// a folder entry gives its own folder, "data\\models".
std::vector<std::string> installed_paths(const Project &project);

// The project file: portable JSON with every path as written.
std::string to_json(const Project &project);
bool        from_json(const std::string &json, Project &project, std::string &error);

// Each producer's source for the project.
std::string inno_script(const Project &project);
std::string wix_source(const Project &project);
std::string nsis_script(const Project &project);
std::string zip_script(const Project &project); // PowerShell that stages the files and writes the zip
std::string producer_source(const Project &project, Format format);

// PowerShell that compiles source_path (written beside the project) with the
// format's compiler, found on PATH or in its usual install folder, and ends
// with one JSON line: {"output": "...", "sha256": "..."}.
std::string build_script(const Project &project, Format format, const std::string &source_path);

// PowerShell body for the Virtual disks runner (Step, Cancelled and $Extra
// are defined by it): installs `installer` silently into test_folder, checks
// every installed path and every file's SHA-256 against its source, runs the
// uninstaller silently and checks the folder is gone. $Extra holds the report:
// {"checked": n, "missing": [...], "changed": [...], "removed": true}.
// Throws when anything is missing, changed or left behind.
std::string test_body(const Project &project, Format format, const std::string &installer, const std::string &test_folder);

// Wraps a body for running without the Virtual disks runner: defines Step,
// Cancelled and $Extra, and ends with one JSON line {"ok":..,"message":..,"extra":..}.
std::string standalone_script(const std::string &body);

// Converts an Inno Setup script into a project: [Setup] names and folders,
// [Files], [Icons] and the file types in [Registry]. notes lists what could
// not be carried over, one line each.
bool import_inno(const std::string &iss, Project &project, std::vector<std::string> &notes);

std::string ps_quote(const std::string &text); // 'it''s'

}}} // namespace Slic3r::GUI::InstallerBuilder

#endif // slic3r_GUI_InstallerBuilder_InstallerPlan_hpp_
