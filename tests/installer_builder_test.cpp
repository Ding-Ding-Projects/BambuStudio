// Standalone assertions for src/slic3r/GUI/InstallerBuilder/InstallerPlan.cpp:
// project checks, the project file, each format's source, the build and test
// install scripts and the Inno Setup conversion. Compiled and run by
// tests/installer_builder.test.mjs.
#include "src/slic3r/GUI/InstallerBuilder/InstallerPlan.cpp"

#include <cstdio>

using namespace Slic3r::GUI::InstallerBuilder;

static int failures = 0;
#define CHECK(cond)                                                                                  \
    do {                                                                                             \
        if (!(cond)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); ++failures; }      \
    } while (0)

static bool has(const std::string &text, const std::string &part) { return text.find(part) != std::string::npos; }
static bool any_has(const std::vector<std::string> &list, const std::string &part)
{
    for (const auto &x : list)
        if (has(x, part)) return true;
    return false;
}

static Project sample()
{
    Project p;
    p.name          = "Plate Notes";
    p.version       = "1.2.3";
    p.publisher     = "Kit & Co";
    p.app_id        = "8B5A3C1E-0D2F-4A6B-9C7D-1E2F3A4B5C6D";
    p.main_exe      = "bin\\PlateNotes.exe";
    p.output_folder = "D:\\Out";
    p.files         = {{"C:\\Build\\PlateNotes.exe", "bin", false}, {"C:\\Build\\models", "data", true}, {"C:\\Build\\readme.txt", "", false}};
    p.associations  = {{".pnote", "Plate note"}};
    p.desktop       = true;
    p.formats       = {Format::Inno, Format::Wix, Format::Nsis, Format::PortableZip};
    return p;
}

static void test_checks()
{
    CHECK(valid_version("1") && valid_version("1.2.3") && valid_version("255.65535.0.1"));
    CHECK(!valid_version("") && !valid_version("1.") && !valid_version("256.0") && !valid_version("1.2.3.4.5") && !valid_version("1.a"));
    CHECK(valid_app_id("8B5A3C1E-0D2F-4A6B-9C7D-1E2F3A4B5C6D"));
    CHECK(!valid_app_id("{8B5A3C1E-0D2F-4A6B-9C7D-1E2F3A4B5C6D}") && !valid_app_id("8b5a3c1e-0d2f-4a6b-9c7d-1e2f3a4b5c6d"));
    for (int i = 0; i < 20; ++i) CHECK(valid_app_id(new_app_id()));
    CHECK(new_app_id() != new_app_id());

    const Project good = sample();
    CHECK(validate(good).ok());
    CHECK(any_has(validate(good).warnings, "fourth") == false);

    Project p = good;
    p.name.clear();
    p.version = "1.x";
    p.app_id  = "nope";
    p.output_folder.clear();
    p.formats.clear();
    const Validation v = validate(p);
    CHECK(any_has(v.errors, "name") && any_has(v.errors, "version") && any_has(v.errors, "GUID") && any_has(v.errors, "folder for the built") &&
          any_has(v.errors, "format"));

    p = good;
    p.files.push_back({"C:\\Other\\PlateNotes.exe", "BIN", false});
    CHECK(any_has(validate(p).errors, "installed twice"));
    p = good;
    p.files[0].target = "..\\escape";
    CHECK(any_has(validate(p).errors, "leaves the install folder"));
    p = good;
    p.files[0].source = "relative\\x.exe";
    CHECK(any_has(validate(p).errors, "full path"));
    p = good;
    p.main_exe = "bin\\Missing.exe";
    CHECK(any_has(validate(p).errors, "not among the files"));
    p = good;
    p.main_exe = "data\\models\\tool.exe"; // inside a folder entry
    CHECK(validate(p).ok());
    p = good;
    p.main_exe.clear();
    CHECK(any_has(validate(p).errors, "shortcuts and file types open"));
    p = good;
    p.associations = {{"gcode", ""}, {".PNOTE", "x"}, {".pnote", "y"}};
    CHECK(any_has(validate(p).errors, "must look like") && any_has(validate(p).errors, "listed twice"));
    p = good;
    p.version = "1.2.3.4";
    CHECK(any_has(validate(p).warnings, "fourth"));
    p.scope = Scope::PerMachine;
    CHECK(any_has(validate(p).warnings, "administrator"));
}

static void test_names_and_file()
{
    const Project p = sample();
    CHECK(installed_paths(p) == (std::vector<std::string>{"bin\\PlateNotes.exe", "data\\models", "readme.txt"}));
    CHECK(output_file(p, Format::Inno) == "D:\\Out\\Plate Notes-1.2.3-setup.exe");
    CHECK(output_file(p, Format::Wix) == "D:\\Out\\Plate Notes-1.2.3.msi");
    CHECK(output_file(p, Format::Nsis) == "D:\\Out\\Plate Notes-1.2.3-nsis-setup.exe");
    CHECK(output_file(p, Format::PortableZip) == "D:\\Out\\Plate Notes-1.2.3-portable.zip");
    Project q = p;
    q.name = "A/B: C?";
    CHECK(install_folder_name(q) == "A-B- C-");

    Project back;
    std::string error;
    CHECK(from_json(to_json(p), back, error));
    CHECK(back.name == p.name && back.app_id == p.app_id && back.main_exe == p.main_exe && back.desktop && back.files.size() == 3 && back.files[1].folder &&
          back.associations.size() == 1 && back.formats.size() == 4 && back.formats[1] == Format::Wix);
    CHECK(!from_json("{\"kind\":\"other\"}", back, error) && has(error, "not an installer project"));
    CHECK(!from_json("not json", back, error));
    CHECK(!from_json("{\"kind\":\"bambu-studio-installer-project\",\"schema\":9}", back, error) && has(error, "newer"));
}

static void test_producers()
{
    Project p = sample();
    p.name     = "Plate {Notes}";
    const std::string iss = inno_script(p);
    CHECK(has(iss, "AppId={{8B5A3C1E-0D2F-4A6B-9C7D-1E2F3A4B5C6D}\n"));
    CHECK(has(iss, "AppName=Plate {{Notes}\n"));
    CHECK(has(iss, "PrivilegesRequired=lowest"));
    CHECK(has(iss, "Source: \"C:\\Build\\PlateNotes.exe\"; DestDir: \"{app}\\bin\"; Flags: ignoreversion\n"));
    CHECK(has(iss, "Source: \"C:\\Build\\models\\*\"; DestDir: \"{app}\\data\\models\"; Flags: ignoreversion recursesubdirs createallsubdirs\n"));
    CHECK(has(iss, "Source: \"C:\\Build\\readme.txt\"; DestDir: \"{app}\"; Flags: ignoreversion\n"));
    CHECK(has(iss, "Name: \"{autodesktop}\\Plate {{Notes}\"; Filename: \"{app}\\bin\\PlateNotes.exe\""));
    CHECK(has(iss, "Software\\Classes\\.pnote\\OpenWithProgids\"; ValueType: string; ValueName: \"PlateNotes.pnote\""));
    CHECK(has(iss, "ValueData: \"\"\"{app}\\bin\\PlateNotes.exe\"\" \"\"%1\"\"\""));
    CHECK(has(iss, "OutputBaseFilename=Plate {{Notes}-1.2.3-setup\n"));

    p = sample();
    const std::string wxs = wix_source(p);
    CHECK(has(wxs, "Manufacturer=\"Kit &amp; Co\""));
    CHECK(has(wxs, "UpgradeCode=\"{8B5A3C1E-0D2F-4A6B-9C7D-1E2F3A4B5C6D}\" Scope=\"perUser\""));
    CHECK(has(wxs, "<Component Subdirectory=\"bin\">\n        <File Source=\"C:\\Build\\PlateNotes.exe\" />"));
    CHECK(has(wxs, "<Files Include=\"C:\\Build\\models\\**\" Subdirectory=\"data\\models\" />"));
    CHECK(has(wxs, "<ComponentRef Id=\"DesktopShortcut\" />") && has(wxs, "Target=\"[INSTALLFOLDER]bin\\PlateNotes.exe\""));
    CHECK(has(wxs, "KeyPath=\"yes\" />") && has(wxs, "&quot;[INSTALLFOLDER]bin\\PlateNotes.exe&quot; &quot;%1&quot;"));
    p.scope = Scope::PerMachine;
    CHECK(has(wix_source(p), "Scope=\"perMachine\""));

    p = sample();
    p.name = "Cost $5 \"deal\"";
    const std::string nsi = nsis_script(p);
    CHECK(has(nsi, "Name \"Cost $$5 $\\\"deal$\\\"\"\n"));
    CHECK(has(nsi, "RequestExecutionLevel user") && has(nsi, "InstallDir \"$LOCALAPPDATA\\Programs\\"));
    CHECK(has(nsi, "SetOutPath \"$INSTDIR\\data\\models\"\n  File /r \"C:\\Build\\models\\*\"\n"));
    CHECK(has(nsi, "SetOutPath \"$INSTDIR\"\n  File \"C:\\Build\\readme.txt\"\n"));
    CHECK(has(nsi, "WriteUninstaller \"$INSTDIR\\Uninstall.exe\""));
    CHECK(has(nsi, "`\"$INSTDIR\\bin\\PlateNotes.exe\" \"%1\"`"));
    CHECK(has(nsi, "RMDir /r \"$INSTDIR\""));
    p.scope = Scope::PerMachine;
    CHECK(has(nsis_script(p), "SetShellVarContext all") && has(nsis_script(p), "$PROGRAMFILES64"));

    p = sample();
    const std::string zip = zip_script(p);
    CHECK(has(zip, "Copy-Item -LiteralPath 'C:\\Build\\models' -Destination $dest -Recurse -Force"));
    CHECK(has(zip, "$dest = Join-Path $root 'bin'") && has(zip, "Compress-Archive -Path $root"));
    CHECK(has(zip, "finally {\n  Remove-Item -LiteralPath $stage"));
    for (Format f : kFormats) CHECK(!producer_source(p, f).empty());
}

static void test_build_and_test_scripts()
{
    const Project p = sample();
    const std::string inno = build_script(p, Format::Inno, "D:\\Out\\x.iss");
    CHECK(has(inno, "Inno Setup 6\\ISCC.exe") && has(inno, "Run-Tool $tool @('/Q', $source)"));
    CHECK(has(inno, "$ErrorActionPreference = 'Continue'") && has(inno, "ConvertTo-Json -Compress"));
    CHECK(has(build_script(p, Format::Wix, "x.wxs"), "@('build', '-arch', 'x64', '-o', $out, $source)"));
    CHECK(has(build_script(p, Format::Nsis, "x.nsi"), "makensis.exe"));
    CHECK(has(build_script(p, Format::PortableZip, "x.ps1"), "& $source"));

    const std::string t = test_body(p, Format::Inno, "D:\\Out\\setup.exe", "C:\\Temp\\t1");
    CHECK(has(t, "/VERYSILENT /SUPPRESSMSGBOXES /NORESTART /SP- /DIR=\""));
    CHECK(has(t, "Check-File 'bin\\PlateNotes.exe' 'C:\\Build\\PlateNotes.exe'"));
    CHECK(has(t, "Get-ChildItem -LiteralPath $src -Recurse -File -Force) { Check-File (Join-Path 'data\\models'"));
    CHECK(has(t, "unins*.exe") && has(t, "$removed = -not (Test-Path -LiteralPath $root)"));
    CHECK(has(t, "throw 'The uninstaller left files behind"));
    const auto install = t.find("Installing silently"), check = t.find("Checking every"), uninstall = t.find("Uninstalling silently");
    CHECK(install < check && check < uninstall);
    CHECK(has(test_body(p, Format::Nsis, "s.exe", "C:\\T"), "'/S /D=' + $dir"));
    CHECK(has(test_body(p, Format::Wix, "a.msi", "C:\\T"), "/qn /norestart INSTALLFOLDER=\"' + $dir + '\"'"));
    CHECK(has(test_body(p, Format::Wix, "a.msi", "C:\\T"), "'/x \"' + $installer"));
    CHECK(has(test_body(p, Format::PortableZip, "a.zip", "C:\\T"), "$root = Join-Path $dir 'Plate Notes'"));

    const std::string wrapped = standalone_script("Step 'x'\n");
    CHECK(has(wrapped, "function Cancelled { }") && has(wrapped, "ok = $false") && has(wrapped, "exit 1"));
    CHECK(ps_quote("it's") == "'it''s'");
}

static void test_import()
{
    const std::string iss = "; sample\n#define MyApp \"Old\"\n[Setup]\nAppId={{1a2b3c4d-0000-4000-8000-00000000abcd}\nAppName=Old Tool\nAppVersion=2.0\n"
                            "AppPublisher=Someone\nDefaultDirName={autopf}\\Old Tool\nPrivilegesRequired=admin\nOutputDir=C:\\Out\nWizardStyle=modern\n"
                            "SetupIconFile=icon.ico\n\n[Files]\nSource: \"C:\\Src\\Old.exe\"; DestDir: \"{app}\"; Flags: ignoreversion\n"
                            "Source: \"C:\\Src\\res\\*\"; DestDir: \"{app}\\res\"; Flags: ignoreversion recursesubdirs\n"
                            "Source: \"C:\\Src\\*.dll\"; DestDir: \"{app}\"\nSource: \"C:\\Src\\x.ini\"; DestDir: \"{sys}\"\n\n"
                            "[Icons]\nName: \"{autoprograms}\\Old Tool\"; Filename: \"{app}\\Old.exe\"\n\n"
                            "[Registry]\nRoot: HKA; Subkey: \"Software\\Classes\\.old\\OpenWithProgids\"; ValueType: string; ValueName: \"Old.file\"; ValueData: \"\"\n"
                            "Root: HKA; Subkey: \"Software\\Classes\\Old.file\"; ValueType: string; ValueName: \"\"; ValueData: \"Old file\"\n\n"
                            "[Run]\nFilename: \"{app}\\Old.exe\"\n[Code]\nprocedure X; begin end;\n";
    Project                  p;
    std::vector<std::string> notes;
    CHECK(import_inno(iss, p, notes));
    CHECK(p.name == "Old Tool" && p.version == "2.0" && p.publisher == "Someone" && p.app_id == "1A2B3C4D-0000-4000-8000-00000000ABCD");
    CHECK(p.folder_name == "Old Tool" && p.scope == Scope::PerMachine && p.output_folder == "C:\\Out");
    CHECK(p.files.size() == 2 && p.files[0].source == "C:\\Src\\Old.exe" && p.files[1].folder && p.files[1].source == "C:\\Src\\res" && p.files[1].target.empty());
    CHECK(p.main_exe == "Old.exe" && p.start_menu && !p.desktop);
    CHECK(p.associations.size() == 1 && p.associations[0].extension == ".old" && p.associations[0].description == "Old file");
    CHECK(any_has(notes, "*.dll") && any_has(notes, "x.ini") && any_has(notes, "SetupIconFile") && any_has(notes, "[Run]") && any_has(notes, "[Code]") &&
          any_has(notes, "Preprocessor"));
    CHECK(validate(p).ok());

    // A project made here converts back to itself.
    Project original = sample();
    original.formats = {Format::Inno};
    Project again;
    notes.clear();
    CHECK(import_inno(inno_script(original), again, notes));
    CHECK(again.name == original.name && again.app_id == original.app_id && again.files.size() == 3 && again.main_exe == original.main_exe);
    CHECK(again.desktop && again.start_menu && again.associations.size() == 1 && again.associations[0].description == "Plate note");
    CHECK(notes.empty());

    CHECK(!import_inno("just text", p, notes));
}

int main()
{
    test_checks();
    test_names_and_file();
    test_producers();
    test_build_and_test_scripts();
    test_import();
    if (failures) {
        std::printf("%d installer builder check(s) failed\n", failures);
        return 1;
    }
    std::printf("Installer builder plans: all checks passed\n");
    return 0;
}
