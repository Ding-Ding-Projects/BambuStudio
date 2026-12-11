#include "VirtualMachinesPanel.hpp"

#include "../FeatureFinder/LocalToolsActivity.hpp"
#include "../GUI.hpp"
#include "../GUI_App.hpp"
#include "../GUI_Utils.hpp"
#include "../I18N.hpp"
#include "../MainFrame.hpp"
#include "../MsgDialog.hpp"
#include "../VirtualDisks/DiskSystem.hpp"
#include "../Widgets/Button.hpp"
#include "../Widgets/CheckBox.hpp"
#include "../Widgets/ComboBox.hpp"
#include "../Widgets/Label.hpp"
#include "../Widgets/MD3DataView.hpp"
#include "../Widgets/MD3DialogChrome.hpp"
#include "../Widgets/MD3ScrolledWindow.hpp"
#include "../Widgets/MD3Tokens.hpp"
#include "../Widgets/StateColor.hpp"
#include "../Widgets/TextArea.hpp"
#include "../Widgets/TextInput.hpp"

#include "libslic3r/Utils.hpp"

#include <nlohmann/json.hpp>

#include <wx/clipbrd.h>
#include <wx/dirdlg.h>
#include <wx/filedlg.h>
#include <wx/sizer.h>
#include <wx/wrapsizer.h>

#include <filesystem>
#include <sstream>
#include <thread>

namespace Slic3r { namespace GUI { namespace VirtualMachines {

namespace fs = std::filesystem;

namespace {

enum : std::uint32_t {
    GlyphAdd        = 0xE145,
    GlyphRefresh    = 0xE5D5,
    GlyphPlay       = 0xE037,
    GlyphStop       = 0xE047,
    GlyphPower      = 0xE8AC,
    GlyphCheckpoint = 0xE866,
    GlyphRestore    = 0xE8BA,
    GlyphExport     = 0xE2C6,
    GlyphImport     = 0xE2C4,
    GlyphRemove     = 0xE872,
    GlyphCopy       = 0xE14D,
    GlyphFolder     = 0xE2C8,
    GlyphCancel     = 0xE5C9,
};

wxColour role(MD3::Role r) { return StateColor::semantic(r); }
wxString u8(const std::string &s) { return wxString::FromUTF8(s); }

Button *button(wxWindow *parent, const wxString &text, std::uint32_t glyph, Button::Variant variant = Button::Variant::Outlined)
{
    auto *b = new Button(parent, text);
    b->SetVariant(variant);
    b->SetButtonSize(Button::Size::Small);
    if (glyph) b->SetGlyph(glyph);
    return b;
}

Label *text(wxWindow *parent, const wxFont &font, const wxString &t, bool muted = false)
{
    auto *l = new Label(parent, font, t);
    l->SetForegroundColour(role(muted ? MD3::Role::OnSurfaceVariant : MD3::Role::OnSurface));
    return l;
}

std::string size_text(std::uint64_t bytes)
{
    std::ostringstream out;
    if (bytes >= kGB)
        out << (bytes + kGB / 2) / kGB << " GB";
    else
        out << bytes / kMB << " MB";
    return out.str();
}

std::uint64_t gigabytes(const wxString &number)
{
    double v = 0;
    if (!number.ToCDouble(&v) || v <= 0) return 0;
    return std::uint64_t(v * 1024.0 + 0.5) * kMB;
}

VirtualDisks::Script for_runner(const Script &s)
{
    VirtualDisks::Script out;
    out.powershell = runner_body(s);
    out.summary    = s.summary;
    return out;
}

// A dialog with the kit caption and a body sizer under it.
class Dialog : public DPIDialog
{
public:
    Dialog(wxWindow *parent, const wxString &title) : DPIDialog(parent, wxID_ANY, title, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE | wxRESIZE_BORDER)
    {
        SetBackgroundColour(role(MD3::Role::Surface));
        root = new wxBoxSizer(wxVERTICAL);
        root->Add(new MD3DialogCaption(this, title), 0, wxEXPAND);
        body = new wxBoxSizer(wxVERTICAL);
        root->Add(body, 1, wxEXPAND | wxALL, FromDIP(18));
        SetSizer(root);
    }
    void finish(const wxString &ok_label, bool ok_enabled = true)
    {
        auto *row = new wxBoxSizer(wxHORIZONTAL);
        row->AddStretchSpacer(1);
        auto *cancel = button(this, _L("Cancel"), 0);
        cancel->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { EndModal(wxID_CANCEL); });
        ok = button(this, ok_label, 0, Button::Variant::Filled);
        ok->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { EndModal(wxID_OK); });
        ok->Enable(ok_enabled);
        row->Add(cancel, 0, wxRIGHT, FromDIP(8));
        row->Add(ok, 0);
        root->Add(row, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(18));
        Fit();
        MD3DialogCaption::FinishChrome(this);
        CenterOnParent();
        wxGetApp().UpdateDlgDarkUI(this);
    }
    wxBoxSizer *root = nullptr, *body = nullptr;
    Button     *ok   = nullptr;

protected:
    void on_dpi_changed(const wxRect &) override { Layout(); }
};

ComboBox *choice(wxWindow *parent, const std::vector<wxString> &items, int selected, int width)
{
    auto *c = new ComboBox(parent, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(width, -1), 0, nullptr, wxCB_READONLY);
    for (const wxString &i : items) c->Append(i);
    c->SetSelection(selected);
    return c;
}

// A path field with a Browse button beside it.
TextInput *path_row(wxWindow *parent, wxFlexGridSizer *grid, const wxString &label, const wxString &value, std::function<wxString()> browse,
                    std::function<void()> changed)
{
    grid->Add(text(parent, Label::Body_13, label), 0, wxALIGN_CENTER_VERTICAL);
    auto *row   = new wxBoxSizer(wxHORIZONTAL);
    auto *field = new TextInput(parent, value, wxEmptyString, wxEmptyString, wxDefaultPosition, wxSize(parent->FromDIP(380), -1));
    auto *pick  = button(parent, _L("Browse..."), GlyphFolder);
    pick->Bind(wxEVT_BUTTON, [field, browse, changed](wxCommandEvent &) {
        const wxString chosen = browse();
        if (!chosen.IsEmpty()) {
            field->GetTextCtrl()->SetValue(chosen);
            changed();
        }
    });
    field->GetTextCtrl()->Bind(wxEVT_TEXT, [changed](wxCommandEvent &) { changed(); });
    row->Add(field, 1, wxRIGHT, parent->FromDIP(8));
    row->Add(pick, 0);
    grid->Add(row, 1, wxEXPAND);
    return field;
}

// New guest: every choice checked as it is made, with the steps beside it.
class GuestDialog : public Dialog
{
public:
    GuestDialog(wxWindow *parent, const HostInfo &host) : Dialog(parent, _L("Create a virtual machine")), m_host(host)
    {
        const int w    = FromDIP(150);
        auto     *lead = text(this, Label::Body_13,
                              _L("Checks everything before a guest is made. If a step fails, the guest and any disk made for it are removed again. Windows asks for administrator permission once."),
                              true);
        lead->Wrap(FromDIP(640));
        body->Add(lead, 0, wxBOTTOM, FromDIP(12));
        auto *grid = new wxFlexGridSizer(2, FromDIP(8), FromDIP(12));
        grid->AddGrowableCol(1, 1);
        const auto row = [&](const wxString &label, wxWindow *control) {
            grid->Add(text(this, Label::Body_13, label), 0, wxALIGN_CENTER_VERTICAL);
            grid->Add(control, 1, wxEXPAND);
        };
        const auto changed = [this]() { update(); };

        m_name = new TextInput(this, _L("New guest"), wxEmptyString, wxEmptyString, wxDefaultPosition, wxSize(w * 2, -1));
        row(_L("Name"), m_name);
        m_os = choice(this, {"Windows", "Linux", _L("Other")}, 0, w);
        row(_L("System"), m_os);
        m_cpus = new TextInput(this, "2", wxEmptyString, wxEmptyString, wxDefaultPosition, wxSize(w, -1));
        row(_L("Processors"), m_cpus);
        m_memory = new TextInput(this, "4", wxEmptyString, wxEmptyString, wxDefaultPosition, wxSize(w, -1));
        row(_L("Memory (GB)"), m_memory);
        m_dynamic = new ::CheckBox(this);
        m_dynamic->SetValue(true);
        row(_L("Give memory back when idle"), m_dynamic);
        m_folder = path_row(this, grid, _L("Folder for its files"), "C:\\Hyper-V",
                            [this]() {
                                wxDirDialog d(this, _L("Folder for the guest's files"), m_folder->GetTextCtrl()->GetValue(), wxDD_DEFAULT_STYLE);
                                return d.ShowModal() == wxID_OK ? d.GetPath() : wxString();
                            },
                            changed);
        m_disk_size = new TextInput(this, "64", wxEmptyString, wxEmptyString, wxDefaultPosition, wxSize(w, -1));
        row(_L("New disk size (GB)"), m_disk_size);
        m_existing = path_row(this, grid, _L("Or an existing disk"), wxEmptyString,
                              [this]() {
                                  wxFileDialog d(this, _L("Disk to start from"), wxString(), wxString(), "VHDX (*.vhdx)|*.vhdx", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
                                  return d.ShowModal() == wxID_OK ? d.GetPath() : wxString();
                              },
                              changed);
        m_iso = path_row(this, grid, _L("Install media (.iso)"), wxEmptyString,
                         [this]() {
                             wxFileDialog d(this, _L("Install media"), wxString(), wxString(), "ISO (*.iso)|*.iso", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
                             return d.ShowModal() == wxID_OK ? d.GetPath() : wxString();
                         },
                         changed);
        std::vector<wxString> switches = {_L("No network")};
        for (const std::string &s : m_host.switches) switches.push_back(u8(s));
        m_switch = choice(this, switches, m_host.switches.empty() ? 0 : 1, w * 2);
        row(_L("Network"), m_switch);
        m_tpm = new ::CheckBox(this);
        m_tpm->SetValue(true);
        row(_L("TPM (Windows 11 needs one)"), m_tpm);
        m_start = new ::CheckBox(this);
        m_start->SetValue(false);
        row(_L("Start when made"), m_start);
        body->Add(grid, 0, wxEXPAND);

        m_checks = text(this, Label::Body_12, wxString(), true);
        body->Add(m_checks, 0, wxEXPAND | wxTOP, FromDIP(12));
        auto *steps_row = new wxBoxSizer(wxHORIZONTAL);
        steps_row->Add(text(this, Label::Head_14, _L("Same steps as a script")), 1, wxALIGN_CENTER_VERTICAL);
        auto *copy = button(this, _L("Copy"), GlyphCopy);
        copy->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
            if (wxTheClipboard->Open()) {
                wxTheClipboard->SetData(new wxTextDataObject(m_script->GetValue()));
                wxTheClipboard->Close();
            }
        });
        steps_row->Add(copy, 0);
        body->Add(steps_row, 0, wxEXPAND | wxTOP, FromDIP(12));
        m_script = new TextArea(this, wxEmptyString, wxSize(FromDIP(640), FromDIP(150)), wxTE_READONLY | wxTE_DONTWRAP);
        m_script->SetMonospace(true);
        body->Add(m_script, 1, wxEXPAND | wxTOP, FromDIP(6));

        for (ComboBox *c : {m_os, m_switch})
            c->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &) { update(); });
        for (TextInput *t : {m_name, m_cpus, m_memory, m_disk_size})
            t->GetTextCtrl()->Bind(wxEVT_TEXT, [this](wxCommandEvent &) { update(); });
        for (::CheckBox *c : {m_dynamic, m_tpm, m_start})
            c->Bind(wxEVT_TOGGLEBUTTON, [this](wxCommandEvent &e) {
                update();
                e.Skip();
            });
        finish(_L("Create"), false);
        update();
    }

    GuestRequest request() const
    {
        GuestRequest r;
        r.name   = into_u8(m_name->GetTextCtrl()->GetValue());
        r.folder = into_u8(m_folder->GetTextCtrl()->GetValue());
        const int os = m_os->GetSelection();
        r.os     = os == 1 ? GuestOs::Linux : os == 2 ? GuestOs::Other : GuestOs::Windows;
        long cpus = 0;
        r.cpus   = m_cpus->GetTextCtrl()->GetValue().ToLong(&cpus) ? int(cpus) : 0;
        r.memory = gigabytes(m_memory->GetTextCtrl()->GetValue());
        r.dynamic_memory = m_dynamic->GetValue();
        r.disk_size      = gigabytes(m_disk_size->GetTextCtrl()->GetValue());
        r.existing_disk  = into_u8(m_existing->GetTextCtrl()->GetValue());
        r.install_media  = into_u8(m_iso->GetTextCtrl()->GetValue());
        r.network_switch = m_switch->GetSelection() > 0 ? into_u8(m_switch->GetStringSelection()) : std::string();
        r.tpm            = m_tpm->GetValue();
        r.start_after    = m_start->GetValue();
        return r;
    }

private:
    void update()
    {
        const GuestRequest r = request();
        const Validation   v = validate(r, m_host);
        wxString           lines;
        for (const std::string &e : v.errors) lines << wxUniChar(0x2716) << " " << u8(e) << "\n";
        for (const std::string &n : v.warnings) lines << wxUniChar(0x2139) << " " << u8(n) << "\n";
        m_checks->SetLabel(lines.Trim());
        m_checks->SetForegroundColour(v.ok() ? role(MD3::Role::OnSurfaceVariant) : role(MD3::Role::Error));
        m_checks->Wrap(FromDIP(640));
        m_script->SetValue(u8(create_script(r).powershell));
        if (ok) ok->Enable(v.ok());
        Layout();
    }

    HostInfo    m_host;
    TextInput  *m_name = nullptr, *m_cpus = nullptr, *m_memory = nullptr, *m_folder = nullptr, *m_disk_size = nullptr, *m_existing = nullptr,
               *m_iso = nullptr;
    ComboBox   *m_os = nullptr, *m_switch = nullptr;
    ::CheckBox *m_dynamic = nullptr, *m_tpm = nullptr, *m_start = nullptr;
    Label      *m_checks = nullptr;
    TextArea   *m_script = nullptr;
};

const char *activity_words(const std::string &summary)
{
    static const std::pair<const char *, const char *> words[] = {
        {"Remove checkpoint ", L("Removed a checkpoint")}, {"Create guest ", L("Created a guest")},  {"Start ", L("Started")},         {"Shut down ", L("Shut down")},
        {"Turn off ", L("Turned off")},          {"Checkpoint ", L("Took a checkpoint")}, {"Restore ", L("Restored a checkpoint")},
        {"Export ", L("Exported a copy")},       {"Import ", L("Imported a copy")}, {"Remove ", L("Removed a guest")},
        {"Delete ", L("Deleted a guest and its files")},
    };
    for (const auto &[prefix, words_for] : words)
        if (summary.rfind(prefix, 0) == 0) return words_for;
    return L("Changed");
}

} // namespace

// ---------------------------------------------------------------- the panel

void VirtualMachinesPanel::open()
{
    if (MainFrame *frame = wxGetApp().mainframe)
        frame->open_service("virtual-machines", _L("Virtual machines"), [](wxWindow *parent) { return new VirtualMachinesPanel(parent); });
}

VirtualMachinesPanel::VirtualMachinesPanel(wxWindow *parent)
    : wxPanel(parent, wxID_ANY), m_cancel(std::make_shared<std::atomic<bool>>(false)), m_alive(std::make_shared<bool>(true))
{
    SetName("virtual-machines");
    SetBackgroundColour(role(MD3::Role::Surface));
    m_windows = VirtualDisks::find_routes().windows;
    build();
    refresh_host_line();
    refresh_list();
}

VirtualMachinesPanel::~VirtualMachinesPanel()
{
    *m_alive = false;
    m_cancel->store(true);
}

void VirtualMachinesPanel::build()
{
    const int pad  = FromDIP(MD3::Metrics::active().padding);
    auto     *root = new wxBoxSizer(wxVERTICAL);

    auto *head   = new wxBoxSizer(wxHORIZONTAL);
    auto *titles = new wxBoxSizer(wxVERTICAL);
    titles->Add(text(this, Label::Head_20, _L("Virtual machines")), 0);
    auto *sub = text(this, Label::Body_13,
                     _L("Hyper-V guests on this computer: create, start, checkpoints, restore, export and import. Windows asks for administrator permission for each step."), true);
    sub->Wrap(FromDIP(620));
    titles->Add(sub, 0, wxTOP, FromDIP(2));
    head->Add(titles, 1, wxALIGN_CENTER_VERTICAL);
    auto *check = button(this, _L("Check this computer"), GlyphRefresh, Button::Variant::Text);
    check->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { check_host(); });
    check->Enable(m_windows);
    head->Add(check, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(6));
    auto *import = button(this, _L("Import a copy..."), GlyphImport);
    import->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { op_import(); });
    import->Enable(m_windows);
    head->Add(import, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(6));
    m_create = button(this, _L("Create..."), GlyphAdd, Button::Variant::Filled);
    m_create->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { create_guest(); });
    head->Add(m_create, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(6));
    root->Add(head, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, pad);

    m_host_label = text(this, Label::Body_12, wxString(), true);
    root->Add(m_host_label, 0, wxLEFT | wxRIGHT | wxTOP, pad);

    auto *body = new wxBoxSizer(wxHORIZONTAL);
    m_list     = new MD3DataViewListCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxDV_ROW_LINES | wxDV_SINGLE);
    m_list->SetName(_L("Virtual machines"));
    m_list->AppendTextColumn(_L("Name"), wxDATAVIEW_CELL_INERT, FromDIP(260), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_list->Bind(wxEVT_DATAVIEW_SELECTION_CHANGED, [this](wxDataViewEvent &) {
        const int row = m_list->GetSelectedRow();
        m_selected    = row >= 0 && row < int(m_host.guests.size()) ? m_host.guests[std::size_t(row)] : std::string();
        refresh_details();
    });
    body->Add(m_list, 2, wxEXPAND | wxRIGHT, pad);

    auto *pane = new MD3ScrolledWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL | wxBORDER_NONE);
    pane->SetBackgroundColour(GetBackgroundColour());
    pane->SetScrollRate(0, FromDIP(12));
    auto *details = new wxBoxSizer(wxVERTICAL);
    m_title = text(pane, Label::Head_16, _L("Choose a guest"));
    details->Add(m_title, 0);
    m_state = new Label(pane, Label::Body_13, wxString(), LB_AUTO_WRAP | wxST_NO_AUTORESIZE);
    m_state->SetMinSize(wxSize(0, -1));
    m_state->SetForegroundColour(role(MD3::Role::OnSurfaceVariant));
    details->Add(m_state, 0, wxEXPAND | wxTOP, FromDIP(2));
    m_facts = text(pane, Label::Mono_12, wxString());
    details->Add(m_facts, 0, wxTOP, FromDIP(8));
    auto *ops = new wxWrapSizer(wxHORIZONTAL);
    const auto op = [&](const wxString &label, std::uint32_t glyph, std::function<void()> fn) {
        auto *b = button(pane, label, glyph);
        b->Bind(wxEVT_BUTTON, [fn](wxCommandEvent &) { fn(); });
        m_actions.push_back(b);
        ops->Add(b, 0, wxRIGHT | wxBOTTOM, FromDIP(6));
    };
    op(_L("Start"), GlyphPlay, [this]() { op_start(); });
    op(_L("Shut down"), GlyphPower, [this]() { op_stop(true); });
    op(_L("Turn off"), GlyphStop, [this]() { op_stop(false); });
    op(_L("Checkpoint..."), GlyphCheckpoint, [this]() { op_checkpoint(); });
    op(_L("Restore a checkpoint..."), GlyphRestore, [this]() { op_restore(); });
    op(_L("Export a copy..."), GlyphExport, [this]() { op_export(); });
    op(_L("Remove..."), GlyphRemove, [this]() { op_remove(); });
    details->Add(ops, 0, wxEXPAND | wxTOP, FromDIP(12));
    pane->SetSizer(details);
    body->Add(pane, 3, wxEXPAND);
    root->Add(body, 1, wxEXPAND | wxALL, pad);

    m_running_bar = new wxPanel(this);
    m_running_bar->SetBackgroundColour(role(MD3::Role::SecondaryContainer));
    auto *bar      = new wxBoxSizer(wxHORIZONTAL);
    m_running_what = new Label(m_running_bar, Label::Head_14, wxString());
    m_running_step = new Label(m_running_bar, Label::Body_13, wxString());
    m_cancel_button = button(m_running_bar, _L("Cancel"), GlyphCancel);
    m_cancel_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
        m_cancel->store(true);
        m_running_step->SetLabel(_L("Stopping at the next step..."));
    });
    bar->Add(m_running_what, 0, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(10));
    bar->Add(m_running_step, 1, wxALIGN_CENTER_VERTICAL | wxTOP | wxBOTTOM, FromDIP(10));
    bar->Add(m_cancel_button, 0, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(8));
    m_running_bar->SetSizer(bar);
    m_running_bar->Hide();
    root->Add(m_running_bar, 0, wxEXPAND);
    SetSizer(root);
}

void VirtualMachinesPanel::refresh_host_line()
{
    wxString line;
    if (!m_windows)
        line = _L("Virtual machines need Windows with Hyper-V.");
    else if (!m_host_known)
        line = _L("Check this computer to see whether Hyper-V is on and which guests it has. Windows asks for administrator permission.");
    else if (!m_host.module_present || !m_host.feature_enabled)
        line = _L("Hyper-V is not turned on. Turn on Hyper-V in Windows Features, restart, then check again.");
    else
        line = wxString::Format(_L("Hyper-V is on. %d logical processors, %s of memory, %d virtual switches."), m_host.logical_cpus,
                                u8(size_text(m_host.memory)), int(m_host.switches.size()));
    m_host_label->SetLabel(line);
    m_host_label->Wrap(FromDIP(900));
    m_create->Enable(m_windows && m_host_known && m_host.module_present && m_host.feature_enabled && !m_running);
}

void VirtualMachinesPanel::refresh_list()
{
    m_list->DeleteAllItems();
    int select_row = -1;
    for (const std::string &g : m_host.guests) {
        wxVector<wxVariant> cells;
        cells.push_back(u8(g));
        m_list->AppendItem(cells);
        if (g == m_selected) select_row = int(m_list->GetItemCount()) - 1;
    }
    if (select_row >= 0)
        m_list->SelectRow(unsigned(select_row));
    else
        m_selected.clear();
    refresh_details();
    Layout();
}

std::string VirtualMachinesPanel::selected() const { return m_selected; }

void VirtualMachinesPanel::refresh_details()
{
    for (Button *b : m_actions) b->Enable(false);
    if (m_selected.empty()) {
        m_title->SetLabel(m_host.guests.empty() ? _L("No guests yet") : _L("Choose a guest"));
        m_state->SetLabel(m_host_known ? _L("Create a guest or import a copy.") : wxString());
        m_facts->SetLabel(wxString());
        Layout();
        return;
    }
    m_title->SetLabel(u8(m_selected));
    if (m_checkpoints_of == m_selected) {
        std::ostringstream f;
        if (m_checkpoints.empty())
            f << "No checkpoints";
        for (const Checkpoint &c : m_checkpoints) f << c.name << (c.created.empty() ? "" : "   " + c.created.substr(0, 16)) << "\n";
        m_facts->SetLabel(u8(f.str()));
        m_state->SetLabel(wxString::Format(_L("%d checkpoints"), int(m_checkpoints.size())));
    } else {
        m_facts->SetLabel(wxString());
        m_state->SetLabel(_L("Restore a checkpoint reads this guest's checkpoints first."));
    }
    const bool can = m_windows && !m_running;
    for (Button *b : m_actions) b->Enable(can);
    Layout();
}

void VirtualMachinesPanel::set_running(bool running, const wxString &what)
{
    m_running = running;
    m_running_what->SetLabel(what);
    if (running) m_running_step->SetLabel(_L("Waiting for administrator permission..."));
    m_cancel_button->Enable(running);
    m_running_bar->Show(running);
    refresh_host_line();
    refresh_details();
    Layout();
}

void VirtualMachinesPanel::run(const Script &script, const std::string &guest, std::function<void(bool, const std::string &)> after)
{
    if (m_running || !m_windows) return;
    m_cancel->store(false);
    set_running(true, u8(script.summary));
    std::shared_ptr<bool>              alive  = m_alive;
    std::shared_ptr<std::atomic<bool>> cancel = m_cancel;
    const std::string                  work   = (fs::u8path(data_dir()) / "virtual-machines").u8string();
    void                              *owner  = wxGetApp().mainframe ? wxGetApp().mainframe->GetHandle() : nullptr;
    const VirtualDisks::Script         runner = for_runner(script);
    std::thread([this, runner, guest, after, alive, cancel, work, owner]() {
        const VirtualDisks::RunOutcome outcome = VirtualDisks::run_elevated(
            runner, work,
            [this, alive](const std::string &line) {
                wxTheApp->CallAfter([this, alive, line]() {
                    if (*alive) m_running_step->SetLabel(u8(line));
                });
            },
            cancel.get(), owner);
        wxTheApp->CallAfter([this, alive, outcome, runner, guest, after]() {
            if (!*alive) return;
            using Status       = VirtualDisks::RunOutcome::Status;
            const bool done    = outcome.status == Status::Done;
            std::string result = done ? "Done" : (outcome.status == Status::Cancelled || outcome.status == Status::PermissionCancelled) ? "Incomplete" : "Failed";
            // Reading the host or a guest's checkpoints changes nothing, so
            // only operations go in the activity list.
            if (runner.summary.rfind("Check ", 0) != 0 && runner.summary.rfind("List ", 0) != 0)
                LocalTools::record_activity("virtual-machine-manager", activity_words(runner.summary), guest, result);
            set_running(false);
            if (outcome.status == Status::Failed || outcome.status == Status::Unavailable)
                MessageDialog(this, wxString::Format(_L("%s did not finish: %s"), u8(runner.summary), u8(outcome.message)), _L("Virtual machines"),
                              wxOK | wxICON_WARNING)
                    .ShowModal();
            else if (outcome.status == Status::PermissionCancelled)
                m_state->SetLabel(_L("Permission cancelled: nothing changed."));
            if (after) after(done, outcome.extra_json);
        });
    }).detach();
}

void VirtualMachinesPanel::check_host()
{
    run(host_script(), std::string(), [this](bool done, const std::string &json) {
        if (!done) return;
        HostInfo host;
        if (!parse_host_json(json, host)) {
            m_host_label->SetLabel(_L("The check finished but its report could not be read. Try again."));
            return;
        }
        m_host       = host;
        m_host_known = true;
        refresh_host_line();
        refresh_list();
    });
}

void VirtualMachinesPanel::create_guest()
{
    GuestDialog dialog(this, m_host);
    if (dialog.ShowModal() != wxID_OK) return;
    const GuestRequest r = dialog.request();
    if (!validate(r, m_host).ok()) return;
    run(create_script(r), r.name, [this, name = r.name](bool done, const std::string &) {
        if (!done) return;
        m_selected = name;
        check_host();
    });
}

void VirtualMachinesPanel::op_start()
{
    if (!m_selected.empty()) run(start_script(m_selected), m_selected);
}

void VirtualMachinesPanel::op_stop(bool shut_down)
{
    if (m_selected.empty()) return;
    if (!shut_down) {
        MessageDialog ask(this,
                          wxString::Format(_L("Turn off %s at once? This is like pulling the power cord: anything not saved inside the guest is lost."),
                                           u8(m_selected)),
                          _L("Turn off"), wxYES_NO | wxNO_DEFAULT | wxICON_WARNING);
        if (ask.ShowModal() != wxID_YES) return;
    }
    run(stop_script(m_selected, shut_down), m_selected);
}

void VirtualMachinesPanel::op_checkpoint()
{
    if (m_selected.empty()) return;
    std::vector<std::string> taken;
    if (m_checkpoints_of == m_selected)
        for (const Checkpoint &c : m_checkpoints) taken.push_back(c.name);
    Dialog d(this, _L("Take a checkpoint"));
    auto  *lead = text(&d, Label::Body_13, _L("A checkpoint keeps the guest as it is now, so you can come back to this moment later."), true);
    lead->Wrap(FromDIP(480));
    d.body->Add(lead, 0, wxBOTTOM, FromDIP(10));
    auto *name = new TextInput(&d, u8(unique_checkpoint_name("Checkpoint", taken)), wxEmptyString, wxEmptyString, wxDefaultPosition, wxSize(FromDIP(320), -1));
    d.body->Add(name, 0, wxEXPAND);
    d.finish(_L("Take it"));
    if (d.ShowModal() != wxID_OK) return;
    const std::string chosen = into_u8(name->GetTextCtrl()->GetValue());
    if (chosen.empty()) return;
    run(checkpoint_script(m_selected, chosen), m_selected, [this](bool, const std::string &) { m_checkpoints_of.clear(); refresh_details(); });
}

void VirtualMachinesPanel::op_restore()
{
    if (m_selected.empty()) return;
    const std::string guest = m_selected;
    run(list_checkpoints_script(guest), guest, [this, guest](bool done, const std::string &json) {
        if (!done) return;
        m_checkpoints.clear();
        const nlohmann::json list = nlohmann::json::parse(json.empty() ? std::string("[]") : json, nullptr, false);
        const auto add = [this](const nlohmann::json &c) {
            if (!c.is_object()) return;
            Checkpoint cp;
            cp.name    = c.value("name", std::string());
            cp.parent  = c.contains("parent") && c["parent"].is_string() ? c["parent"].get<std::string>() : std::string();
            cp.created = c.contains("created") && c["created"].is_string() ? c["created"].get<std::string>() : std::string();
            if (!cp.name.empty()) m_checkpoints.push_back(cp);
        };
        if (list.is_array())
            for (const auto &c : list) add(c);
        else
            add(list);
        m_checkpoints_of = guest;
        refresh_details();
        if (m_checkpoints.empty()) {
            MessageDialog(this, wxString::Format(_L("%s has no checkpoints yet."), u8(guest)), _L("Restore a checkpoint"), wxOK | wxICON_INFORMATION).ShowModal();
            return;
        }
        std::vector<wxString> names;
        std::vector<std::string> taken;
        for (const Checkpoint &c : m_checkpoints) names.push_back(u8(c.name)), taken.push_back(c.name);
        Dialog d(this, _L("Restore a checkpoint"));
        auto  *lead = text(&d, Label::Body_13,
                           _L("The guest goes back to the checkpoint you choose. A checkpoint of how it is now is taken first, so the restore can be undone."), true);
        lead->Wrap(FromDIP(480));
        d.body->Add(lead, 0, wxBOTTOM, FromDIP(10));
        ComboBox *pick = choice(&d, names, int(names.size()) - 1, FromDIP(320));
        d.body->Add(pick, 0, wxEXPAND);
        d.finish(_L("Restore"));
        if (d.ShowModal() != wxID_OK || pick->GetSelection() < 0) return;
        const std::string target = m_checkpoints[std::size_t(pick->GetSelection())].name;
        const std::string safety = unique_checkpoint_name("Before restoring " + target, taken);
        run(restore_script(guest, target, safety), guest, [this](bool, const std::string &) { m_checkpoints_of.clear(); refresh_details(); });
    });
}

void VirtualMachinesPanel::op_export()
{
    if (m_selected.empty()) return;
    wxDirDialog d(this, wxString::Format(_L("Folder for a copy of %s"), u8(m_selected)), wxString(), wxDD_DEFAULT_STYLE);
    if (d.ShowModal() != wxID_OK) return;
    run(export_script(m_selected, into_u8(d.GetPath())), m_selected);
}

void VirtualMachinesPanel::op_import()
{
    if (!m_host_known) {
        check_host();
        return;
    }
    wxFileDialog pick(this, _L("The exported guest's configuration"), wxString(), wxString(), "Hyper-V (*.vmcx)|*.vmcx", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (pick.ShowModal() != wxID_OK) return;
    wxDirDialog where(this, _L("Folder for the imported copy"), wxString(), wxDD_DEFAULT_STYLE);
    if (where.ShowModal() != wxID_OK) return;
    run(import_script(into_u8(pick.GetPath()), into_u8(where.GetPath())), std::string(), [this](bool done, const std::string &) {
        if (done) check_host();
    });
}

void VirtualMachinesPanel::op_remove()
{
    if (m_selected.empty()) return;
    Dialog d(this, _L("Remove a guest"));
    auto  *lead = text(&d,
                       Label::Body_13,
                       wxString::Format(_L("%s is turned off if it is running, then removed from Hyper-V. Its disks and files stay unless you choose otherwise."),
                                        u8(m_selected)),
                       true);
    lead->Wrap(FromDIP(480));
    d.body->Add(lead, 0, wxBOTTOM, FromDIP(10));
    auto *row    = new wxBoxSizer(wxHORIZONTAL);
    auto *wipe   = new ::CheckBox(&d);
    wipe->SetValue(false);
    row->Add(wipe, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(8));
    row->Add(text(&d, Label::Body_13, _L("Also delete its disks and files. This cannot be undone.")), 0, wxALIGN_CENTER_VERTICAL);
    d.body->Add(row, 0);
    d.finish(_L("Remove"));
    if (d.ShowModal() != wxID_OK) return;
    const bool delete_files = wipe->GetValue();
    if (delete_files) {
        MessageDialog sure(this, wxString::Format(_L("Delete %s and every disk it uses? This cannot be undone."), u8(m_selected)), _L("Remove a guest"),
                           wxYES_NO | wxNO_DEFAULT | wxICON_WARNING);
        if (sure.ShowModal() != wxID_YES) return;
    }
    // With no folder given, remove_script deletes the guest's own folder only
    // when it is named after the guest, and the disks it used.
    run(remove_script(m_selected, std::string(), delete_files), m_selected, [this](bool done, const std::string &) {
        if (!done) return;
        m_selected.clear();
        check_host();
    });
}

}}} // namespace Slic3r::GUI::VirtualMachines
