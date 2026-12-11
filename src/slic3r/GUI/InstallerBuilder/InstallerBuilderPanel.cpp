#include "InstallerBuilderPanel.hpp"

#include "../Extensions/ExtensionProcess.hpp"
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
#include <wx/dnd.h>
#include <wx/filedlg.h>
#include <wx/sizer.h>
#include <wx/wrapsizer.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <thread>

namespace Slic3r { namespace GUI { namespace InstallerBuilder {

namespace fs = std::filesystem;

namespace {

enum : std::uint32_t {
    GlyphAdd    = 0xE145,
    GlyphFolder = 0xE2C8,
    GlyphOpen   = 0xE2C7,
    GlyphSave   = 0xE161,
    GlyphImport = 0xE2C4,
    GlyphBuild  = 0xE869,
    GlyphTest   = 0xE86C,
    GlyphEdit   = 0xE3C9,
    GlyphRemove = 0xE872,
    GlyphCopy   = 0xE14D,
    GlyphNew    = 0xE24D,
    GlyphCancel = 0xE5C9,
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

// Writes UTF-8; with a byte order mark for the files Windows tools read as
// the local code page without one (PowerShell 5, Inno Setup, NSIS).
bool write_text(const fs::path &path, const std::string &content, bool bom)
{
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) return false;
    if (bom) out << "\xEF\xBB\xBF";
    out << content;
    return bool(out);
}

bool read_text(const fs::path &path, std::string &content)
{
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    std::ostringstream s;
    s << in.rdbuf();
    content = s.str();
    if (content.rfind("\xEF\xBB\xBF", 0) == 0) content.erase(0, 3);
    return true;
}

// The last line of a script's output that is a JSON object.
nlohmann::json last_json(const std::string &output)
{
    std::istringstream lines(output);
    std::string        line, last;
    while (std::getline(lines, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        if (!line.empty() && line.front() == '{') last = line;
    }
    return nlohmann::json::parse(last.empty() ? std::string("{}") : last, nullptr, false);
}

std::string first_lines(const std::string &text, int count)
{
    std::istringstream lines(text);
    std::string        line, out;
    while (count > 0 && std::getline(lines, line)) {
        while (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        out += (out.empty() ? "" : "\n") + line;
        --count;
    }
    return out;
}

Extensions::ProcessRequest powershell(const fs::path &folder, const fs::path &script, int timeout_ms, const std::atomic<bool> *cancel)
{
    Extensions::ProcessRequest r;
    r.folder     = folder;
    r.argv       = {"powershell.exe", "-NoProfile", "-NonInteractive", "-ExecutionPolicy", "Bypass", "-File", script.u8string()};
    r.timeout_ms = timeout_ms;
    r.max_output = 1024 * 1024;
    r.cancel     = cancel;
    return r;
}

class Drop : public wxFileDropTarget
{
public:
    explicit Drop(InstallerBuilderPanel *panel) : m_panel(panel) {}
    bool OnDropFiles(wxCoord, wxCoord, const wxArrayString &names) override
    {
        std::vector<std::string> paths;
        for (const wxString &n : names) paths.push_back(into_u8(n));
        m_panel->add_sources(paths);
        return true;
    }

private:
    InstallerBuilderPanel *m_panel;
};

// A small dialog with the kit caption.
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
    void finish(const wxString &ok_label)
    {
        auto *row = new wxBoxSizer(wxHORIZONTAL);
        row->AddStretchSpacer(1);
        auto *cancel = button(this, _L("Cancel"), 0);
        cancel->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { EndModal(wxID_CANCEL); });
        auto *ok = button(this, ok_label, 0, Button::Variant::Filled);
        ok->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { EndModal(wxID_OK); });
        row->Add(cancel, 0, wxRIGHT, FromDIP(8));
        row->Add(ok, 0);
        root->Add(row, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(18));
        Fit();
        MD3DialogCaption::FinishChrome(this);
        CenterOnParent();
        wxGetApp().UpdateDlgDarkUI(this);
    }
    wxBoxSizer *root = nullptr, *body = nullptr;

protected:
    void on_dpi_changed(const wxRect &) override { Layout(); }
};

TextInput *field(wxWindow *parent, const wxString &value, int width)
{
    return new TextInput(parent, value, wxEmptyString, wxEmptyString, wxDefaultPosition, wxSize(width, -1));
}

wxString field_value(TextInput *t) { return t->GetTextCtrl()->GetValue(); }

// Product names stay as they are; the portable zip is described in words.
wxString format_label(Format f) { return f == Format::PortableZip ? _L("Portable zip") : format_label(f); }

struct BuildResult
{
    Format      format = Format::Inno;
    bool        ok     = false;
    std::string output, sha256, why;
    bool        timed_out = false, unwritable = false;
};

} // namespace

// ---------------------------------------------------------------- the panel

void InstallerBuilderPanel::open()
{
    if (MainFrame *frame = wxGetApp().mainframe)
        frame->open_service("installer-builder", _L("Installer builder"), [](wxWindow *parent) { return new InstallerBuilderPanel(parent); });
}

InstallerBuilderPanel::InstallerBuilderPanel(wxWindow *parent)
    : wxPanel(parent, wxID_ANY), m_cancel(std::make_shared<std::atomic<bool>>(false)), m_alive(std::make_shared<bool>(true))
{
    SetName("installer-builder");
    SetBackgroundColour(role(MD3::Role::Surface));
    m_windows        = VirtualDisks::find_routes().windows;
    m_project.app_id = new_app_id();
    m_project.output_folder = (fs::u8path(data_dir()) / "installer-builder" / "output").u8string();
    build();
    write_form();
    update();
}

InstallerBuilderPanel::~InstallerBuilderPanel()
{
    *m_alive = false;
    m_cancel->store(true);
}

std::string InstallerBuilderPanel::work_folder() const
{
    return (fs::u8path(data_dir()) / "installer-builder" / fs::u8path(install_folder_name(m_project))).u8string();
}

void InstallerBuilderPanel::build()
{
    const int pad  = FromDIP(MD3::Metrics::active().padding);
    auto     *root = new wxBoxSizer(wxVERTICAL);

    auto *head   = new wxBoxSizer(wxHORIZONTAL);
    auto *titles = new wxBoxSizer(wxVERTICAL);
    m_title      = text(this, Label::Head_20, _L("Installer builder"));
    titles->Add(m_title, 0);
    auto *sub = text(this, Label::Body_13,
                     _L("Describe an app once and build it as an Inno Setup installer, an MSI, an NSIS installer or a portable zip. Test install checks every file and removes it again."),
                     true);
    sub->Wrap(FromDIP(620));
    titles->Add(sub, 0, wxTOP, FromDIP(2));
    head->Add(titles, 1, wxALIGN_CENTER_VERTICAL);
    const auto head_button = [&](const wxString &label, std::uint32_t glyph, std::function<void()> fn, Button::Variant v = Button::Variant::Text) {
        auto *b = button(this, label, glyph, v);
        b->Bind(wxEVT_BUTTON, [fn](wxCommandEvent &) { fn(); });
        head->Add(b, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(6));
        return b;
    };
    head_button(_L("New"), GlyphNew, [this]() { new_project(); });
    head_button(_L("Open..."), GlyphOpen, [this]() { open_project(); });
    head_button(_L("Open an Inno Setup script..."), GlyphImport, [this]() { import_inno_script(); });
    head_button(_L("Save"), GlyphSave, [this]() { save_project(false); }, Button::Variant::Outlined);
    root->Add(head, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, pad);

    auto *body = new wxBoxSizer(wxHORIZONTAL);

    // Left: the project form.
    auto *form = new MD3ScrolledWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL | wxBORDER_NONE);
    form->SetBackgroundColour(GetBackgroundColour());
    form->SetScrollRate(0, FromDIP(12));
    auto     *col = new wxBoxSizer(wxVERTICAL);
    const int w   = FromDIP(170);
    const auto section = [&](const wxString &title) { col->Add(text(form, Label::Head_14, title), 0, wxTOP | wxBOTTOM, FromDIP(8)); };
    auto *grid = new wxFlexGridSizer(2, FromDIP(8), FromDIP(12));
    grid->AddGrowableCol(1, 1);
    const auto row = [&](wxFlexGridSizer *g, const wxString &label, wxWindow *control) {
        g->Add(text(form, Label::Body_13, label), 0, wxALIGN_CENTER_VERTICAL);
        g->Add(control, 1, wxEXPAND);
    };
    const auto path_row = [&](wxFlexGridSizer *g, const wxString &label, TextInput *&out, std::function<wxString()> browse) {
        g->Add(text(form, Label::Body_13, label), 0, wxALIGN_CENTER_VERTICAL);
        auto *line = new wxBoxSizer(wxHORIZONTAL);
        out        = field(form, wxEmptyString, w * 2);
        auto *pick = button(form, _L("Browse..."), GlyphFolder);
        TextInput *target = out;
        pick->Bind(wxEVT_BUTTON, [this, target, browse](wxCommandEvent &) {
            const wxString chosen = browse();
            if (!chosen.IsEmpty()) target->GetTextCtrl()->SetValue(chosen);
            update();
        });
        line->Add(out, 1, wxRIGHT, FromDIP(8));
        line->Add(pick, 0);
        g->Add(line, 1, wxEXPAND);
    };

    section(_L("App"));
    m_name = field(form, wxEmptyString, w * 2);
    row(grid, _L("Name"), m_name);
    m_version = field(form, wxEmptyString, w);
    row(grid, _L("Version"), m_version);
    m_publisher = field(form, wxEmptyString, w * 2);
    row(grid, _L("Publisher"), m_publisher);
    m_main_exe = field(form, wxEmptyString, w * 2);
    row(grid, _L("Program to start"), m_main_exe);
    m_folder = field(form, wxEmptyString, w * 2);
    row(grid, _L("Install folder name"), m_folder);
    m_scope = new ComboBox(form, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(w * 2, -1), 0, nullptr, wxCB_READONLY);
    m_scope->Append(_L("For the person installing (no administrator permission)"));
    m_scope->Append(_L("For everyone on the computer (administrator permission)"));
    row(grid, _L("Installs"), m_scope);
    {
        auto *line = new wxBoxSizer(wxHORIZONTAL);
        m_app_id   = field(form, wxEmptyString, w * 2);
        auto *fresh = button(form, _L("New id"), 0, Button::Variant::Text);
        fresh->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
            m_app_id->GetTextCtrl()->SetValue(u8(new_app_id()));
            update();
        });
        line->Add(m_app_id, 1, wxRIGHT, FromDIP(8));
        line->Add(fresh, 0);
        grid->Add(text(form, Label::Body_13, _L("App id (keep it across versions)")), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(line, 1, wxEXPAND);
    }
    path_row(grid, _L("License shown first"), m_license, [this]() {
        wxFileDialog d(this, _L("License file"), wxString(), wxString(), _L("Text or RTF") + " (*.txt;*.rtf)|*.txt;*.rtf", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
        return d.ShowModal() == wxID_OK ? d.GetPath() : wxString();
    });
    path_row(grid, _L("Put installers in"), m_output, [this]() {
        wxDirDialog d(this, _L("Folder for the built installers"), field_value(m_output), wxDD_DEFAULT_STYLE);
        return d.ShowModal() == wxID_OK ? d.GetPath() : wxString();
    });
    col->Add(grid, 0, wxEXPAND);

    section(_L("Files"));
    auto *drop_hint = text(form, Label::Body_12, _L("Drop files or folders here, or add them. Each one installs into the folder shown beside it."), true);
    drop_hint->Wrap(FromDIP(520));
    col->Add(drop_hint, 0, wxBOTTOM, FromDIP(6));
    m_files = new MD3DataViewListCtrl(form, wxID_ANY, wxDefaultPosition, wxSize(-1, FromDIP(170)), wxDV_ROW_LINES | wxDV_SINGLE);
    m_files->SetName(_L("Files"));
    m_files->AppendTextColumn(_L("From this computer"), wxDATAVIEW_CELL_INERT, FromDIP(330), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_files->AppendTextColumn(_L("Installs to"), wxDATAVIEW_CELL_INERT, FromDIP(170), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
#ifdef wxHAS_GENERIC_DATAVIEWCTRL
    m_files->GetMainWindow()->SetDropTarget(new Drop(this));
#else
    m_files->SetDropTarget(new Drop(this));
#endif
    col->Add(m_files, 0, wxEXPAND);
    auto *file_ops = new wxWrapSizer(wxHORIZONTAL);
    const auto op = [&](wxSizer *sizer, const wxString &label, std::uint32_t glyph, std::function<void()> fn) {
        auto *b = button(form, label, glyph);
        b->Bind(wxEVT_BUTTON, [fn](wxCommandEvent &) { fn(); });
        sizer->Add(b, 0, wxRIGHT | wxTOP, FromDIP(6));
    };
    op(file_ops, _L("Add files..."), GlyphAdd, [this]() { add_files(); });
    op(file_ops, _L("Add a folder..."), GlyphFolder, [this]() { add_folder(); });
    op(file_ops, _L("Installs to..."), GlyphEdit, [this]() { change_target(); });
    op(file_ops, _L("Remove"), GlyphRemove, [this]() { remove_file(); });
    col->Add(file_ops, 0, wxEXPAND);

    section(_L("Shortcuts and file types"));
    auto *shortcuts = new wxBoxSizer(wxHORIZONTAL);
    m_start_menu    = new ::CheckBox(form);
    shortcuts->Add(m_start_menu, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(6));
    shortcuts->Add(text(form, Label::Body_13, _L("Start menu shortcut")), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(18));
    m_desktop = new ::CheckBox(form);
    shortcuts->Add(m_desktop, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(6));
    shortcuts->Add(text(form, Label::Body_13, _L("Desktop shortcut")), 0, wxALIGN_CENTER_VERTICAL);
    col->Add(shortcuts, 0, wxBOTTOM, FromDIP(8));
    m_types = new MD3DataViewListCtrl(form, wxID_ANY, wxDefaultPosition, wxSize(-1, FromDIP(110)), wxDV_ROW_LINES | wxDV_SINGLE);
    m_types->SetName(_L("File types"));
    m_types->AppendTextColumn(_L("Extension"), wxDATAVIEW_CELL_INERT, FromDIP(110), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_types->AppendTextColumn(_L("Description"), wxDATAVIEW_CELL_INERT, FromDIP(300), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    col->Add(m_types, 0, wxEXPAND);
    auto *type_ops = new wxWrapSizer(wxHORIZONTAL);
    op(type_ops, _L("Add a file type..."), GlyphAdd, [this]() { add_type(); });
    op(type_ops, _L("Remove"), GlyphRemove, [this]() { remove_type(); });
    col->Add(type_ops, 0, wxEXPAND);

    section(_L("Formats"));
    auto *formats = new wxWrapSizer(wxHORIZONTAL);
    for (Format f : kFormats) {
        auto *box = new ::CheckBox(form);
        formats->Add(box, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(6));
        formats->Add(text(form, Label::Body_13, format_label(f)), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(18));
        m_format_boxes.emplace_back(f, box);
    }
    col->Add(formats, 0, wxBOTTOM, FromDIP(12));
    form->SetSizer(col);
    form->SetDropTarget(new Drop(this));
    body->Add(form, 3, wxEXPAND | wxRIGHT, pad);

    // Right: checks, the source of one format, build and test.
    auto *side = new wxBoxSizer(wxVERTICAL);
    m_checks   = text(this, Label::Body_12, wxString(), true);
    side->Add(m_checks, 0, wxEXPAND | wxBOTTOM, FromDIP(8));
    auto *preview_row = new wxBoxSizer(wxHORIZONTAL);
    preview_row->Add(text(this, Label::Head_14, _L("Source")), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(8));
    m_preview_format = new ComboBox(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(FromDIP(170), -1), 0, nullptr, wxCB_READONLY);
    for (Format f : kFormats) m_preview_format->Append(format_label(f));
    m_preview_format->SetSelection(0);
    m_preview_format->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &) { update(); });
    preview_row->Add(m_preview_format, 0, wxALIGN_CENTER_VERTICAL);
    preview_row->AddStretchSpacer(1);
    auto *copy = button(this, _L("Copy"), GlyphCopy);
    copy->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
        if (wxTheClipboard->Open()) {
            wxTheClipboard->SetData(new wxTextDataObject(m_preview->GetValue()));
            wxTheClipboard->Close();
        }
    });
    preview_row->Add(copy, 0, wxALIGN_CENTER_VERTICAL);
    side->Add(preview_row, 0, wxEXPAND);
    m_preview = new TextArea(this, wxEmptyString, wxSize(FromDIP(420), FromDIP(260)), wxTE_READONLY | wxTE_DONTWRAP);
    m_preview->SetMonospace(true);
    side->Add(m_preview, 1, wxEXPAND | wxTOP, FromDIP(6));
    auto *actions = new wxBoxSizer(wxHORIZONTAL);
    m_test_button = button(this, _L("Test install..."), GlyphTest);
    m_test_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { test_install(); });
    m_build_button = button(this, _L("Build"), GlyphBuild, Button::Variant::Filled);
    m_build_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { build_all(); });
    actions->AddStretchSpacer(1);
    actions->Add(m_test_button, 0, wxRIGHT, FromDIP(8));
    actions->Add(m_build_button, 0);
    side->Add(actions, 0, wxEXPAND | wxTOP, FromDIP(10));
    m_results_label = text(this, Label::Mono_12, wxString());
    side->Add(m_results_label, 0, wxEXPAND | wxTOP, FromDIP(10));
    body->Add(side, 2, wxEXPAND);
    root->Add(body, 1, wxEXPAND | wxALL, pad);

    m_running_bar = new wxPanel(this);
    m_running_bar->SetBackgroundColour(role(MD3::Role::SecondaryContainer));
    auto *bar       = new wxBoxSizer(wxHORIZONTAL);
    m_running_what  = new Label(m_running_bar, Label::Head_14, wxString());
    m_running_step  = new Label(m_running_bar, Label::Body_13, wxString());
    m_cancel_button = button(m_running_bar, _L("Cancel"), GlyphCancel);
    m_cancel_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
        m_cancel->store(true);
        m_running_step->SetLabel(_L("Stopping..."));
    });
    bar->Add(m_running_what, 0, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(10));
    bar->Add(m_running_step, 1, wxALIGN_CENTER_VERTICAL | wxTOP | wxBOTTOM, FromDIP(10));
    bar->Add(m_cancel_button, 0, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(8));
    m_running_bar->SetSizer(bar);
    m_running_bar->Hide();
    root->Add(m_running_bar, 0, wxEXPAND);
    SetSizer(root);
    SetDropTarget(new Drop(this));

    for (TextInput *t : {m_name, m_version, m_publisher, m_app_id, m_folder, m_main_exe, m_license, m_output})
        t->GetTextCtrl()->Bind(wxEVT_TEXT, [this](wxCommandEvent &) { update(); });
    m_scope->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &) { update(); });
    std::vector<::CheckBox *> boxes = {m_start_menu, m_desktop};
    for (auto &[f, box] : m_format_boxes) boxes.push_back(box);
    for (::CheckBox *c : boxes)
        c->Bind(wxEVT_TOGGLEBUTTON, [this](wxCommandEvent &e) {
            update();
            e.Skip();
        });
}

void InstallerBuilderPanel::read_form()
{
    if (m_filling) return;
    Project &p      = m_project;
    p.name          = into_u8(field_value(m_name));
    p.version       = into_u8(field_value(m_version));
    p.publisher     = into_u8(field_value(m_publisher));
    p.app_id        = into_u8(field_value(m_app_id));
    p.folder_name   = into_u8(field_value(m_folder));
    p.main_exe      = into_u8(field_value(m_main_exe));
    p.license       = into_u8(field_value(m_license));
    p.output_folder = into_u8(field_value(m_output));
    p.scope         = m_scope->GetSelection() == 1 ? Scope::PerMachine : Scope::PerUser;
    p.start_menu    = m_start_menu->GetValue();
    p.desktop       = m_desktop->GetValue();
    p.formats.clear();
    for (auto &[f, box] : m_format_boxes)
        if (box->GetValue()) p.formats.push_back(f);
}

void InstallerBuilderPanel::write_form()
{
    m_filling       = true;
    const Project &p = m_project;
    m_name->GetTextCtrl()->SetValue(u8(p.name));
    m_version->GetTextCtrl()->SetValue(u8(p.version));
    m_publisher->GetTextCtrl()->SetValue(u8(p.publisher));
    m_app_id->GetTextCtrl()->SetValue(u8(p.app_id));
    m_folder->GetTextCtrl()->SetValue(u8(p.folder_name));
    m_main_exe->GetTextCtrl()->SetValue(u8(p.main_exe));
    m_license->GetTextCtrl()->SetValue(u8(p.license));
    m_output->GetTextCtrl()->SetValue(u8(p.output_folder));
    m_scope->SetSelection(p.scope == Scope::PerMachine ? 1 : 0);
    m_start_menu->SetValue(p.start_menu);
    m_desktop->SetValue(p.desktop);
    for (auto &[f, box] : m_format_boxes)
        box->SetValue(std::find(p.formats.begin(), p.formats.end(), f) != p.formats.end());
    m_filling = false;
    refresh_files();
    refresh_types();
}

void InstallerBuilderPanel::refresh_files()
{
    const int row = m_files->GetSelectedRow();
    m_files->DeleteAllItems();
    for (const FileEntry &e : m_project.files) {
        wxVector<wxVariant> cells;
        cells.push_back(u8(e.source) + (e.folder ? wxString(" \\") : wxString()));
        cells.push_back(e.target.empty() ? _L("Install folder") : u8(e.target));
        m_files->AppendItem(cells);
    }
    if (row >= 0 && row < int(m_project.files.size())) m_files->SelectRow(unsigned(row));
}

void InstallerBuilderPanel::refresh_types()
{
    m_types->DeleteAllItems();
    for (const Association &a : m_project.associations) {
        wxVector<wxVariant> cells;
        cells.push_back(u8(a.extension));
        cells.push_back(u8(a.description));
        m_types->AppendItem(cells);
    }
}

void InstallerBuilderPanel::update()
{
    if (m_filling) return;
    read_form();
    const Validation v = validate(m_project);
    wxString         lines;
    for (const std::string &e : v.errors) lines << wxUniChar(0x2716) << " " << u8(e) << "\n";
    for (const std::string &n : v.warnings) lines << wxUniChar(0x2139) << " " << u8(n) << "\n";
    if (lines.IsEmpty()) lines = _L("Ready to build.");
    m_checks->SetLabel(lines.Trim());
    m_checks->SetForegroundColour(v.ok() ? role(MD3::Role::OnSurfaceVariant) : role(MD3::Role::Error));
    m_checks->Wrap(FromDIP(420));
    const int pick = std::max(0, m_preview_format->GetSelection());
    m_preview->SetValue(u8(producer_source(m_project, kFormats[pick])));
    m_title->SetLabel(m_path.empty() ? _L("Installer builder") : _L("Installer builder") + " - " + u8(fs::u8path(m_path).filename().u8string()));
    m_build_button->Enable(m_windows && v.ok() && !m_running);
    m_test_button->Enable(m_windows && !m_built.empty() && !m_running);
    Layout();
}

void InstallerBuilderPanel::show_results()
{
    std::string all;
    for (const std::string &line : m_results) all += (all.empty() ? "" : "\n") + line;
    m_results_label->SetLabel(u8(all));
    m_results_label->Wrap(FromDIP(420));
    Layout();
}

void InstallerBuilderPanel::set_running(bool running, const wxString &what)
{
    m_running = running;
    m_running_what->SetLabel(what);
    m_running_step->SetLabel(wxString());
    m_cancel_button->Enable(running);
    m_running_bar->Show(running);
    update();
}

// ---------------------------------------------------------------- the project

void InstallerBuilderPanel::new_project()
{
    if (m_running) return;
    MessageDialog ask(this, _L("Start a new project? Anything not saved in this one is lost."), _L("Installer builder"), wxYES_NO | wxNO_DEFAULT);
    if (ask.ShowModal() != wxID_YES) return;
    m_project               = Project();
    m_project.app_id        = new_app_id();
    m_project.output_folder = (fs::u8path(data_dir()) / "installer-builder" / "output").u8string();
    m_path.clear();
    m_built.clear();
    m_results.clear();
    show_results();
    write_form();
    update();
}

void InstallerBuilderPanel::open_project()
{
    if (m_running) return;
    wxFileDialog d(this, _L("Open an installer project"), wxString(), wxString(), _L("Installer project") + " (*.json)|*.json", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (d.ShowModal() != wxID_OK) return;
    std::string content, error;
    Project     p;
    if (!read_text(fs::u8path(into_u8(d.GetPath())), content) || !from_json(content, p, error)) {
        MessageDialog(this, wxString::Format(_L("This file is not an installer project: %s"), u8(error)), _L("Installer builder"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }
    m_project = p;
    m_path    = into_u8(d.GetPath());
    m_built.clear();
    m_results.clear();
    show_results();
    write_form();
    update();
}

void InstallerBuilderPanel::save_project(bool choose_path)
{
    read_form();
    if (m_path.empty() || choose_path) {
        wxFileDialog d(this, _L("Save the installer project"), wxString(), u8(install_folder_name(m_project) + ".installer.json"),
                       _L("Installer project") + " (*.json)|*.json", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
        if (d.ShowModal() != wxID_OK) return;
        m_path = into_u8(d.GetPath());
    }
    if (!write_text(fs::u8path(m_path), to_json(m_project), false)) {
        MessageDialog(this, wxString::Format(_L("Could not save %s."), u8(m_path)), _L("Installer builder"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }
    LocalTools::record_activity("installer-builder", L("Saved"), m_project.name);
    update();
}

void InstallerBuilderPanel::import_inno_script()
{
    if (m_running) return;
    wxFileDialog d(this, _L("Open an Inno Setup script"), wxString(), wxString(), "Inno Setup (*.iss)|*.iss", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (d.ShowModal() != wxID_OK) return;
    std::string content;
    if (!read_text(fs::u8path(into_u8(d.GetPath())), content)) return;
    Project                  p;
    std::vector<std::string> notes;
    if (!import_inno(content, p, notes)) {
        MessageDialog(this, _L("No [Setup] section was found, so this does not look like an Inno Setup script."), _L("Installer builder"), wxOK | wxICON_WARNING)
            .ShowModal();
        return;
    }
    if (p.app_id.empty()) p.app_id = new_app_id();
    if (p.output_folder.empty()) p.output_folder = m_project.output_folder;
    m_project = p;
    m_path.clear();
    m_built.clear();
    m_results.clear();
    if (!notes.empty()) {
        m_results.push_back(into_u8(_L("Not carried over from the script:")));
        for (const std::string &n : notes) m_results.push_back("  " + n);
    }
    show_results();
    write_form();
    update();
}

void InstallerBuilderPanel::add_sources(const std::vector<std::string> &paths)
{
    if (m_running) return;
    for (const std::string &path : paths) {
        std::error_code ec;
        FileEntry       e;
        e.source = path;
        e.folder = fs::is_directory(fs::u8path(path), ec);
        m_project.files.push_back(e);
        // The first program added becomes the one the shortcuts start.
        if (!e.folder && m_project.main_exe.empty()) {
            const fs::path p = fs::u8path(path);
            if (p.extension() == ".exe" || p.extension() == ".EXE") {
                m_project.main_exe = p.filename().u8string();
                m_filling          = true;
                m_main_exe->GetTextCtrl()->SetValue(u8(m_project.main_exe));
                if (field_value(m_name).IsEmpty()) m_name->GetTextCtrl()->SetValue(u8(p.stem().u8string()));
                m_filling = false;
            }
        }
    }
    refresh_files();
    update();
}

void InstallerBuilderPanel::add_files()
{
    wxFileDialog d(this, _L("Files to install"), wxString(), wxString(), _L("All files") + " (*.*)|*.*", wxFD_OPEN | wxFD_FILE_MUST_EXIST | wxFD_MULTIPLE);
    if (d.ShowModal() != wxID_OK) return;
    wxArrayString chosen;
    d.GetPaths(chosen);
    std::vector<std::string> paths;
    for (const wxString &c : chosen) paths.push_back(into_u8(c));
    add_sources(paths);
}

void InstallerBuilderPanel::add_folder()
{
    wxDirDialog d(this, _L("A folder to install with everything in it"), wxString(), wxDD_DEFAULT_STYLE | wxDD_DIR_MUST_EXIST);
    if (d.ShowModal() != wxID_OK) return;
    add_sources({into_u8(d.GetPath())});
}

void InstallerBuilderPanel::change_target()
{
    const int row = m_files->GetSelectedRow();
    if (row < 0 || row >= int(m_project.files.size())) return;
    FileEntry &e = m_project.files[std::size_t(row)];
    Dialog     d(this, _L("Installs to"));
    auto      *lead = text(&d, Label::Body_13, _L("A folder inside the install folder, such as bin or data\\models. Leave it empty for the install folder itself."), true);
    lead->Wrap(FromDIP(440));
    d.body->Add(lead, 0, wxBOTTOM, FromDIP(10));
    auto *target = field(&d, u8(e.target), FromDIP(320));
    d.body->Add(target, 0, wxEXPAND);
    d.finish(_L("Save"));
    if (d.ShowModal() != wxID_OK) return;
    e.target = into_u8(field_value(target));
    refresh_files();
    update();
}

void InstallerBuilderPanel::remove_file()
{
    const int row = m_files->GetSelectedRow();
    if (row < 0 || row >= int(m_project.files.size())) return;
    m_project.files.erase(m_project.files.begin() + row);
    refresh_files();
    update();
}

void InstallerBuilderPanel::add_type()
{
    Dialog d(this, _L("Add a file type"));
    auto  *lead = text(&d, Label::Body_13, _L("Files with this extension open with the program to start, and the uninstaller removes the link again."), true);
    lead->Wrap(FromDIP(440));
    d.body->Add(lead, 0, wxBOTTOM, FromDIP(10));
    auto *grid = new wxFlexGridSizer(2, FromDIP(8), FromDIP(12));
    grid->AddGrowableCol(1, 1);
    auto *ext  = field(&d, ".", FromDIP(120));
    auto *desc = field(&d, wxEmptyString, FromDIP(300));
    grid->Add(text(&d, Label::Body_13, _L("Extension")), 0, wxALIGN_CENTER_VERTICAL);
    grid->Add(ext, 0);
    grid->Add(text(&d, Label::Body_13, _L("Description")), 0, wxALIGN_CENTER_VERTICAL);
    grid->Add(desc, 1, wxEXPAND);
    d.body->Add(grid, 0, wxEXPAND);
    d.finish(_L("Add"));
    if (d.ShowModal() != wxID_OK) return;
    Association a;
    a.extension   = into_u8(field_value(ext));
    a.description = into_u8(field_value(desc));
    if (a.extension.empty() || a.extension == ".") return;
    if (a.extension.front() != '.') a.extension.insert(a.extension.begin(), '.');
    m_project.associations.push_back(a);
    refresh_types();
    update();
}

void InstallerBuilderPanel::remove_type()
{
    const int row = m_types->GetSelectedRow();
    if (row < 0 || row >= int(m_project.associations.size())) return;
    m_project.associations.erase(m_project.associations.begin() + row);
    refresh_types();
    update();
}

// ---------------------------------------------------------------- build and test

void InstallerBuilderPanel::build_all()
{
    read_form();
    if (m_running || !m_windows || !validate(m_project).ok()) return;
    m_cancel->store(false);
    m_built.clear();
    m_results.clear();
    show_results();
    set_running(true, _L("Building"));
    const Project                      project = m_project;
    const std::string                  work    = work_folder();
    std::shared_ptr<bool>              alive   = m_alive;
    std::shared_ptr<std::atomic<bool>> cancel  = m_cancel;
    std::thread([this, project, work, alive, cancel]() {
        std::vector<BuildResult> results;
        bool                     cancelled = false;
        for (Format f : project.formats) {
            if (cancel->load()) {
                cancelled = true;
                break;
            }
            wxTheApp->CallAfter([this, alive, f]() {
                if (*alive) m_running_step->SetLabel(format_label(f));
            });
            BuildResult    result;
            result.format         = f;
            const fs::path folder = fs::u8path(work);
            const fs::path source = folder / fs::u8path(install_folder_name(project) + source_extension(f));
            const fs::path script = folder / fs::u8path(std::string("build-") + format_id(f) + ".ps1");
            if (!write_text(source, producer_source(project, f), f != Format::Wix) ||
                !write_text(script, build_script(project, f, source.u8string()), true)) {
                result.unwritable = true;
                result.why        = folder.u8string();
                results.push_back(result);
                continue;
            }
            const Extensions::ProcessResult r = Extensions::run_process(powershell(folder, script, 15 * 60 * 1000, cancel.get()));
            if (r.status == Extensions::ProcessResult::Status::Cancelled) {
                cancelled = true;
                break;
            }
            const nlohmann::json out = last_json(r.output);
            if (r.status == Extensions::ProcessResult::Status::Exited && r.exit_code == 0 && out.is_object() && out.contains("output")) {
                result.ok     = true;
                result.output = out.value("output", std::string());
                result.sha256 = out.value("sha256", std::string());
            } else {
                result.timed_out = r.status == Extensions::ProcessResult::Status::TimedOut;
                result.why       = !r.start_error.empty() ? r.start_error : first_lines(r.errors.empty() ? r.output : r.errors, 6);
            }
            results.push_back(result);
        }
        wxTheApp->CallAfter([this, alive, results, cancelled, project]() {
            if (!*alive) return;
            m_built.clear();
            m_results.clear();
            for (const BuildResult &r : results) {
                const wxString name = format_label(r.format);
                if (r.ok) {
                    m_built[r.format] = Built{r.output, r.sha256};
                    m_results.push_back(into_u8(name + ": " + u8(r.output) + "\n  SHA-256 " + u8(r.sha256)));
                } else if (r.unwritable)
                    m_results.push_back(into_u8(wxString::Format(_L("%s: could not write to %s"), name, u8(r.why))));
                else if (r.timed_out)
                    m_results.push_back(into_u8(wxString::Format(_L("%s: not built, it took longer than 15 minutes."), name)));
                else
                    m_results.push_back(into_u8(wxString::Format(_L("%s: not built. %s"), name, u8(r.why))));
            }
            if (cancelled) m_results.push_back(into_u8(_L("Cancelled before every format was built.")));
            const std::size_t built = m_built.size();
            LocalTools::record_activity("installer-builder", L("Built"), project.name,
                                        cancelled ? "Cancelled" : built == project.formats.size() ? "Done" : built == 0 ? "Failed" : "Incomplete");
            set_running(false);
            show_results();
        });
    }).detach();
}

void InstallerBuilderPanel::test_install()
{
    if (m_running || m_built.empty()) return;
    Format chosen = m_built.begin()->first;
    if (m_built.size() > 1) {
        Dialog d(this, _L("Test install"));
        auto  *lead = text(&d, Label::Body_13,
                           _L("Installs silently into a throwaway folder, checks every file against its source, uninstalls, and checks that the folder is gone."), true);
        lead->Wrap(FromDIP(440));
        d.body->Add(lead, 0, wxBOTTOM, FromDIP(10));
        auto *pick = new ComboBox(&d, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(FromDIP(260), -1), 0, nullptr, wxCB_READONLY);
        std::vector<Format> order;
        for (const auto &[f, b] : m_built) {
            pick->Append(format_label(f));
            order.push_back(f);
        }
        pick->SetSelection(0);
        d.body->Add(pick, 0, wxEXPAND);
        d.finish(_L("Test"));
        if (d.ShowModal() != wxID_OK || pick->GetSelection() < 0) return;
        chosen = order[std::size_t(pick->GetSelection())];
    }
    const Project     project   = m_project;
    const std::string installer = m_built[chosen].output;
    const std::string work      = work_folder();
    const std::string folder    = (fs::u8path(work) / "test-install" / fs::u8path(install_folder_name(project))).u8string();
    const std::string body      = test_body(project, chosen, installer, folder);
    const bool        elevated  = project.scope == Scope::PerMachine;
    void             *owner     = wxGetApp().mainframe ? wxGetApp().mainframe->GetHandle() : nullptr;
    m_cancel->store(false);
    set_running(true, wxString::Format(_L("Testing the %s installer"), format_label(chosen)));
    if (elevated) m_running_step->SetLabel(_L("Waiting for administrator permission..."));
    std::shared_ptr<bool>              alive  = m_alive;
    std::shared_ptr<std::atomic<bool>> cancel = m_cancel;
    std::thread([this, project, chosen, body, work, elevated, owner, alive, cancel]() {
        bool        ok      = false;
        int         stopped = 0; // 1 cancelled, 2 permission cancelled
        std::string message, extra;
        if (elevated) {
            VirtualDisks::Script s;
            s.powershell = body;
            s.summary    = "Test install " + project.name;
            const VirtualDisks::RunOutcome o = VirtualDisks::run_elevated(
                s, work,
                [this, alive](const std::string &line) {
                    wxTheApp->CallAfter([this, alive, line]() {
                        if (*alive) m_running_step->SetLabel(u8(line));
                    });
                },
                cancel.get(), owner);
            ok      = o.status == VirtualDisks::RunOutcome::Status::Done;
            stopped = o.status == VirtualDisks::RunOutcome::Status::PermissionCancelled ? 2 : o.status == VirtualDisks::RunOutcome::Status::Cancelled ? 1 : 0;
            message = o.message;
            extra = o.extra_json;
        } else {
            const fs::path script = fs::u8path(work) / "test-install.ps1";
            if (write_text(script, standalone_script(body), true)) {
                const Extensions::ProcessResult r = Extensions::run_process(powershell(fs::u8path(work), script, 15 * 60 * 1000, cancel.get()));
                const nlohmann::json out = last_json(r.output);
                ok      = out.is_object() && out.value("ok", false);
                stopped = r.status == Extensions::ProcessResult::Status::Cancelled ? 1 : 0;
                message = out.is_object() && out.contains("message") ? out.value("message", std::string())
                                                                     : first_lines(r.errors.empty() ? r.start_error : r.errors, 6);
                if (out.is_object() && out.contains("extra") && !out["extra"].is_null()) extra = out["extra"].dump();
            } else
                message = script.u8string();
        }
        wxTheApp->CallAfter([this, alive, project, chosen, ok, stopped, message, extra]() {
            if (!*alive) return;
            const nlohmann::json report = nlohmann::json::parse(extra.empty() ? std::string("{}") : extra, nullptr, false);
            const wxString       name   = format_label(chosen);
            wxString             line;
            if (ok)
                line = wxString::Format(_L("%s test passed: %d files matched their sources and the uninstaller removed them."), name,
                                        report.is_object() ? report.value("checked", 0) : 0);
            else if (stopped == 2)
                line = wxString::Format(_L("%s test: permission cancelled, nothing was installed."), name);
            else if (stopped == 1)
                line = wxString::Format(_L("%s test cancelled."), name);
            else {
                line = wxString::Format(_L("%s test failed: %s"), name, u8(message));
                if (report.is_object()) {
                    const std::pair<const char *, wxString> lists[] = {{"missing", _L("Missing")}, {"changed", _L("Different from the source")}};
                    for (const auto &[key, title] : lists)
                        if (report.contains(key) && report[key].is_array() && !report[key].empty()) {
                            line << "\n  " << title << ":";
                            int shown = 0;
                            for (const auto &p : report[key])
                                if (p.is_string() && shown++ < 8) line << "\n    " << u8(p.get<std::string>());
                        }
                    if (report.contains("removed") && report["removed"].is_boolean() && !report["removed"].get<bool>())
                        line << "\n  " << _L("The uninstaller left the folder behind.");
                }
            }
            m_results.push_back(into_u8(line));
            LocalTools::record_activity("installer-builder", L("Tested"), project.name, ok ? "Done" : "Failed");
            set_running(false);
            show_results();
        });
    }).detach();
}

}}} // namespace Slic3r::GUI::InstallerBuilder
