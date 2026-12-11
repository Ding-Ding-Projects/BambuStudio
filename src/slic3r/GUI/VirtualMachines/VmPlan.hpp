#ifndef slic3r_GUI_VirtualMachines_VmPlan_hpp_
#define slic3r_GUI_VirtualMachines_VmPlan_hpp_

// What a virtual machine operation will do, without doing it: the checks a
// new guest goes through before anything is created, and every operation as
// a PowerShell script for the Hyper-V module (create a guest, start, shut
// down, checkpoints, restore, export and import for recovery). The app runs a
// script once, with administrator permission, and Copy as PowerShell hands
// out the same steps. Nothing here starts a process or touches the disk.
// No wxWidgets; tested by tests/virtual_machines_test.cpp.

#include <cstdint>
#include <string>
#include <vector>

namespace Slic3r { namespace GUI { namespace VirtualMachines {

constexpr std::uint64_t kMB = 1024ull * 1024;
constexpr std::uint64_t kGB = 1024ull * kMB;
constexpr std::uint64_t kTB = 1024ull * kGB;

enum class Provider { HyperV };
const char *provider_name(Provider provider); // "Hyper-V"

enum class GuestOs { Windows, Linux, Other };
const char *guest_os_name(GuestOs os); // "Windows", "Linux", "Other"

// What the host reported (from host_script). Zero means not known.
struct HostInfo
{
    bool                     module_present   = false; // the Hyper-V PowerShell module
    bool                     feature_enabled  = false; // the Hyper-V Windows feature
    int                      logical_cpus     = 0;
    std::uint64_t            memory           = 0;
    std::vector<std::string> switches;                  // virtual switch names
    std::vector<std::string> guests;                    // existing guest names
};

struct GuestRequest
{
    std::string   name;
    std::string   folder;                 // where the guest's files go, UTF-8, absolute
    GuestOs       os             = GuestOs::Windows;
    int           cpus           = 2;
    std::uint64_t memory         = 4 * kGB; // startup memory
    bool          dynamic_memory = true;
    std::uint64_t disk_size      = 64 * kGB; // for a new disk
    std::string   existing_disk;           // a .vhdx or .vhd to use instead of a new disk
    std::string   install_media;           // an .iso to boot from first, optional
    std::string   network_switch;          // empty: no network
    bool          tpm            = true;   // Windows 11 needs one
    bool          start_after    = false;
};

struct Validation
{
    std::vector<std::string> errors;   // the guest cannot be created until each is fixed
    std::vector<std::string> warnings; // it can, but the person should know
    bool ok() const { return errors.empty(); }
};

Validation validate(const GuestRequest &r, const HostInfo &host);

// Hyper-V wants startup memory in whole 2 MB steps; rounds up.
std::uint64_t round_memory(std::uint64_t bytes);
// "Before update", "Before update (2)", ... not in taken (any case).
std::string unique_checkpoint_name(const std::string &base, const std::vector<std::string> &taken);

struct Script
{
    std::string powershell;
    std::string summary; // one line for the history
};

std::string ps_quote(const std::string &text); // 'it''s'

// Reports HostInfo as one JSON object on the last line.
Script host_script();
bool   parse_host_json(const std::string &json, HostInfo &host);

Script create_script(const GuestRequest &r);
Script start_script(const std::string &guest);
// shut_down: asks the guest to shut down; otherwise turns it off at once.
Script stop_script(const std::string &guest, bool shut_down);
Script checkpoint_script(const std::string &guest, const std::string &checkpoint);
Script list_checkpoints_script(const std::string &guest);
// safety_checkpoint: a checkpoint of the current state is taken first, so the
// restore can itself be undone.
Script restore_script(const std::string &guest, const std::string &checkpoint, const std::string &safety_checkpoint);
Script remove_checkpoint_script(const std::string &guest, const std::string &checkpoint);
Script export_script(const std::string &guest, const std::string &folder);
// Imports an exported guest as a copy with a new identity, so the original
// can stay registered.
Script import_script(const std::string &config_path, const std::string &folder);
// The steps as the app's administrator runner takes them: the runner shows
// the summary as the first step, and the last JSON line the steps print
// becomes what the run reports back.
std::string runner_body(const Script &s);

// Unregisters the guest. Its disks and files stay unless delete_files.
Script remove_script(const std::string &guest, const std::string &folder, bool delete_files);

}}} // namespace Slic3r::GUI::VirtualMachines

#endif // slic3r_GUI_VirtualMachines_VmPlan_hpp_
