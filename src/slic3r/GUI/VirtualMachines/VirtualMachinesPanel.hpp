#ifndef slic3r_GUI_VirtualMachines_VirtualMachinesPanel_hpp_
#define slic3r_GUI_VirtualMachines_VirtualMachinesPanel_hpp_

// Local tools > Virtual machines: the Hyper-V guests on this computer and
// what can be done with each one: create a guest (checked before anything is
// made), start, shut down, turn off, take a checkpoint, restore one (with a
// safety checkpoint first), export a copy for recovery, import a copy, and
// remove a guest with or without its files. Create shows its steps as a
// script first; every operation runs with one administrator prompt. The rules live in
// VmPlan; running uses the Virtual disks administrator runner.

#include "VmPlan.hpp"

#include <wx/panel.h>

#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <vector>

class Button;
class Label;
class MD3DataViewListCtrl;

namespace Slic3r { namespace GUI { namespace VirtualMachines {

class VirtualMachinesPanel : public wxPanel
{
public:
    explicit VirtualMachinesPanel(wxWindow *parent);
    ~VirtualMachinesPanel() override;
    static void open();

private:
    struct Checkpoint
    {
        std::string name, parent, created;
    };

    void build();
    void refresh_host_line();
    void refresh_list();
    void refresh_details();
    std::string selected() const;

    void check_host();
    void create_guest();
    void op_start();
    void op_stop(bool shut_down);
    void op_checkpoint();
    void op_restore();
    void op_export();
    void op_import();
    void op_remove();

    // Runs one operation with administrator permission; one at a time.
    // after receives true and what the script reported back when it finished.
    void run(const Script &script, const std::string &guest, std::function<void(bool, const std::string &)> after = {});
    void set_running(bool running, const wxString &what = wxString());

    HostInfo                m_host;
    bool                    m_host_known = false;
    std::vector<Checkpoint> m_checkpoints; // of the selected guest, when read
    std::string             m_checkpoints_of;
    std::string             m_selected;
    bool                    m_windows = false;
    bool                    m_running = false;
    std::shared_ptr<std::atomic<bool>> m_cancel;
    std::shared_ptr<bool>              m_alive;

    Label                 *m_host_label   = nullptr;
    MD3DataViewListCtrl   *m_list         = nullptr;
    Label                 *m_title        = nullptr;
    Label                 *m_state        = nullptr;
    Label                 *m_facts        = nullptr;
    std::vector<Button *>  m_actions;
    Button                *m_create       = nullptr;
    wxWindow              *m_running_bar  = nullptr;
    Label                 *m_running_what = nullptr;
    Label                 *m_running_step = nullptr;
    Button                *m_cancel_button = nullptr;
};

}}} // namespace Slic3r::GUI::VirtualMachines

#endif // slic3r_GUI_VirtualMachines_VirtualMachinesPanel_hpp_
