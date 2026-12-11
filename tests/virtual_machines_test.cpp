// Standalone assertions for src/slic3r/GUI/VirtualMachines/VmPlan.cpp: the
// checks a new guest goes through, memory rounding, checkpoint names, the
// host report reader, and every operation's PowerShell steps. Compiled and
// run by tests/virtual_machines.test.mjs.
#include "src/slic3r/GUI/VirtualMachines/VmPlan.cpp"

#include <cstdio>

using namespace Slic3r::GUI::VirtualMachines;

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

static HostInfo ready_host()
{
    HostInfo h;
    h.module_present  = true;
    h.feature_enabled = true;
    h.logical_cpus    = 8;
    h.memory          = 16 * kGB;
    h.switches        = {"Default Switch"};
    h.guests          = {"Build box"};
    return h;
}

static GuestRequest good_request()
{
    GuestRequest r;
    r.name           = "Test bench";
    r.folder         = "D:\\Guests";
    r.install_media  = "D:\\Media\\win11.iso";
    r.network_switch = "Default Switch";
    return r;
}

static void test_validation()
{
    const HostInfo h = ready_host();
    CHECK(validate(good_request(), h).ok());
    CHECK(validate(good_request(), h).warnings.empty());

    HostInfo off = h;
    off.feature_enabled = false;
    CHECK(any_has(validate(good_request(), off).errors, "not turned on"));

    auto r = good_request();
    r.name = "";
    CHECK(any_has(validate(r, h).errors, "name"));
    r.name = " padded";
    CHECK(any_has(validate(r, h).errors, "space"));
    r.name = "a/b";
    CHECK(any_has(validate(r, h).errors, "cannot contain"));
    r.name = "BUILD BOX";
    CHECK(any_has(validate(r, h).errors, "already exists"));
    r.name = std::string(101, 'x');
    CHECK(any_has(validate(r, h).errors, "100 characters"));

    r = good_request();
    r.folder = "Guests";
    CHECK(any_has(validate(r, h).errors, "full folder path"));
    r.folder = "\\\\server\\share";
    CHECK(validate(r, h).ok());

    r = good_request();
    r.cpus = 0;
    CHECK(any_has(validate(r, h).errors, "at least one"));
    r.cpus = 9;
    CHECK(any_has(validate(r, h).errors, "8 logical"));

    r = good_request();
    r.memory = 256 * kMB;
    CHECK(any_has(validate(r, h).errors, "512 MB"));
    r.memory = 17 * kGB;
    CHECK(any_has(validate(r, h).errors, "16 GB"));
    r.memory = 15 * kGB;
    CHECK(validate(r, h).ok());
    CHECK(any_has(validate(r, h).warnings, "less than 2 GB"));
    r.memory = 2 * kGB;
    CHECK(any_has(validate(r, h).warnings, "4 GB of memory"));
    r.os = GuestOs::Linux;
    CHECK(!any_has(validate(r, h).warnings, "4 GB of memory"));

    r = good_request();
    r.existing_disk = "D:\\old.vhd";
    CHECK(any_has(validate(r, h).errors, ".vhdx disk"));
    r.existing_disk = "D:\\old.VHDX";
    CHECK(validate(r, h).ok());

    r = good_request();
    r.disk_size = 512 * kMB;
    CHECK(any_has(validate(r, h).errors, "at least 1 GB"));
    r.disk_size = 65 * kTB;
    CHECK(any_has(validate(r, h).errors, "64 TB"));
    r.disk_size = 32 * kGB;
    CHECK(any_has(validate(r, h).warnings, "64 GB"));

    r = good_request();
    r.install_media = "D:\\win.img";
    CHECK(any_has(validate(r, h).errors, ".iso"));
    r.install_media = "";
    CHECK(any_has(validate(r, h).warnings, "nothing to start"));

    r = good_request();
    r.network_switch = "Missing";
    CHECK(any_has(validate(r, h).errors, "no virtual switch"));
    r.network_switch = "default switch";
    CHECK(validate(r, h).ok());

    r = good_request();
    r.tpm = false;
    CHECK(any_has(validate(r, h).warnings, "TPM"));
}

static void test_helpers()
{
    CHECK(round_memory(1) == 2 * kMB);
    CHECK(round_memory(4 * kGB) == 4 * kGB);
    CHECK(round_memory(3 * kMB) == 4 * kMB);
    CHECK(unique_checkpoint_name("Before update", {}) == "Before update");
    CHECK(unique_checkpoint_name("Before update", {"before update"}) == "Before update (2)");
    CHECK(unique_checkpoint_name("Before update", {"Before update", "Before update (2)"}) == "Before update (3)");
    CHECK(ps_quote("it's") == "'it''s'");
    CHECK(std::string(guest_os_name(GuestOs::Linux)) == "Linux");
    CHECK(std::string(provider_name(Provider::HyperV)) == "Hyper-V");
}

static void test_host_json()
{
    HostInfo h;
    CHECK(parse_host_json("WARNING: x\n{\"module\":true,\"enabled\":true,\"cpus\":12,\"memory\":34359738368,"
                          "\"switches\":[\"Default Switch\",\"LAN \\u00e9\"],\"guests\":\"Only one\"}\n", h));
    CHECK(h.module_present && h.feature_enabled);
    CHECK(h.logical_cpus == 12);
    CHECK(h.memory == 32 * kGB);
    CHECK(h.switches.size() == 2 && h.switches[1] == "LAN \xC3\xA9");
    CHECK(h.guests.size() == 1 && h.guests[0] == "Only one");

    HostInfo empty;
    CHECK(parse_host_json("{\"module\":false,\"enabled\":false,\"cpus\":4,\"memory\":8589934592,\"switches\":[],\"guests\":null}", empty));
    CHECK(!empty.module_present && empty.switches.empty() && empty.guests.empty());

    HostInfo untouched = ready_host();
    CHECK(!parse_host_json("{\"module\":true}", untouched));          // enabled missing
    CHECK(!parse_host_json("{\"module\":true,\"enabled\":true,\"x\":1}", untouched)); // unknown key
    CHECK(!parse_host_json("{\"module\":true,\"enabled\":true,\"cpus\":1.5}", untouched));
    CHECK(!parse_host_json("{\"module\":true,\"enabled\":true} trailing", untouched));
    CHECK(!parse_host_json("", untouched));
    CHECK(untouched.guests.size() == 1); // a failed read leaves the old report alone

    CHECK(has(host_script().powershell, "ConvertTo-Json -Compress"));
    CHECK(has(host_script().powershell, "Microsoft-Hyper-V-All"));
}

static void test_scripts()
{
    auto r = good_request();
    r.name = "Dad's bench";
    r.memory = 3 * kGB + 1;
    const Script c = create_script(r);
    CHECK(has(c.powershell, "$ErrorActionPreference = 'Stop'"));
    CHECK(has(c.powershell, "$name = 'Dad''s bench'"));
    CHECK(has(c.powershell, "-Generation 2"));
    CHECK(has(c.powershell, "-MemoryStartupBytes " + std::to_string(round_memory(3 * kGB + 1))));
    CHECK(has(c.powershell, "-NewVHDPath $disk -NewVHDSizeBytes " + std::to_string(64 * kGB)));
    CHECK(has(c.powershell, "-SwitchName 'Default Switch'"));
    CHECK(has(c.powershell, "SecureBootTemplate MicrosoftWindows"));
    CHECK(has(c.powershell, "Enable-VMTPM"));
    CHECK(has(c.powershell, "Add-VMDvdDrive -VMName $name -Path 'D:\\Media\\win11.iso'"));
    CHECK(has(c.powershell, "-FirstBootDevice $dvd"));
    CHECK(has(c.powershell, "Remove-VM -Name $name -Force"));   // rollback
    CHECK(has(c.powershell, "Remove-Item -LiteralPath $disk")); // rollback of the new disk
    CHECK(has(c.powershell, "Test-Path -LiteralPath $disk) { throw"));
    CHECK(!has(c.powershell, "Start-VM"));
    CHECK(c.summary == "Create guest Dad's bench");

    r = good_request();
    r.existing_disk = "D:\\Disks\\keep.vhdx";
    r.os = GuestOs::Linux;
    r.tpm = false;
    r.dynamic_memory = false;
    r.network_switch = "";
    r.start_after = true;
    const Script e = create_script(r);
    CHECK(has(e.powershell, "-VHDPath $disk"));
    CHECK(!has(e.powershell, "-NewVHDPath"));
    CHECK(!has(e.powershell, "Remove-Item -LiteralPath $disk")); // never deletes a disk it did not make
    CHECK(has(e.powershell, "MicrosoftUEFICertificateAuthority"));
    CHECK(!has(e.powershell, "Enable-VMTPM"));
    CHECK(!has(e.powershell, "-SwitchName"));
    CHECK(has(e.powershell, "-DynamicMemoryEnabled $false"));
    CHECK(has(e.powershell, "Start-VM -Name $name"));

    r.os = GuestOs::Other;
    CHECK(has(create_script(r).powershell, "-EnableSecureBoot Off"));

    CHECK(has(stop_script("g", true).powershell, "Stop-VM -Name 'g' -Force"));
    CHECK(!has(stop_script("g", true).powershell, "-TurnOff"));
    CHECK(has(stop_script("g", false).powershell, "-TurnOff"));
    CHECK(has(start_script("g").powershell, "Start-VM -Name 'g'"));
    CHECK(has(checkpoint_script("g", "c'1").powershell, "-SnapshotName 'c''1'"));
    CHECK(has(list_checkpoints_script("g").powershell, "Get-VMSnapshot -VMName 'g'"));

    const Script rs = restore_script("g", "Clean", "Before restoring Clean");
    const auto safety = rs.powershell.find("Checkpoint-VM");
    const auto restore = rs.powershell.find("Restore-VMSnapshot");
    CHECK(safety != std::string::npos && restore != std::string::npos && safety < restore);
    CHECK(!has(restore_script("g", "Clean", "").powershell, "Checkpoint-VM"));

    CHECK(has(remove_checkpoint_script("g", "c").powershell, "Remove-VMSnapshot -VMName 'g' -Name 'c'"));
    CHECK(has(export_script("g", "E:\\Backup").powershell, "Export-VM -Name 'g' -Path 'E:\\Backup'"));
    CHECK(has(import_script("E:\\Backup\\g\\x.vmcx", "D:\\Guests").powershell, "-Copy -GenerateNewId"));

    const Script keep = remove_script("g", "D:\\Guests", false);
    CHECK(has(keep.powershell, "Remove-VM -Name $name -Force"));
    CHECK(!has(keep.powershell, "Remove-Item"));
    const Script wipe = remove_script("g", "D:\\Guests", true);
    const auto list = wipe.powershell.find("Get-VMHardDiskDrive");
    const auto unregister = wipe.powershell.find("Remove-VM");
    CHECK(list != std::string::npos && list < unregister); // disks are read before the guest is gone
    CHECK(has(wipe.powershell, "Remove-Item -LiteralPath $own -Recurse"));
    const Script wipe_here = remove_script("g", "", true);
    CHECK(!has(wipe_here.powershell, "Join-Path"));
    CHECK(has(wipe_here.powershell, "(Split-Path $own -Leaf) -ne $name"));
    CHECK(wipe_here.powershell.find("$own = $vm.Path") < wipe_here.powershell.find("Remove-VM"));

    const std::string body = runner_body(start_script("Dad's"));
    CHECK(body.rfind("Step 'Start Dad''s'", 0) == 0);
    CHECK(has(body, "$vmOutput = & {\n$ErrorActionPreference"));
    CHECK(has(body, "$Extra = $vmLast | ConvertFrom-Json"));
}

int main()
{
    test_validation();
    test_helpers();
    test_host_json();
    test_scripts();
    if (failures) {
        std::printf("%d virtual machine check(s) failed\n", failures);
        return 1;
    }
    std::printf("Virtual machine plans: all checks passed\n");
    return 0;
}
