#include "InstallerPlan.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cctype>
#include <map>
#include <random>
#include <set>
#include <sstream>

namespace Slic3r { namespace GUI { namespace InstallerBuilder {

namespace {

std::string lower(std::string s)
{
    for (char &c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string trim(const std::string &s)
{
    std::size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

bool starts_with_ci(const std::string &s, const std::string &prefix) { return lower(s.substr(0, prefix.size())) == lower(prefix); }

std::string replace_all(std::string s, const std::string &from, const std::string &to)
{
    for (std::size_t at = s.find(from); at != std::string::npos; at = s.find(from, at + to.size())) s.replace(at, from.size(), to);
    return s;
}

// Windows separators, no leading or trailing separator.
std::string clean_relative(std::string s)
{
    std::replace(s.begin(), s.end(), '/', '\\');
    while (!s.empty() && s.front() == '\\') s.erase(s.begin());
    while (!s.empty() && s.back() == '\\') s.pop_back();
    return s;
}

std::string file_name(std::string path)
{
    std::replace(path.begin(), path.end(), '/', '\\');
    while (!path.empty() && path.back() == '\\') path.pop_back();
    const std::size_t at = path.find_last_of('\\');
    return at == std::string::npos ? path : path.substr(at + 1);
}

std::string join(const std::string &a, const std::string &b)
{
    if (a.empty()) return b;
    if (b.empty()) return a;
    return a + "\\" + b;
}

bool absolute_windows_path(const std::string &p)
{
    if (p.size() >= 3 && std::isalpha(static_cast<unsigned char>(p[0])) && p[1] == ':' && (p[2] == '\\' || p[2] == '/')) return true;
    return p.size() >= 3 && (p[0] == '\\' || p[0] == '/') && (p[1] == '\\' || p[1] == '/');
}

bool has_dot_dot(const std::string &rel)
{
    std::stringstream in(clean_relative(rel));
    std::string       part;
    while (std::getline(in, part, '\\'))
        if (part == "..") return true;
    return false;
}

std::string safe_for_file(const std::string &s)
{
    std::string out;
    for (char c : s) {
        const unsigned char u = static_cast<unsigned char>(c);
        out += (u < 32 || std::string("<>:\"/\\|?*").find(c) != std::string::npos) ? '-' : c;
    }
    out = trim(out);
    while (!out.empty() && (out.back() == '.' || out.back() == ' ')) out.pop_back();
    return out.empty() ? std::string("App") : out;
}

// Letters and digits only, for a registry ProgId.
std::string prog_id(const Project &p, const std::string &extension)
{
    std::string base;
    for (char c : p.name)
        if (std::isalnum(static_cast<unsigned char>(c))) base += c;
    if (base.empty()) base = "App";
    std::string ext;
    for (char c : extension)
        if (std::isalnum(static_cast<unsigned char>(c))) ext += c;
    return base + "." + ext;
}

std::string main_or_first(const Project &p) { return clean_relative(p.main_exe); }

// ---- quoting for each tool

// Inno Setup: braces start constants and quotes double inside quoted values.
std::string inno_text(const std::string &s) { return replace_all(s, "{", "{{"); }
std::string inno_dest(const std::string &s) { return replace_all(inno_text(s), "\"", "\"\""); }
std::string inno_quoted(const std::string &s) { return "\"" + inno_dest(s) + "\""; }

std::string xml(const std::string &s)
{
    std::string out;
    for (char c : s) {
        switch (c) {
        case '&': out += "&amp;"; break;
        case '<': out += "&lt;"; break;
        case '>': out += "&gt;"; break;
        case '"': out += "&quot;"; break;
        case '\'': out += "&apos;"; break;
        default: out += c;
        }
    }
    // WiX preprocessor variables start with $( and !(.
    out = replace_all(out, "$(", "$$(");
    out = replace_all(out, "!(", "!!(");
    return out;
}

// NSIS: $ starts a variable; inside double quotes a quote is $\".
std::string nsis_text(const std::string &s) { return replace_all(replace_all(s, "$", "$$"), "\"", "$\\\""); }
std::string nsis_quoted(const std::string &s) { return "\"" + nsis_text(s) + "\""; }

std::string version_four(const std::string &v)
{
    int         parts = 1;
    for (char c : v)
        if (c == '.') ++parts;
    std::string out = v;
    while (parts++ < 4) out += ".0";
    return out;
}

} // namespace

// ---------------------------------------------------------------- names

const char *format_name(Format f)
{
    switch (f) {
    case Format::Inno: return "Inno Setup";
    case Format::Wix: return "WiX (MSI)";
    case Format::Nsis: return "NSIS";
    default: return "Portable zip";
    }
}

const char *format_id(Format f)
{
    switch (f) {
    case Format::Inno: return "inno";
    case Format::Wix: return "wix";
    case Format::Nsis: return "nsis";
    default: return "zip";
    }
}

const char *source_extension(Format f)
{
    switch (f) {
    case Format::Inno: return ".iss";
    case Format::Wix: return ".wxs";
    case Format::Nsis: return ".nsi";
    default: return ".ps1";
    }
}

const char *output_extension(Format f)
{
    switch (f) {
    case Format::Wix: return ".msi";
    case Format::PortableZip: return ".zip";
    default: return ".exe";
    }
}

const char *compiler_name(Format f)
{
    switch (f) {
    case Format::Inno: return "ISCC.exe";
    case Format::Wix: return "wix";
    case Format::Nsis: return "makensis.exe";
    default: return "PowerShell";
    }
}

bool parse_format(const std::string &id, Format &out)
{
    for (Format f : kFormats)
        if (lower(id) == format_id(f)) {
            out = f;
            return true;
        }
    return false;
}

std::string ps_quote(const std::string &text) { return "'" + replace_all(text, "'", "''") + "'"; }

// ---------------------------------------------------------------- checks

bool valid_version(const std::string &v)
{
    if (v.empty()) return false;
    std::stringstream in(v);
    std::string       part;
    int               index = 0;
    while (std::getline(in, part, '.')) {
        if (part.empty() || part.size() > 5 || !std::all_of(part.begin(), part.end(), [](char c) { return std::isdigit(static_cast<unsigned char>(c)); }))
            return false;
        const long n = std::stol(part);
        if (n > (index == 0 ? 255 : 65535)) return false;
        ++index;
    }
    return index >= 1 && index <= 4 && v.back() != '.';
}

bool valid_app_id(const std::string &id)
{
    if (id.size() != 36) return false;
    for (std::size_t i = 0; i < id.size(); ++i) {
        const bool dash = i == 8 || i == 13 || i == 18 || i == 23;
        if (dash ? id[i] != '-' : !(std::isdigit(static_cast<unsigned char>(id[i])) || (id[i] >= 'A' && id[i] <= 'F'))) return false;
    }
    return true;
}

std::string new_app_id()
{
    std::random_device                      rd;
    std::mt19937_64                         gen((std::uint64_t(rd()) << 32) ^ rd());
    std::uniform_int_distribution<unsigned> hex(0, 15);
    const char                             *digits = "0123456789ABCDEF";
    std::string                             out;
    for (int i = 0; i < 36; ++i) {
        if (i == 8 || i == 13 || i == 18 || i == 23)
            out += '-';
        else if (i == 14)
            out += '4'; // version 4
        else if (i == 19)
            out += digits[8 + (hex(gen) & 3)]; // variant 10xx
        else
            out += digits[hex(gen)];
    }
    return out;
}

std::string install_folder_name(const Project &p) { return safe_for_file(p.folder_name.empty() ? p.name : p.folder_name); }

std::string output_file(const Project &p, Format f)
{
    const std::string base = safe_for_file(p.name) + "-" + safe_for_file(p.version);
    std::string       name;
    switch (f) {
    case Format::Inno: name = base + "-setup.exe"; break;
    case Format::Wix: name = base + ".msi"; break;
    case Format::Nsis: name = base + "-nsis-setup.exe"; break;
    default: name = base + "-portable.zip"; break;
    }
    return join(clean_relative(p.output_folder).empty() ? std::string() : p.output_folder, name);
}

std::vector<std::string> installed_paths(const Project &p)
{
    std::vector<std::string> out;
    for (const FileEntry &f : p.files) out.push_back(join(clean_relative(f.target), file_name(f.source)));
    return out;
}

Validation validate(const Project &p)
{
    Validation v;
    if (trim(p.name).empty()) v.errors.push_back("Give the app a name.");
    if (!valid_version(p.version)) v.errors.push_back("The version needs one to four numbers, like 1.2.3.");
    if (!valid_app_id(p.app_id)) v.errors.push_back("The app id must be a GUID like 8B5A3C1E-0D2F-4A6B-9C7D-1E2F3A4B5C6D. Make a new one if this is a new app.");
    if (trim(p.publisher).empty()) v.warnings.push_back("No publisher: Windows shows the app with an empty publisher.");
    if (trim(p.output_folder).empty()) v.errors.push_back("Choose a folder for the built installers.");
    if (p.formats.empty()) v.errors.push_back("Choose at least one format.");
    if (p.files.empty()) v.errors.push_back("Add the files to install.");

    std::set<std::string> seen;
    const std::vector<std::string> paths = installed_paths(p);
    for (std::size_t i = 0; i < p.files.size(); ++i) {
        const FileEntry &f = p.files[i];
        if (f.source.empty()) {
            v.errors.push_back("A file has no source.");
            continue;
        }
        if (!absolute_windows_path(f.source)) v.errors.push_back("Use a full path for " + f.source + ".");
        if (absolute_windows_path(f.target) || (f.target.size() >= 2 && f.target[1] == ':')) v.errors.push_back("The target for " + f.source + " must be a folder inside the install folder.");
        else if (has_dot_dot(f.target)) v.errors.push_back("The target for " + f.source + " leaves the install folder.");
        if (!seen.insert(lower(paths[i])).second) v.errors.push_back(paths[i] + " is installed twice.");
    }

    const std::string main = main_or_first(p);
    if (main.empty()) {
        if (p.start_menu || p.desktop || !p.associations.empty()) v.errors.push_back("Choose the program that shortcuts and file types open.");
        else v.warnings.push_back("No program is chosen, so there are no shortcuts.");
    } else {
        if (lower(main).size() < 4 || lower(main).substr(lower(main).size() - 4) != ".exe") v.errors.push_back("The program must be an .exe file.");
        bool covered = false;
        for (std::size_t i = 0; i < paths.size(); ++i) {
            const std::string pl = lower(paths[i]);
            if (lower(main) == pl || (p.files[i].folder && lower(main).rfind(pl + "\\", 0) == 0)) covered = true;
        }
        if (!covered) v.errors.push_back(main + " is not among the files to install.");
    }

    std::set<std::string> exts;
    for (const Association &a : p.associations) {
        const bool ok = a.extension.size() >= 2 && a.extension.size() <= 17 && a.extension[0] == '.' &&
                        std::all_of(a.extension.begin() + 1, a.extension.end(), [](char c) { return std::isalnum(static_cast<unsigned char>(c)); });
        if (!ok) v.errors.push_back("File type " + a.extension + " must look like .gcode.");
        else if (!exts.insert(lower(a.extension)).second) v.errors.push_back("File type " + a.extension + " is listed twice.");
        if (trim(a.description).empty()) v.warnings.push_back("File type " + a.extension + " has no description.");
    }

    const bool wix = std::find(p.formats.begin(), p.formats.end(), Format::Wix) != p.formats.end();
    int        dots = 0;
    for (char c : p.version) dots += c == '.';
    if (wix && dots == 3) v.warnings.push_back("Windows Installer ignores the fourth version number when it decides whether this is an upgrade.");
    if (wix && !p.license.empty()) v.warnings.push_back("The MSI installs without a license page; the other formats show it.");
    if (!p.license.empty()) {
        const std::string l = lower(p.license);
        if (l.size() < 4 || (l.substr(l.size() - 4) != ".txt" && l.substr(l.size() - 4) != ".rtf")) v.warnings.push_back("The license should be a .txt or .rtf file.");
    }
    if (p.scope == Scope::PerMachine) v.warnings.push_back("Installing for everyone asks for administrator permission.");
    return v;
}

// ---------------------------------------------------------------- project file

std::string to_json(const Project &p)
{
    nlohmann::ordered_json j;
    j["kind"]         = "bambu-studio-installer-project";
    j["schema"]       = 1;
    j["name"]         = p.name;
    j["version"]      = p.version;
    j["publisher"]    = p.publisher;
    j["appId"]        = p.app_id;
    j["folderName"]   = p.folder_name;
    j["mainExe"]      = p.main_exe;
    j["license"]      = p.license;
    j["outputFolder"] = p.output_folder;
    j["scope"]        = p.scope == Scope::PerMachine ? "machine" : "user";
    j["startMenu"]    = p.start_menu;
    j["desktop"]      = p.desktop;
    j["files"]        = nlohmann::ordered_json::array();
    for (const FileEntry &f : p.files) j["files"].push_back({{"source", f.source}, {"target", f.target}, {"folder", f.folder}});
    j["associations"] = nlohmann::ordered_json::array();
    for (const Association &a : p.associations) j["associations"].push_back({{"extension", a.extension}, {"description", a.description}});
    j["formats"] = nlohmann::ordered_json::array();
    for (Format f : p.formats) j["formats"].push_back(format_id(f));
    return j.dump(2) + "\n";
}

bool from_json(const std::string &text, Project &out, std::string &error)
{
    const nlohmann::json j = nlohmann::json::parse(text, nullptr, false);
    if (j.is_discarded() || !j.is_object()) {
        error = "This is not a project file.";
        return false;
    }
    if (j.value("kind", std::string()) != "bambu-studio-installer-project") {
        error = "This JSON file is not an installer project.";
        return false;
    }
    if (j.value("schema", 0) > 1) {
        error = "This project was saved by a newer version.";
        return false;
    }
    const auto str = [&j](const char *key) { return j.contains(key) && j[key].is_string() ? j[key].get<std::string>() : std::string(); };
    Project p;
    p.name          = str("name");
    p.version       = str("version");
    p.publisher     = str("publisher");
    p.app_id        = str("appId");
    p.folder_name   = str("folderName");
    p.main_exe      = str("mainExe");
    p.license       = str("license");
    p.output_folder = str("outputFolder");
    p.scope         = str("scope") == "machine" ? Scope::PerMachine : Scope::PerUser;
    p.start_menu    = j.value("startMenu", true);
    p.desktop       = j.value("desktop", false);
    if (j.contains("files") && j["files"].is_array())
        for (const auto &f : j["files"]) {
            if (!f.is_object()) continue;
            FileEntry e;
            e.source = f.value("source", std::string());
            e.target = f.value("target", std::string());
            e.folder = f.value("folder", false);
            p.files.push_back(e);
        }
    if (j.contains("associations") && j["associations"].is_array())
        for (const auto &a : j["associations"])
            if (a.is_object()) p.associations.push_back({a.value("extension", std::string()), a.value("description", std::string())});
    p.formats.clear();
    if (j.contains("formats") && j["formats"].is_array())
        for (const auto &f : j["formats"]) {
            Format format;
            if (f.is_string() && parse_format(f.get<std::string>(), format) &&
                std::find(p.formats.begin(), p.formats.end(), format) == p.formats.end())
                p.formats.push_back(format);
        }
    out = p;
    return true;
}

// ---------------------------------------------------------------- producers

std::string inno_script(const Project &p)
{
    std::ostringstream s;
    const bool         machine = p.scope == Scope::PerMachine;
    const std::string  main    = main_or_first(p);
    s << "; Made by Bambu Studio Local tools > Installer builder.\n";
    s << "[Setup]\n";
    s << "AppId={{" << p.app_id << "}\n";
    s << "AppName=" << inno_text(p.name) << "\n";
    s << "AppVersion=" << p.version << "\n";
    s << "VersionInfoVersion=" << version_four(p.version) << "\n";
    if (!p.publisher.empty()) s << "AppPublisher=" << inno_text(p.publisher) << "\n";
    s << "DefaultDirName={autopf}\\" << inno_text(install_folder_name(p)) << "\n";
    s << "DisableProgramGroupPage=yes\n";
    s << "PrivilegesRequired=" << (machine ? "admin" : "lowest") << "\n";
    s << "ArchitecturesAllowed=x64compatible\n";
    s << "ArchitecturesInstallIn64BitMode=x64compatible\n";
    s << "OutputDir=" << inno_text(p.output_folder) << "\n";
    std::string base = file_name(output_file(p, Format::Inno));
    s << "OutputBaseFilename=" << inno_text(base.substr(0, base.size() - 4)) << "\n";
    s << "Compression=lzma2\nSolidCompression=yes\nWizardStyle=modern\n";
    if (!main.empty()) s << "UninstallDisplayIcon={app}\\" << inno_text(main) << "\n";
    if (!p.license.empty()) s << "LicenseFile=" << inno_text(p.license) << "\n";
    if (!p.associations.empty()) s << "ChangesAssociations=yes\n";

    s << "\n[Files]\n";
    for (const FileEntry &f : p.files) {
        const std::string target = clean_relative(f.target);
        if (f.folder) {
            std::string src = f.source;
            while (!src.empty() && (src.back() == '\\' || src.back() == '/')) src.pop_back();
            s << "Source: " << inno_quoted(src + "\\*") << "; DestDir: \"{app}\\" << inno_dest(join(target, file_name(f.source)))
              << "\"; Flags: ignoreversion recursesubdirs createallsubdirs\n";
        } else {
            s << "Source: " << inno_quoted(f.source) << "; DestDir: \"{app}" << (target.empty() ? "" : "\\" + inno_dest(target)) << "\"; Flags: ignoreversion\n";
        }
    }

    if (!main.empty() && (p.start_menu || p.desktop)) {
        s << "\n[Icons]\n";
        const std::string fn = "\"{app}\\" + inno_dest(main) + "\"";
        if (p.start_menu) s << "Name: \"{autoprograms}\\" << inno_dest(p.name) << "\"; Filename: " << fn << "\n";
        if (p.desktop) s << "Name: \"{autodesktop}\\" << inno_dest(p.name) << "\"; Filename: " << fn << "\n";
    }

    if (!main.empty() && !p.associations.empty()) {
        s << "\n[Registry]\n";
        for (const Association &a : p.associations) {
            const std::string id = prog_id(p, a.extension);
            s << "Root: HKA; Subkey: \"Software\\Classes\\" << a.extension << "\\OpenWithProgids\"; ValueType: string; ValueName: \"" << id
              << "\"; ValueData: \"\"; Flags: uninsdeletevalue\n";
            s << "Root: HKA; Subkey: \"Software\\Classes\\" << id << "\"; ValueType: string; ValueName: \"\"; ValueData: "
              << inno_quoted(a.description.empty() ? a.extension : a.description) << "; Flags: uninsdeletekey\n";
            s << "Root: HKA; Subkey: \"Software\\Classes\\" << id << "\\shell\\open\\command\"; ValueType: string; ValueName: \"\"; ValueData: \"\"\"{app}\\"
              << inno_dest(main) << "\"\" \"\"%1\"\"\"\n";
        }
    }
    return s.str();
}

std::string wix_source(const Project &p)
{
    std::ostringstream s;
    const std::string  main = main_or_first(p);
    s << "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n";
    s << "<!-- Made by Bambu Studio Local tools > Installer builder. Build with: wix build -arch x64 -->\n";
    s << "<Wix xmlns=\"http://wixtoolset.org/schemas/v4/wxs\">\n";
    s << "  <Package Name=\"" << xml(p.name) << "\" Manufacturer=\"" << xml(p.publisher.empty() ? p.name : p.publisher) << "\" Version=\"" << p.version
      << "\" UpgradeCode=\"{" << p.app_id << "}\" Scope=\"" << (p.scope == Scope::PerMachine ? "perMachine" : "perUser") << "\">\n";
    s << "    <MajorUpgrade DowngradeErrorMessage=\"A newer version of [ProductName] is already installed.\" />\n";
    s << "    <MediaTemplate EmbedCab=\"yes\" />\n";
    s << "    <StandardDirectory Id=\"ProgramFiles64Folder\">\n";
    s << "      <Directory Id=\"INSTALLFOLDER\" Name=\"" << xml(install_folder_name(p)) << "\" />\n";
    s << "    </StandardDirectory>\n";
    s << "    <Feature Id=\"Main\">\n      <ComponentGroupRef Id=\"AppFiles\" />\n";
    if (!main.empty() && p.start_menu) s << "      <ComponentRef Id=\"StartMenuShortcut\" />\n";
    if (!main.empty() && p.desktop) s << "      <ComponentRef Id=\"DesktopShortcut\" />\n";
    if (!main.empty() && !p.associations.empty()) s << "      <ComponentRef Id=\"FileTypes\" />\n";
    s << "    </Feature>\n";
    s << "    <ComponentGroup Id=\"AppFiles\" Directory=\"INSTALLFOLDER\">\n";
    for (const FileEntry &f : p.files) {
        const std::string target = clean_relative(f.target);
        if (f.folder) {
            std::string src = f.source;
            while (!src.empty() && (src.back() == '\\' || src.back() == '/')) src.pop_back();
            s << "      <Files Include=\"" << xml(src) << "\\**\" Subdirectory=\"" << xml(join(target, file_name(f.source))) << "\" />\n";
        } else {
            s << "      <Component" << (target.empty() ? std::string() : " Subdirectory=\"" + xml(target) + "\"") << ">\n";
            s << "        <File Source=\"" << xml(f.source) << "\" />\n      </Component>\n";
        }
    }
    s << "    </ComponentGroup>\n";
    const std::string reg_key = "Software\\" + xml(safe_for_file(p.publisher.empty() ? p.name : p.publisher)) + "\\" + xml(safe_for_file(p.name));
    const auto shortcut = [&](const char *dir, const char *id) {
        s << "    <StandardDirectory Id=\"" << dir << "\">\n";
        s << "      <Component Id=\"" << id << "\">\n";
        s << "        <Shortcut Id=\"" << id << "Link\" Name=\"" << xml(p.name) << "\" Target=\"[INSTALLFOLDER]" << xml(main)
          << "\" WorkingDirectory=\"INSTALLFOLDER\" />\n";
        s << "        <RegistryValue Root=\"HKCU\" Key=\"" << reg_key << "\" Name=\"" << id << "\" Type=\"integer\" Value=\"1\" KeyPath=\"yes\" />\n";
        s << "      </Component>\n    </StandardDirectory>\n";
    };
    if (!main.empty() && p.start_menu) shortcut("ProgramMenuFolder", "StartMenuShortcut");
    if (!main.empty() && p.desktop) shortcut("DesktopFolder", "DesktopShortcut");
    if (!main.empty() && !p.associations.empty()) {
        s << "    <Component Id=\"FileTypes\" Directory=\"INSTALLFOLDER\">\n";
        bool first = true;
        for (const Association &a : p.associations) {
            const std::string id = prog_id(p, a.extension);
            s << "      <RegistryValue Root=\"HKMU\" Key=\"Software\\Classes\\" << xml(a.extension) << "\\OpenWithProgids\" Name=\"" << xml(id)
              << "\" Type=\"string\" Value=\"\"" << (first ? " KeyPath=\"yes\"" : "") << " />\n";
            s << "      <RegistryValue Root=\"HKMU\" Key=\"Software\\Classes\\" << xml(id) << "\" Type=\"string\" Value=\""
              << xml(a.description.empty() ? a.extension : a.description) << "\" />\n";
            s << "      <RegistryValue Root=\"HKMU\" Key=\"Software\\Classes\\" << xml(id) << "\\shell\\open\\command\" Type=\"string\" Value=\"&quot;[INSTALLFOLDER]"
              << xml(main) << "&quot; &quot;%1&quot;\" />\n";
            first = false;
        }
        s << "    </Component>\n";
    }
    s << "  </Package>\n</Wix>\n";
    return s.str();
}

std::string nsis_script(const Project &p)
{
    std::ostringstream s;
    const bool         machine = p.scope == Scope::PerMachine;
    const std::string  main    = main_or_first(p);
    const std::string  uninst  = "Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\{" + p.app_id + "}";
    const std::string  context = machine ? "all" : "current";
    s << "; Made by Bambu Studio Local tools > Installer builder.\n";
    s << "Unicode true\n";
    s << "Name " << nsis_quoted(p.name) << "\n";
    s << "OutFile " << nsis_quoted(output_file(p, Format::Nsis)) << "\n";
    s << "RequestExecutionLevel " << (machine ? "admin" : "user") << "\n";
    s << "InstallDir \"" << (machine ? "$PROGRAMFILES64\\" : "$LOCALAPPDATA\\Programs\\") << nsis_text(install_folder_name(p)) << "\"\n";
    s << "VIProductVersion " << version_four(p.version) << "\n";
    s << "VIAddVersionKey \"ProductName\" " << nsis_quoted(p.name) << "\n";
    s << "VIAddVersionKey \"FileVersion\" " << nsis_quoted(p.version) << "\n";
    if (!p.license.empty()) s << "LicenseData " << nsis_quoted(p.license) << "\nPage license\n";
    s << "Page directory\nPage instfiles\nUninstPage uninstConfirm\nUninstPage instfiles\n\n";

    s << "Section \"Install\"\n";
    s << "  SetShellVarContext " << context << "\n";
    for (const FileEntry &f : p.files) {
        const std::string target = clean_relative(f.target);
        if (f.folder) {
            std::string src = f.source;
            while (!src.empty() && (src.back() == '\\' || src.back() == '/')) src.pop_back();
            s << "  SetOutPath \"$INSTDIR\\" << nsis_text(join(target, file_name(f.source))) << "\"\n";
            s << "  File /r " << nsis_quoted(src + "\\*") << "\n";
        } else {
            s << "  SetOutPath \"$INSTDIR" << (target.empty() ? "" : "\\" + nsis_text(target)) << "\"\n";
            s << "  File " << nsis_quoted(f.source) << "\n";
        }
    }
    s << "  SetOutPath \"$INSTDIR\"\n";
    s << "  WriteUninstaller \"$INSTDIR\\Uninstall.exe\"\n";
    const std::string exe = "$INSTDIR\\" + nsis_text(main);
    if (!main.empty() && p.start_menu) s << "  CreateShortcut \"$SMPROGRAMS\\" << nsis_text(p.name) << ".lnk\" \"" << exe << "\"\n";
    if (!main.empty() && p.desktop) s << "  CreateShortcut \"$DESKTOP\\" << nsis_text(p.name) << ".lnk\" \"" << exe << "\"\n";
    if (!main.empty())
        for (const Association &a : p.associations) {
            const std::string id = prog_id(p, a.extension);
            s << "  WriteRegStr SHCTX \"Software\\Classes\\" << a.extension << "\\OpenWithProgids\" \"" << id << "\" \"\"\n";
            s << "  WriteRegStr SHCTX \"Software\\Classes\\" << id << "\" \"\" " << nsis_quoted(a.description.empty() ? a.extension : a.description) << "\n";
            s << "  WriteRegStr SHCTX \"Software\\Classes\\" << id << "\\shell\\open\\command\" \"\" `\"" << exe << "\" \"%1\"`\n";
        }
    s << "  WriteRegStr SHCTX \"" << uninst << "\" \"DisplayName\" " << nsis_quoted(p.name) << "\n";
    s << "  WriteRegStr SHCTX \"" << uninst << "\" \"DisplayVersion\" " << nsis_quoted(p.version) << "\n";
    if (!p.publisher.empty()) s << "  WriteRegStr SHCTX \"" << uninst << "\" \"Publisher\" " << nsis_quoted(p.publisher) << "\n";
    s << "  WriteRegStr SHCTX \"" << uninst << "\" \"UninstallString\" `\"$INSTDIR\\Uninstall.exe\"`\n";
    s << "  WriteRegStr SHCTX \"" << uninst << "\" \"QuietUninstallString\" `\"$INSTDIR\\Uninstall.exe\" /S`\n";
    s << "SectionEnd\n\n";

    s << "Section \"Uninstall\"\n";
    s << "  SetShellVarContext " << context << "\n";
    if (!main.empty() && p.start_menu) s << "  Delete \"$SMPROGRAMS\\" << nsis_text(p.name) << ".lnk\"\n";
    if (!main.empty() && p.desktop) s << "  Delete \"$DESKTOP\\" << nsis_text(p.name) << ".lnk\"\n";
    if (!main.empty())
        for (const Association &a : p.associations) {
            const std::string id = prog_id(p, a.extension);
            s << "  DeleteRegValue SHCTX \"Software\\Classes\\" << a.extension << "\\OpenWithProgids\" \"" << id << "\"\n";
            s << "  DeleteRegKey SHCTX \"Software\\Classes\\" << id << "\"\n";
        }
    s << "  DeleteRegKey SHCTX \"" << uninst << "\"\n";
    s << "  RMDir /r \"$INSTDIR\"\n";
    s << "SectionEnd\n";
    return s.str();
}

std::string zip_script(const Project &p)
{
    std::ostringstream s;
    s << "# Made by Bambu Studio Local tools > Installer builder: a portable zip.\n";
    s << "$ErrorActionPreference = 'Stop'\n";
    s << "$out = " << ps_quote(p.output_folder) << "\n";
    s << "$zip = " << ps_quote(output_file(p, Format::PortableZip)) << "\n";
    s << "$stage = Join-Path ([IO.Path]::GetTempPath()) ('installer-stage-' + [guid]::NewGuid())\n";
    s << "$root = Join-Path $stage " << ps_quote(install_folder_name(p)) << "\n";
    s << "New-Item -ItemType Directory -Force -Path $root, $out | Out-Null\n";
    s << "try {\n";
    for (const FileEntry &f : p.files) {
        const std::string target = clean_relative(f.target);
        s << "  $dest = " << (target.empty() ? std::string("$root") : "Join-Path $root " + ps_quote(target)) << "\n";
        s << "  New-Item -ItemType Directory -Force -Path $dest | Out-Null\n";
        s << "  Copy-Item -LiteralPath " << ps_quote(f.source) << " -Destination $dest" << (f.folder ? " -Recurse" : "") << " -Force\n";
    }
    s << "  if (Test-Path -LiteralPath $zip) { Remove-Item -LiteralPath $zip -Force }\n";
    s << "  Compress-Archive -Path $root -DestinationPath $zip\n";
    s << "} finally {\n  Remove-Item -LiteralPath $stage -Recurse -Force -ErrorAction SilentlyContinue\n}\n";
    return s.str();
}

std::string producer_source(const Project &p, Format f)
{
    switch (f) {
    case Format::Inno: return inno_script(p);
    case Format::Wix: return wix_source(p);
    case Format::Nsis: return nsis_script(p);
    default: return zip_script(p);
    }
}

// ---------------------------------------------------------------- build and test

std::string build_script(const Project &p, Format f, const std::string &source_path)
{
    std::ostringstream s;
    const std::string  out = output_file(p, f);
    s << "$ErrorActionPreference = 'Stop'\n";
    s << "$source = " << ps_quote(source_path) << "\n";
    s << "$out = " << ps_quote(out) << "\n";
    s << "New-Item -ItemType Directory -Force -Path " << ps_quote(p.output_folder) << " | Out-Null\n";
    s << "function Find-Tool([string[]]$names, [string[]]$paths) {\n";
    s << "  foreach ($n in $names) { $c = Get-Command $n -ErrorAction SilentlyContinue | Select-Object -First 1; if ($c) { return $c.Source } }\n";
    s << "  foreach ($p in $paths) { if ($p -and (Test-Path -LiteralPath $p)) { return $p } }\n  return $null\n}\n";
    s << "function Run-Tool([string]$tool, [string[]]$arguments) {\n";
    s << "  $ErrorActionPreference = 'Continue'\n";
    s << "  $log = & $tool @arguments 2>&1 | Out-String\n";
    s << "  $code = $LASTEXITCODE\n";
    s << "  $ErrorActionPreference = 'Stop'\n";
    s << "  if ($code -ne 0) { $tail = ($log -split \"`r?`n\" | Where-Object { $_ } | Select-Object -Last 25) -join \"`n\"; throw \"$(Split-Path $tool -Leaf) stopped with exit code $code.`n$tail\" }\n";
    s << "}\n";
    s << "if (Test-Path -LiteralPath $out) { Remove-Item -LiteralPath $out -Force }\n";
    switch (f) {
    case Format::Inno:
        s << "$tool = Find-Tool @('ISCC.exe') @(\"${env:ProgramFiles(x86)}\\Inno Setup 6\\ISCC.exe\", \"$env:ProgramFiles\\Inno Setup 6\\ISCC.exe\", "
             "\"$env:LOCALAPPDATA\\Programs\\Inno Setup 6\\ISCC.exe\")\n";
        s << "if (-not $tool) { throw 'Inno Setup 6 is not installed on this computer. Install it from jrsoftware.org, then build again.' }\n";
        s << "Run-Tool $tool @('/Q', $source)\n";
        break;
    case Format::Wix:
        s << "$tool = Find-Tool @('wix.exe') @(\"$env:USERPROFILE\\.dotnet\\tools\\wix.exe\")\n";
        s << "if (-not $tool) { throw 'The WiX toolset is not installed on this computer. Install it with: dotnet tool install --global wix' }\n";
        s << "Run-Tool $tool @('build', '-arch', 'x64', '-o', $out, $source)\n";
        break;
    case Format::Nsis:
        s << "$tool = Find-Tool @('makensis.exe') @(\"${env:ProgramFiles(x86)}\\NSIS\\makensis.exe\", \"$env:ProgramFiles\\NSIS\\makensis.exe\")\n";
        s << "if (-not $tool) { throw 'NSIS is not installed on this computer. Install it from nsis.sourceforge.io, then build again.' }\n";
        s << "Run-Tool $tool @('/V2', $source)\n";
        break;
    default:
        s << "& $source\n";
        break;
    }
    s << "if (-not (Test-Path -LiteralPath $out)) { throw \"The build finished but $out is missing.\" }\n";
    s << "$hash = (Get-FileHash -LiteralPath $out -Algorithm SHA256).Hash\n";
    s << "Write-Output (@{ output = $out; sha256 = $hash } | ConvertTo-Json -Compress)\n";
    return s.str();
}

std::string test_body(const Project &p, Format f, const std::string &installer, const std::string &test_folder)
{
    std::ostringstream s;
    s << "$installer = " << ps_quote(installer) << "\n";
    s << "$dir = " << ps_quote(test_folder) << "\n";
    s << "if (-not (Test-Path -LiteralPath $installer)) { throw \"Build the installer first: $installer is missing.\" }\n";
    s << "Step 'Preparing a throwaway folder'\n";
    s << "if (Test-Path -LiteralPath $dir) { Remove-Item -LiteralPath $dir -Recurse -Force }\n";
    s << "New-Item -ItemType Directory -Force -Path (Split-Path -Parent $dir) | Out-Null\n";
    s << "$root = $dir\n";
    s << "Step 'Installing silently'\n";
    switch (f) {
    case Format::Inno:
        s << "$run = Start-Process -FilePath $installer -ArgumentList ('/VERYSILENT /SUPPRESSMSGBOXES /NORESTART /SP- /DIR=\"' + $dir + '\"') -Wait -PassThru\n";
        break;
    case Format::Nsis: s << "$run = Start-Process -FilePath $installer -ArgumentList ('/S /D=' + $dir) -Wait -PassThru\n"; break;
    case Format::Wix:
        s << "$run = Start-Process -FilePath 'msiexec.exe' -ArgumentList ('/i \"' + $installer + '\" /qn /norestart INSTALLFOLDER=\"' + $dir + '\"') -Wait -PassThru\n";
        break;
    default:
        s << "Expand-Archive -LiteralPath $installer -DestinationPath $dir\n";
        s << "$root = Join-Path $dir " << ps_quote(install_folder_name(p)) << "\n";
        s << "$run = [pscustomobject]@{ ExitCode = 0 }\n";
        break;
    }
    s << "if ($run.ExitCode -ne 0 -and $run.ExitCode -ne 3010) { throw \"The installer stopped with exit code $($run.ExitCode).\" }\n";
    s << "Cancelled\n";
    s << "Step 'Checking every installed file against its source'\n";
    s << "$missing = New-Object System.Collections.Generic.List[string]\n";
    s << "$changed = New-Object System.Collections.Generic.List[string]\n";
    s << "$checked = 0\n";
    s << "function Check-File([string]$rel, [string]$src) {\n";
    s << "  $script:checked++\n";
    s << "  $path = Join-Path $root $rel\n";
    s << "  if (-not (Test-Path -LiteralPath $path -PathType Leaf)) { $missing.Add($rel); return }\n";
    s << "  if ((Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash -ne (Get-FileHash -LiteralPath $src -Algorithm SHA256).Hash) { $changed.Add($rel) }\n";
    s << "}\n";
    const std::vector<std::string> paths = installed_paths(p);
    for (std::size_t i = 0; i < p.files.size(); ++i) {
        const FileEntry &e = p.files[i];
        if (e.folder) {
            std::string src = e.source;
            while (!src.empty() && (src.back() == '\\' || src.back() == '/')) src.pop_back();
            s << "$src = " << ps_quote(src) << "\n";
            s << "foreach ($f in Get-ChildItem -LiteralPath $src -Recurse -File -Force) { Check-File (Join-Path " << ps_quote(paths[i])
              << " $f.FullName.Substring($src.Length).TrimStart('\\')) $f.FullName }\n";
        } else {
            s << "Check-File " << ps_quote(paths[i]) << " " << ps_quote(e.source) << "\n";
        }
    }
    const std::string main = main_or_first(p);
    if (!main.empty())
        s << "if (-not (Test-Path -LiteralPath (Join-Path $root " << ps_quote(main) << ")) -and -not $missing.Contains(" << ps_quote(main) << ")) { $missing.Add("
          << ps_quote(main) << ") }\n";
    s << "Cancelled\n";
    s << "Step 'Uninstalling silently'\n";
    switch (f) {
    case Format::Inno:
        s << "$un = Get-ChildItem -LiteralPath $root -Filter 'unins*.exe' -File | Select-Object -First 1\n";
        s << "if ($un) { Start-Process -FilePath $un.FullName -ArgumentList '/VERYSILENT /SUPPRESSMSGBOXES /NORESTART' -Wait | Out-Null }\n";
        break;
    case Format::Nsis:
        s << "$un = Join-Path $root 'Uninstall.exe'\n";
        s << "if (Test-Path -LiteralPath $un) { Start-Process -FilePath $un -ArgumentList '/S' -Wait | Out-Null }\n";
        break;
    case Format::Wix:
        s << "Start-Process -FilePath 'msiexec.exe' -ArgumentList ('/x \"' + $installer + '\" /qn /norestart') -Wait | Out-Null\n";
        break;
    default: s << "Remove-Item -LiteralPath $root -Recurse -Force\n"; break;
    }
    s << "for ($i = 0; $i -lt 60 -and (Test-Path -LiteralPath $root); $i++) { Start-Sleep -Seconds 1 }\n";
    s << "$removed = -not (Test-Path -LiteralPath $root)\n";
    s << "if (Test-Path -LiteralPath $dir) { Remove-Item -LiteralPath $dir -Recurse -Force -ErrorAction SilentlyContinue }\n";
    s << "$Extra = [ordered]@{ checked = $checked; missing = @($missing); changed = @($changed); removed = $removed }\n";
    s << "if ($missing.Count -gt 0) { throw \"$($missing.Count) of $checked files were not installed, starting with $($missing[0]).\" }\n";
    s << "if ($changed.Count -gt 0) { throw \"$($changed.Count) of $checked files differ from their source, starting with $($changed[0]).\" }\n";
    s << "if (-not $removed) { throw 'The uninstaller left files behind in the test folder.' }\n";
    return s.str();
}

std::string standalone_script(const std::string &body)
{
    std::ostringstream s;
    s << "$ErrorActionPreference = 'Stop'\n";
    s << "$Extra = $null\n";
    s << "function Step([string]$text) { Write-Host $text }\n";
    s << "function Cancelled { }\n";
    s << "try {\n" << body << "  Write-Output (@{ ok = $true; message = 'Done'; extra = $Extra } | ConvertTo-Json -Compress -Depth 5)\n";
    s << "} catch {\n  Write-Output (@{ ok = $false; message = $_.Exception.Message; extra = $Extra } | ConvertTo-Json -Compress -Depth 5)\n  exit 1\n}\n";
    return s.str();
}

// ---------------------------------------------------------------- Inno Setup conversion

namespace {

std::string inno_unquote(std::string v)
{
    v = trim(v);
    if (v.size() >= 2 && v.front() == '"' && v.back() == '"') v = replace_all(v.substr(1, v.size() - 2), "\"\"", "\"");
    return replace_all(v, "{{", "{");
}

// "Source: "a"; DestDir: "{app}"; Flags: x" -> {source: a, destdir: {app}, flags: x}
std::map<std::string, std::string> inno_params(const std::string &line)
{
    std::map<std::string, std::string> out;
    std::string                        part;
    bool                               quoted = false;
    const auto flush = [&]() {
        const std::size_t colon = part.find(':');
        if (colon != std::string::npos) out[lower(trim(part.substr(0, colon)))] = inno_unquote(part.substr(colon + 1));
        part.clear();
    };
    for (char c : line) {
        if (c == '"') quoted = !quoted;
        if (c == ';' && !quoted) flush();
        else part += c;
    }
    flush();
    return out;
}

// "{app}\bin" -> "bin"; false when it is not inside {app}.
bool app_relative(const std::string &dest, std::string &rel)
{
    if (!starts_with_ci(dest, "{app}")) return false;
    rel = clean_relative(dest.substr(5));
    return true;
}

} // namespace

bool import_inno(const std::string &iss, Project &out, std::vector<std::string> &notes)
{
    Project                            p;
    p.formats = {Format::Inno};
    p.start_menu = false;
    std::string                        section;
    std::vector<std::string>           setup_skipped, sections_skipped;
    std::map<std::string, std::string> prog_desc;          // ProgId -> description
    std::vector<std::pair<std::string, std::string>> ext_prog; // .ext -> ProgId
    bool                               privileges_set = false, defaults_machine = false, preprocessor = false;
    std::stringstream                  in(iss);
    std::string                        raw;
    bool                               any = false;
    while (std::getline(in, raw)) {
        if (!raw.empty() && raw.back() == '\r') raw.pop_back();
        const std::string line = trim(raw);
        if (line.empty() || line[0] == ';') continue;
        if (line[0] == '#') {
            preprocessor = true;
            continue;
        }
        if (line.front() == '[' && line.back() == ']') {
            section = lower(line.substr(1, line.size() - 2));
            if (section != "setup" && section != "files" && section != "icons" && section != "registry" && section != "languages" && section != "tasks")
                sections_skipped.push_back(line);
            continue;
        }
        if (section == "setup") {
            const std::size_t eq = line.find('=');
            if (eq == std::string::npos) continue;
            any                     = true;
            const std::string key   = lower(trim(line.substr(0, eq)));
            const std::string value = inno_unquote(line.substr(eq + 1));
            if (key == "appname") p.name = value;
            else if (key == "appversion") p.version = value;
            else if (key == "apppublisher") p.publisher = value;
            else if (key == "appid") {
                std::string id = value;
                id.erase(std::remove(id.begin(), id.end(), '{'), id.end());
                id.erase(std::remove(id.begin(), id.end(), '}'), id.end());
                for (char &c : id) c = char(std::toupper(static_cast<unsigned char>(c)));
                p.app_id = id;
            } else if (key == "defaultdirname") {
                p.folder_name = file_name(value);
                defaults_machine = starts_with_ci(value, "{pf") || starts_with_ci(value, "{commonpf");
                if (starts_with_ci(value, "{userpf") || starts_with_ci(value, "{localappdata")) {
                    p.scope        = Scope::PerUser;
                    privileges_set = true;
                }
            } else if (key == "privilegesrequired") {
                p.scope        = lower(value) == "lowest" ? Scope::PerUser : Scope::PerMachine;
                privileges_set = true;
            } else if (key == "outputdir") p.output_folder = value;
            else if (key == "licensefile") p.license = value;
            else if (key == "changesassociations" || key == "uninstalldisplayicon" || key == "outputbasefilename" || key == "disableprogramgrouppage" ||
                     key == "compression" || key == "solidcompression" || key == "wizardstyle" || key == "architecturesallowed" ||
                     key == "architecturesinstallin64bitmode" || key == "versioninfoversion")
                ; // made again from the project
            else setup_skipped.push_back(trim(line.substr(0, eq)));
        } else if (section == "files") {
            any = true;
            auto        params = inno_params(line);
            std::string source = params["source"], rel;
            if (!app_relative(params["destdir"], rel)) {
                notes.push_back("Skipped " + source + ": it installs outside the app folder.");
                continue;
            }
            const bool recurse = lower(params["flags"]).find("recursesubdirs") != std::string::npos;
            if (source.size() > 2 && source.substr(source.size() - 2) == "\\*") {
                const std::string folder = source.substr(0, source.size() - 2);
                const std::string name   = file_name(folder);
                const std::size_t cut    = rel.find_last_of('\\');
                const std::string last   = cut == std::string::npos ? rel : rel.substr(cut + 1);
                if (!recurse || lower(last) != lower(name)) {
                    notes.push_back("Skipped " + source + ": only a whole folder copied into a folder of the same name carries over.");
                    continue;
                }
                p.files.push_back({folder, cut == std::string::npos ? std::string() : rel.substr(0, cut), true});
            } else if (source.find_first_of("*?") != std::string::npos) {
                notes.push_back("Skipped " + source + ": wildcards other than a whole folder do not carry over.");
            } else {
                if (!params["destname"].empty()) notes.push_back(source + " was renamed on install; it keeps its own name now.");
                p.files.push_back({source, rel, false});
            }
        } else if (section == "icons") {
            any         = true;
            auto params = inno_params(line);
            const std::string name = lower(params["name"]);
            std::string       rel;
            if (app_relative(params["filename"], rel) && !rel.empty()) p.main_exe = rel;
            if (name.rfind("{autoprograms}", 0) == 0 || name.rfind("{group}", 0) == 0 || name.rfind("{commonprograms}", 0) == 0 || name.rfind("{userprograms}", 0) == 0)
                p.start_menu = true;
            else if (name.rfind("{autodesktop}", 0) == 0 || name.rfind("{commondesktop}", 0) == 0 || name.rfind("{userdesktop}", 0) == 0)
                p.desktop = true;
            else notes.push_back("Skipped the shortcut " + params["name"] + ".");
        } else if (section == "registry") {
            any         = true;
            auto params = inno_params(line);
            std::string key = clean_relative(params["subkey"]);
            if (!starts_with_ci(key, "Software\\Classes\\")) {
                notes.push_back("Skipped the registry key " + params["subkey"] + ".");
                continue;
            }
            key = key.substr(17);
            if (!key.empty() && key[0] == '.') {
                const std::size_t slash = key.find('\\');
                const std::string ext   = slash == std::string::npos ? key : key.substr(0, slash);
                std::string       prog  = slash != std::string::npos && lower(key.substr(slash + 1)) == "openwithprogids" ? params["valuename"] : params["valuedata"];
                ext_prog.push_back({ext, prog});
            } else if (key.find('\\') == std::string::npos && params["valuename"].empty()) {
                prog_desc[lower(key)] = params["valuedata"];
            }
        }
    }
    for (const auto &[ext, prog] : ext_prog) {
        bool dup = false;
        for (const Association &a : p.associations) dup |= lower(a.extension) == lower(ext);
        if (!dup) p.associations.push_back({ext, prog_desc.count(lower(prog)) ? prog_desc[lower(prog)] : std::string()});
    }
    if (!privileges_set) p.scope = defaults_machine ? Scope::PerMachine : Scope::PerUser;
    if (preprocessor) notes.push_back("Preprocessor lines (#define, #include) were not expanded; check names and paths that used them.");
    if (!setup_skipped.empty()) {
        std::string l = "Not carried over from [Setup]:";
        for (std::size_t i = 0; i < setup_skipped.size(); ++i) l += (i ? ", " : " ") + setup_skipped[i];
        notes.push_back(l + ".");
    }
    for (const std::string &sct : sections_skipped) notes.push_back("Not carried over: the " + sct + " section.");
    if (!any) return false;
    out = p;
    return true;
}

}}} // namespace Slic3r::GUI::InstallerBuilder
