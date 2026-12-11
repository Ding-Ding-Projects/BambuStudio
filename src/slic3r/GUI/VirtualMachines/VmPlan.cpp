#include "VmPlan.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <sstream>

namespace Slic3r { namespace GUI { namespace VirtualMachines {

namespace {

std::string lower(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    return text;
}

bool ends_with_ci(const std::string &text, const std::string &suffix)
{
    return text.size() >= suffix.size() && lower(text.substr(text.size() - suffix.size())) == suffix;
}

bool is_absolute_windows_path(const std::string &path)
{
    if (path.size() >= 3 && std::isalpha((unsigned char) path[0]) && path[1] == ':' && (path[2] == '\\' || path[2] == '/'))
        return true;
    return path.size() >= 3 && (path[0] == '\\' || path[0] == '/') && path[1] == path[0] && path[2] != path[0];
}

bool contains_ci(const std::vector<std::string> &list, const std::string &item)
{
    const std::string key = lower(item);
    return std::any_of(list.begin(), list.end(), [&](const std::string &x) { return lower(x) == key; });
}

std::string size_text(std::uint64_t bytes)
{
    std::ostringstream out;
    if (bytes % kGB == 0)
        out << bytes / kGB << " GB";
    else
        out << bytes / kMB << " MB";
    return out.str();
}

std::string header() { return "$ErrorActionPreference = 'Stop'\n"; }

} // namespace

const char *provider_name(Provider) { return "Hyper-V"; }

const char *guest_os_name(GuestOs os)
{
    switch (os) {
    case GuestOs::Windows: return "Windows";
    case GuestOs::Linux: return "Linux";
    default: return "Other";
    }
}

std::uint64_t round_memory(std::uint64_t bytes)
{
    const std::uint64_t step = 2 * kMB;
    return (bytes + step - 1) / step * step;
}

std::string unique_checkpoint_name(const std::string &base, const std::vector<std::string> &taken)
{
    if (!contains_ci(taken, base))
        return base;
    for (int i = 2;; ++i) {
        const std::string candidate = base + " (" + std::to_string(i) + ")";
        if (!contains_ci(taken, candidate))
            return candidate;
    }
}

Validation validate(const GuestRequest &r, const HostInfo &host)
{
    Validation v;
    if (!host.module_present || !host.feature_enabled)
        v.errors.push_back("Hyper-V is not turned on on this computer. Turn on Hyper-V in Windows Features, restart, then try again.");

    const std::string trimmed_name = [&] {
        const auto b = r.name.find_first_not_of(' ');
        const auto e = r.name.find_last_not_of(' ');
        return b == std::string::npos ? std::string() : r.name.substr(b, e - b + 1);
    }();
    if (trimmed_name.empty())
        v.errors.push_back("Give the guest a name.");
    else if (trimmed_name != r.name)
        v.errors.push_back("The name cannot start or end with a space.");
    else if (r.name.size() > 100)
        v.errors.push_back("Use a name of 100 characters or fewer.");
    else if (r.name.find_first_of("\\/:*?\"<>|") != std::string::npos)
        v.errors.push_back("The name cannot contain \\ / : * ? \" < > or |.");
    else if (contains_ci(host.guests, r.name))
        v.errors.push_back("A guest with this name already exists.");

    if (!is_absolute_windows_path(r.folder))
        v.errors.push_back("Choose a full folder path for the guest's files, such as D:\\Guests.");

    if (r.cpus < 1)
        v.errors.push_back("Give the guest at least one processor.");
    else if (host.logical_cpus > 0 && r.cpus > host.logical_cpus)
        v.errors.push_back("This computer has " + std::to_string(host.logical_cpus) + " logical processors; give the guest that many or fewer.");

    if (r.memory < 512 * kMB)
        v.errors.push_back("Give the guest at least 512 MB of memory.");
    else if (host.memory > 0 && r.memory > host.memory)
        v.errors.push_back("The guest cannot have more memory than this computer (" + size_text(host.memory) + ").");
    else if (host.memory > 0 && r.memory + 2 * kGB > host.memory)
        v.warnings.push_back("Leaving less than 2 GB for this computer can make both slow.");
    if (r.os == GuestOs::Windows && r.memory >= 512 * kMB && r.memory < 4 * kGB)
        v.warnings.push_back("Windows 11 needs at least 4 GB of memory.");

    if (!r.existing_disk.empty()) {
        if (!ends_with_ci(r.existing_disk, ".vhdx"))
            v.errors.push_back("These guests start only from a .vhdx disk. Convert a .vhd in Virtual disks first.");
        else if (!is_absolute_windows_path(r.existing_disk))
            v.errors.push_back("Choose the disk by its full path.");
    } else {
        if (r.disk_size < 1 * kGB)
            v.errors.push_back("Make the new disk at least 1 GB.");
        else if (r.disk_size > 64 * kTB)
            v.errors.push_back("A .vhdx disk can be at most 64 TB.");
        else if (r.os == GuestOs::Windows && r.disk_size < 64 * kGB)
            v.warnings.push_back("Windows 11 needs a disk of at least 64 GB.");
    }

    if (!r.install_media.empty()) {
        if (!ends_with_ci(r.install_media, ".iso"))
            v.errors.push_back("Install media must be an .iso file.");
        else if (!is_absolute_windows_path(r.install_media))
            v.errors.push_back("Choose the install media by its full path.");
    } else if (r.existing_disk.empty()) {
        v.warnings.push_back("The new disk is empty and there is no install media, so the guest will have nothing to start.");
    }

    if (!r.network_switch.empty() && host.module_present && host.feature_enabled && !contains_ci(host.switches, r.network_switch))
        v.errors.push_back("There is no virtual switch called " + r.network_switch + ".");

    if (r.os == GuestOs::Windows && !r.tpm)
        v.warnings.push_back("Windows 11 will not install without a TPM.");

    return v;
}

std::string ps_quote(const std::string &text)
{
    std::string out = "'";
    for (char c : text) {
        if (c == '\'')
            out += "''";
        else
            out += c;
    }
    return out + "'";
}

Script host_script()
{
    Script s;
    s.summary = "Check Hyper-V on this computer";
    s.powershell = header() +
        "$module = [bool](Get-Module -ListAvailable -Name Hyper-V)\n"
        "$enabled = $false\n"
        "try {\n"
        "    $enabled = (Get-WindowsOptionalFeature -Online -FeatureName Microsoft-Hyper-V-All).State -eq 'Enabled'\n"
        "} catch {\n"
        "    $enabled = $module\n"
        "}\n"
        "$cs = Get-CimInstance Win32_ComputerSystem\n"
        "$switches = @()\n"
        "$guests = @()\n"
        "if ($module -and $enabled) {\n"
        "    $switches = @(Get-VMSwitch | ForEach-Object { $_.Name })\n"
        "    $guests = @(Get-VM | ForEach-Object { $_.Name })\n"
        "}\n"
        "[pscustomobject]@{ module = $module; enabled = $enabled; cpus = [int]$cs.NumberOfLogicalProcessors;\n"
        "    memory = [uint64]$cs.TotalPhysicalMemory; switches = $switches; guests = $guests } | ConvertTo-Json -Compress -Depth 3\n";
    return s;
}

// ------------------------------------------------------------ host JSON
// A small reader for the one object host_script prints: strings, numbers,
// true/false/null, and arrays of strings (or a lone string where PowerShell
// unrolled a one-item array).
namespace {

struct Reader
{
    const std::string &t;
    std::size_t        i = 0;

    void ws() { while (i < t.size() && std::isspace((unsigned char) t[i])) ++i; }
    bool eat(char c) { ws(); if (i < t.size() && t[i] == c) { ++i; return true; } return false; }

    bool string(std::string &out)
    {
        ws();
        if (i >= t.size() || t[i] != '"') return false;
        ++i;
        out.clear();
        while (i < t.size() && t[i] != '"') {
            char c = t[i++];
            if (c == '\\') {
                if (i >= t.size()) return false;
                char e = t[i++];
                switch (e) {
                case 'n': out += '\n'; break;
                case 't': out += '\t'; break;
                case 'r': out += '\r'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'u': {
                    if (i + 4 > t.size()) return false;
                    unsigned cp = unsigned(std::strtoul(t.substr(i, 4).c_str(), nullptr, 16));
                    i += 4;
                    if (cp >= 0xD800 && cp <= 0xDBFF && i + 6 <= t.size() && t[i] == '\\' && t[i + 1] == 'u') {
                        unsigned lo = unsigned(std::strtoul(t.substr(i + 2, 4).c_str(), nullptr, 16));
                        if (lo >= 0xDC00 && lo <= 0xDFFF) { cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00); i += 6; }
                    }
                    if (cp < 0x80) out += char(cp);
                    else if (cp < 0x800) { out += char(0xC0 | (cp >> 6)); out += char(0x80 | (cp & 0x3F)); }
                    else if (cp < 0x10000) { out += char(0xE0 | (cp >> 12)); out += char(0x80 | ((cp >> 6) & 0x3F)); out += char(0x80 | (cp & 0x3F)); }
                    else { out += char(0xF0 | (cp >> 18)); out += char(0x80 | ((cp >> 12) & 0x3F)); out += char(0x80 | ((cp >> 6) & 0x3F)); out += char(0x80 | (cp & 0x3F)); }
                    break;
                }
                default: out += e; break;
                }
            } else
                out += c;
        }
        if (i >= t.size()) return false;
        ++i;
        return true;
    }

    bool word(const char *w)
    {
        ws();
        const std::string s(w);
        if (t.compare(i, s.size(), s) != 0) return false;
        i += s.size();
        return true;
    }

    bool number(std::uint64_t &out)
    {
        ws();
        std::size_t start = i;
        while (i < t.size() && std::isdigit((unsigned char) t[i])) ++i;
        if (start == i) return false;
        out = std::strtoull(t.substr(start, i - start).c_str(), nullptr, 10);
        if (i < t.size() && (t[i] == '.' || t[i] == 'e' || t[i] == 'E')) return false;
        return true;
    }

    bool strings(std::vector<std::string> &out)
    {
        out.clear();
        ws();
        if (word("null")) return true;
        std::string one;
        if (i < t.size() && t[i] == '"') {
            if (!string(one)) return false;
            out.push_back(one);
            return true;
        }
        if (!eat('[')) return false;
        if (eat(']')) return true;
        do {
            if (!string(one)) return false;
            out.push_back(one);
        } while (eat(','));
        return eat(']');
    }

    bool boolean(bool &out)
    {
        if (word("true")) { out = true; return true; }
        if (word("false")) { out = false; return true; }
        return false;
    }
};

} // namespace

bool parse_host_json(const std::string &json, HostInfo &host)
{
    // The script may print other lines first; the object is the last one.
    std::string line = json;
    while (!line.empty() && std::isspace((unsigned char) line.back())) line.pop_back();
    const auto nl = line.find_last_of('\n');
    if (nl != std::string::npos) line = line.substr(nl + 1);

    Reader r{line};
    HostInfo out;
    bool seen_module = false, seen_enabled = false;
    if (!r.eat('{')) return false;
    if (!r.eat('}')) {
        do {
            std::string key;
            if (!r.string(key) || !r.eat(':')) return false;
            if (key == "module") { if (!r.boolean(out.module_present)) return false; seen_module = true; }
            else if (key == "enabled") { if (!r.boolean(out.feature_enabled)) return false; seen_enabled = true; }
            else if (key == "cpus") { std::uint64_t n = 0; if (!r.number(n)) return false; out.logical_cpus = int(std::min<std::uint64_t>(n, 4096)); }
            else if (key == "memory") { if (!r.number(out.memory)) return false; }
            else if (key == "switches") { if (!r.strings(out.switches)) return false; }
            else if (key == "guests") { if (!r.strings(out.guests)) return false; }
            else return false;
        } while (r.eat(','));
        if (!r.eat('}')) return false;
    }
    r.ws();
    if (r.i != line.size() || !seen_module || !seen_enabled) return false;
    host = out;
    return true;
}

// ------------------------------------------------------------ operations

Script create_script(const GuestRequest &r)
{
    Script s;
    s.summary = "Create guest " + r.name;
    const std::uint64_t memory  = round_memory(r.memory);
    const std::uint64_t minimum = std::min<std::uint64_t>(512 * kMB, memory);
    const bool new_disk = r.existing_disk.empty();

    std::ostringstream ps;
    ps << header();
    ps << "$name = " << ps_quote(r.name) << "\n";
    ps << "$folder = " << ps_quote(r.folder) << "\n";
    ps << "New-Item -ItemType Directory -Force -Path $folder | Out-Null\n";
    if (new_disk) {
        ps << "$disk = Join-Path $folder ($name + '.vhdx')\n";
        ps << "if (Test-Path -LiteralPath $disk) { throw \"A disk already exists at $disk. Choose another name or folder.\" }\n";
    } else {
        ps << "$disk = " << ps_quote(r.existing_disk) << "\n";
        ps << "if (-not (Test-Path -LiteralPath $disk)) { throw \"The disk $disk was not found.\" }\n";
    }
    ps << "$created = $false\n";
    ps << "try {\n";
    ps << "    $vm = New-VM -Name $name -Generation 2 -MemoryStartupBytes " << memory << " -Path $folder";
    if (new_disk)
        ps << " -NewVHDPath $disk -NewVHDSizeBytes " << r.disk_size;
    else
        ps << " -VHDPath $disk";
    if (!r.network_switch.empty())
        ps << " -SwitchName " << ps_quote(r.network_switch);
    ps << "\n";
    ps << "    $created = $true\n";
    ps << "    Set-VMProcessor -VMName $name -Count " << r.cpus << "\n";
    if (r.dynamic_memory)
        ps << "    Set-VMMemory -VMName $name -DynamicMemoryEnabled $true -MinimumBytes " << minimum << " -StartupBytes " << memory
           << " -MaximumBytes " << memory << "\n";
    else
        ps << "    Set-VMMemory -VMName $name -DynamicMemoryEnabled $false\n";
    switch (r.os) {
    case GuestOs::Windows:
        ps << "    Set-VMFirmware -VMName $name -EnableSecureBoot On -SecureBootTemplate MicrosoftWindows\n";
        break;
    case GuestOs::Linux:
        ps << "    Set-VMFirmware -VMName $name -EnableSecureBoot On -SecureBootTemplate MicrosoftUEFICertificateAuthority\n";
        break;
    default:
        ps << "    Set-VMFirmware -VMName $name -EnableSecureBoot Off\n";
        break;
    }
    if (r.tpm) {
        ps << "    Set-VMKeyProtector -VMName $name -NewLocalKeyProtector\n";
        ps << "    Enable-VMTPM -VMName $name\n";
    }
    if (!r.install_media.empty()) {
        ps << "    $dvd = Add-VMDvdDrive -VMName $name -Path " << ps_quote(r.install_media) << " -Passthru\n";
        ps << "    Set-VMFirmware -VMName $name -FirstBootDevice $dvd\n";
    }
    if (r.start_after)
        ps << "    Start-VM -Name $name\n";
    ps << "} catch {\n";
    ps << "    # Leave nothing half made: unregister the guest and remove a disk this script created.\n";
    ps << "    if ($created) { Remove-VM -Name $name -Force -ErrorAction SilentlyContinue }\n";
    if (new_disk)
        ps << "    if (Test-Path -LiteralPath $disk) { Remove-Item -LiteralPath $disk -Force -ErrorAction SilentlyContinue }\n";
    ps << "    throw\n";
    ps << "}\n";
    ps << "Get-VM -Name $name | Select-Object Name, State, Generation | ConvertTo-Json -Compress\n";
    s.powershell = ps.str();
    return s;
}

Script start_script(const std::string &guest)
{
    return {header() + "Start-VM -Name " + ps_quote(guest) + "\n", "Start " + guest};
}

Script stop_script(const std::string &guest, bool shut_down)
{
    if (shut_down)
        return {header() + "Stop-VM -Name " + ps_quote(guest) + " -Force\n", "Shut down " + guest};
    return {header() + "Stop-VM -Name " + ps_quote(guest) + " -TurnOff -Force\n", "Turn off " + guest};
}

Script checkpoint_script(const std::string &guest, const std::string &checkpoint)
{
    return {header() + "Checkpoint-VM -Name " + ps_quote(guest) + " -SnapshotName " + ps_quote(checkpoint) + "\n",
            "Checkpoint " + guest + ": " + checkpoint};
}

Script list_checkpoints_script(const std::string &guest)
{
    return {header() + "@(Get-VMSnapshot -VMName " + ps_quote(guest) +
                " | Sort-Object CreationTime | ForEach-Object { [pscustomobject]@{ name = $_.Name; parent = $_.ParentSnapshotName;"
                " created = $_.CreationTime.ToString('o') } }) | ConvertTo-Json -Compress -Depth 3\n",
            "List checkpoints of " + guest};
}

Script restore_script(const std::string &guest, const std::string &checkpoint, const std::string &safety_checkpoint)
{
    std::string ps = header();
    if (!safety_checkpoint.empty())
        ps += "Checkpoint-VM -Name " + ps_quote(guest) + " -SnapshotName " + ps_quote(safety_checkpoint) + "\n";
    ps += "Restore-VMSnapshot -VMName " + ps_quote(guest) + " -Name " + ps_quote(checkpoint) + " -Confirm:$false\n";
    return {ps, "Restore " + guest + " to " + checkpoint};
}

Script remove_checkpoint_script(const std::string &guest, const std::string &checkpoint)
{
    return {header() + "Remove-VMSnapshot -VMName " + ps_quote(guest) + " -Name " + ps_quote(checkpoint) + " -Confirm:$false\n",
            "Remove checkpoint " + checkpoint + " of " + guest};
}

Script export_script(const std::string &guest, const std::string &folder)
{
    return {header() + "New-Item -ItemType Directory -Force -Path " + ps_quote(folder) + " | Out-Null\n" +
                "Export-VM -Name " + ps_quote(guest) + " -Path " + ps_quote(folder) + "\n",
            "Export " + guest};
}

Script import_script(const std::string &config_path, const std::string &folder)
{
    return {header() + "Import-VM -Path " + ps_quote(config_path) + " -Copy -GenerateNewId -VirtualMachinePath " + ps_quote(folder) +
                " -VhdDestinationPath " + ps_quote(folder) + " | Select-Object Name, Id | ConvertTo-Json -Compress\n",
            "Import a copy of a guest"};
}

std::string runner_body(const Script &s)
{
    std::string ps = "Step " + ps_quote(s.summary) + "\n";
    ps += "$vmOutput = & {\n" + s.powershell + "}\n";
    ps += "$vmLast = @($vmOutput | Where-Object { $_ -is [string] }) | Select-Object -Last 1\n";
    ps += "if ($vmLast -and ($vmLast.StartsWith('{') -or $vmLast.StartsWith('['))) { $Extra = $vmLast | ConvertFrom-Json }\n";
    return ps;
}

Script remove_script(const std::string &guest, const std::string &folder, bool delete_files)
{
    std::string ps = header();
    ps += "$name = " + ps_quote(guest) + "\n";
    ps += "$vm = Get-VM -Name $name\n";
    ps += "if ($vm.State -ne 'Off') { Stop-VM -Name $name -TurnOff -Force }\n";
    if (delete_files) {
        ps += "$disks = @(Get-VMHardDiskDrive -VMName $name | ForEach-Object { $_.Path })\n";
        // The guest's own folder: the one named after it under the folder
        // its files went to. With no folder given, the guest's own path is
        // used only when it is named after the guest, so a shared Hyper-V
        // folder is never removed.
        if (!folder.empty())
            ps += "$own = Join-Path " + ps_quote(folder) + " $name\n";
        else
            ps += "$own = $vm.Path\nif (-not $own -or (Split-Path $own -Leaf) -ne $name) { $own = $null }\n";
    }
    ps += "Remove-VM -Name $name -Force\n";
    if (delete_files) {
        ps += "foreach ($d in $disks) { if (Test-Path -LiteralPath $d) { Remove-Item -LiteralPath $d -Force } }\n";
        ps += "if ($own -and (Test-Path -LiteralPath $own)) { Remove-Item -LiteralPath $own -Recurse -Force }\n";
    }
    return {ps, (delete_files ? "Delete " : "Remove ") + guest};
}

}}} // namespace Slic3r::GUI::VirtualMachines
