#include "WebAppBuilderPanel.hpp"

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
#include <wx/colordlg.h>
#include <wx/filedlg.h>
#include <wx/filename.h>
#include <wx/sizer.h>
#include <wx/utils.h>
#include <wx/wrapsizer.h>

#include <algorithm>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <thread>

namespace Slic3r { namespace GUI { namespace WebAppBuilder {

namespace fs = std::filesystem;

namespace {

enum : std::uint32_t {
    GlyphAdd      = 0xE145,
    GlyphOpen     = 0xE2C7,
    GlyphSave     = 0xE161,
    GlyphHistory  = 0xE889,
    GlyphEdit     = 0xE3C9,
    GlyphUp       = 0xE5D8,
    GlyphDown     = 0xE5DB,
    GlyphRemove   = 0xE872,
    GlyphCopy     = 0xE14D,
    GlyphNew      = 0xE24D,
    GlyphPreview  = 0xE8F4,
    GlyphDeploy   = 0xE2C3,
    GlyphStop     = 0xE047,
    GlyphRefresh  = 0xE5D5,
    GlyphPalette  = 0xE40A,
    GlyphFolder   = 0xE2C8,
    GlyphCancel   = 0xE5C9,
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

TextInput *field(wxWindow *parent, const wxString &value, int width)
{
    return new TextInput(parent, value, wxEmptyString, wxEmptyString, wxDefaultPosition, wxSize(width, -1));
}

wxString field_value(TextInput *t) { return t->GetTextCtrl()->GetValue(); }

bool write_text(const fs::path &path, const std::string &content)
{
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) return false;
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

// Writes every output file into folder, copying pictures. Returns the first
// problem, empty when all were written.
std::string write_site(const Project &project, const fs::path &folder)
{
    std::error_code ec;
    fs::remove_all(folder / "site", ec); // pages that were removed go too
    for (const OutputFile &f : output_files(project)) {
        const fs::path target = folder / fs::u8path(f.path);
        if (!f.copy_from.empty()) {
            fs::create_directories(target.parent_path(), ec);
            if (!fs::copy_file(fs::u8path(f.copy_from), target, fs::copy_options::overwrite_existing, ec)) return f.copy_from;
        } else if (!write_text(target, f.content))
            return target.u8string();
    }
    return std::string();
}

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

wxString block_label(BlockKind k)
{
    switch (k) {
    case BlockKind::Heading: return _L("Heading");
    case BlockKind::Text: return _L("Text");
    case BlockKind::Image: return _L("Image");
    case BlockKind::Button: return _L("Button");
    case BlockKind::Divider: return _L("Divider");
    }
    return wxString();
}

constexpr BlockKind kKinds[] = {BlockKind::Heading, BlockKind::Text, BlockKind::Image, BlockKind::Button, BlockKind::Divider};

wxString block_summary(const Block &b)
{
    std::string s;
    switch (b.kind) {
    case BlockKind::Image: s = b.image.empty() ? std::string() : fs::u8path(b.image).filename().u8string(); break;
    case BlockKind::Button: s = b.text + "  >  " + b.link; break;
    case BlockKind::Divider: break;
    default: s = b.text;
    }
    std::replace(s.begin(), s.end(), '\n', ' ');
    if (s.size() > 80) s = s.substr(0, 77) + "...";
    return u8(s);
}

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
    void finish(const wxString &ok_label, bool with_cancel = true)
    {
        auto *row = new wxBoxSizer(wxHORIZONTAL);
        row->AddStretchSpacer(1);
        if (with_cancel) {
            auto *cancel = button(this, _L("Cancel"), 0);
            cancel->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { EndModal(wxID_CANCEL); });
            row->Add(cancel, 0, wxRIGHT, FromDIP(8));
        }
        auto *ok = button(this, ok_label, 0, Button::Variant::Filled);
        ok->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { EndModal(wxID_OK); });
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

// Edits one block; the controls shown depend on its kind.
class BlockDialog : public Dialog
{
public:
    BlockDialog(wxWindow *parent, const Project &project, const Block &block) : Dialog(parent, block_label(block.kind)), m_block(block)
    {
        const int w    = FromDIP(420);
        auto     *grid = new wxFlexGridSizer(2, FromDIP(8), FromDIP(12));
        grid->AddGrowableCol(1, 1);
        const auto row = [&](const wxString &label, wxWindow *control) {
            grid->Add(text(this, Label::Body_13, label), 0, wxALIGN_CENTER_VERTICAL);
            grid->Add(control, 1, wxEXPAND);
        };
        switch (block.kind) {
        case BlockKind::Heading:
            m_text_line = field(this, u8(block.text), w);
            row(_L("Heading"), m_text_line);
            break;
        case BlockKind::Text:
            m_text_area = new TextArea(this, u8(block.text), wxSize(w, FromDIP(160)), wxTE_MULTILINE);
            row(_L("Text"), m_text_area);
            body->Add(grid, 1, wxEXPAND);
            {
                auto *hint = text(this, Label::Body_12, _L("A blank line starts a new paragraph."), true);
                body->Add(hint, 0, wxTOP, FromDIP(6));
            }
            finish(_L("Save"));
            return;
        case BlockKind::Image: {
            grid->Add(text(this, Label::Body_13, _L("Picture")), 0, wxALIGN_CENTER_VERTICAL);
            auto *line = new wxBoxSizer(wxHORIZONTAL);
            m_image    = field(this, u8(block.image), w - FromDIP(110));
            auto *pick = button(this, _L("Browse..."), GlyphFolder);
            pick->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
                wxFileDialog d(this, _L("Picture"), wxString(), wxString(), _L("Pictures") + " (*.png;*.jpg;*.jpeg;*.gif;*.webp;*.svg)|*.png;*.jpg;*.jpeg;*.gif;*.webp;*.svg",
                               wxFD_OPEN | wxFD_FILE_MUST_EXIST);
                if (d.ShowModal() == wxID_OK) m_image->GetTextCtrl()->SetValue(d.GetPath());
            });
            line->Add(m_image, 1, wxRIGHT, FromDIP(8));
            line->Add(pick, 0);
            grid->Add(line, 1, wxEXPAND);
            m_text_line = field(this, u8(block.text), w);
            row(_L("Description for screen readers"), m_text_line);
            break;
        }
        case BlockKind::Button: {
            m_text_line = field(this, u8(block.text), w);
            row(_L("Label"), m_text_line);
            m_target = new ComboBox(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(w, -1), 0, nullptr, wxCB_READONLY);
            int selected = -1;
            for (const Page &p : project.pages) {
                m_target->Append(wxString::Format(_L("Page: %s"), u8(p.title)));
                m_slugs.push_back(p.slug);
                if (p.slug == block.link) selected = int(m_slugs.size()) - 1;
            }
            m_target->Append(_L("A web or mail address"));
            m_target->SetSelection(selected >= 0 ? selected : (block.link.empty() ? 0 : int(m_slugs.size())));
            row(_L("Goes to"), m_target);
            m_link = field(this, selected >= 0 ? wxString() : u8(block.link), w);
            m_link->GetTextCtrl()->SetHint("https://");
            row(_L("Address"), m_link);
            m_target->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &) { m_link->Enable(m_target->GetSelection() == int(m_slugs.size())); });
            m_link->Enable(m_target->GetSelection() == int(m_slugs.size()));
            break;
        }
        case BlockKind::Divider: break;
        }
        body->Add(grid, 1, wxEXPAND);
        finish(_L("Save"));
    }

    Block result() const
    {
        Block b = m_block;
        if (m_text_line) b.text = into_u8(field_value(m_text_line));
        if (m_text_area) b.text = into_u8(m_text_area->GetValue());
        if (m_image) b.image = into_u8(field_value(m_image));
        if (m_target) {
            const int at = m_target->GetSelection();
            b.link       = at >= 0 && at < int(m_slugs.size()) ? m_slugs[std::size_t(at)] : into_u8(field_value(m_link));
        }
        return b;
    }

private:
    Block                    m_block;
    TextInput               *m_text_line = nullptr, *m_image = nullptr, *m_link = nullptr;
    TextArea                *m_text_area = nullptr;
    ComboBox                *m_target    = nullptr;
    std::vector<std::string> m_slugs;
};

} // namespace

// ---------------------------------------------------------------- the panel

void WebAppBuilderPanel::open()
{
    if (MainFrame *frame = wxGetApp().mainframe)
        frame->open_service("web-app-builder", _L("Web app builder"), [](wxWindow *parent) { return new WebAppBuilderPanel(parent); });
}

WebAppBuilderPanel::WebAppBuilderPanel(wxWindow *parent)
    : wxPanel(parent, wxID_ANY), m_cancel(std::make_shared<std::atomic<bool>>(false)), m_alive(std::make_shared<bool>(true))
{
    SetName("web-app-builder");
    SetBackgroundColour(role(MD3::Role::Surface));
    m_windows    = VirtualDisks::find_routes().windows;
    m_project    = WebAppBuilder::new_project();
    m_saved_json = to_json(m_project);
    build();
    write_form();
    update();
}

WebAppBuilderPanel::~WebAppBuilderPanel()
{
    *m_alive = false;
    m_cancel->store(true);
}

std::string WebAppBuilderPanel::work_folder() const
{
    return (fs::u8path(data_dir()) / "web-app-builder" / fs::u8path(container_name(m_project))).u8string();
}

std::string WebAppBuilderPanel::versions_folder() const
{
    if (m_path.empty()) return std::string();
    const fs::path p = fs::u8path(m_path);
    return (p.parent_path() / fs::u8path(p.stem().u8string() + ".versions")).u8string();
}

int WebAppBuilderPanel::page_index() const
{
    return m_selected_page >= 0 && m_selected_page < int(m_project.pages.size()) ? m_selected_page : -1;
}

int WebAppBuilderPanel::block_index() const
{
    const int p = page_index();
    const int b = m_blocks->GetSelectedRow();
    return p >= 0 && b >= 0 && b < int(m_project.pages[std::size_t(p)].blocks.size()) ? b : -1;
}

void WebAppBuilderPanel::build()
{
    const int pad  = FromDIP(MD3::Metrics::active().padding);
    auto     *root = new wxBoxSizer(wxVERTICAL);

    auto *head   = new wxBoxSizer(wxHORIZONTAL);
    auto *titles = new wxBoxSizer(wxVERTICAL);
    m_title      = text(this, Label::Head_20, _L("Web app builder"));
    titles->Add(m_title, 0);
    auto *sub = text(this, Label::Body_13,
                     _L("Build a small website from pages and blocks, preview it in your browser, and deploy it in a container on this computer with a check that the right page answers."),
                     true);
    sub->Wrap(FromDIP(620));
    titles->Add(sub, 0, wxTOP, FromDIP(2));
    head->Add(titles, 1, wxALIGN_CENTER_VERTICAL);
    const auto head_button = [&](const wxString &label, std::uint32_t glyph, std::function<void()> fn, Button::Variant v) {
        auto *b = button(this, label, glyph, v);
        b->Bind(wxEVT_BUTTON, [fn](wxCommandEvent &) { fn(); });
        head->Add(b, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(6));
    };
    head_button(_L("New"), GlyphNew, [this]() { new_project(); }, Button::Variant::Text);
    head_button(_L("Open..."), GlyphOpen, [this]() { open_project(); }, Button::Variant::Text);
    head_button(_L("Versions..."), GlyphHistory, [this]() { show_versions(); }, Button::Variant::Text);
    head_button(_L("Save"), GlyphSave, [this]() { save_project(); }, Button::Variant::Outlined);
    root->Add(head, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, pad);

    auto *body = new wxBoxSizer(wxHORIZONTAL);
    const auto ops_row = [&](wxWindow *parent, wxSizer *sizer, const wxString &label, std::uint32_t glyph, std::function<void()> fn) {
        auto *b = button(parent, label, glyph);
        b->Bind(wxEVT_BUTTON, [fn](wxCommandEvent &) { fn(); });
        sizer->Add(b, 0, wxRIGHT | wxTOP, FromDIP(6));
        return b;
    };

    // Pages.
    auto *pages_col = new wxBoxSizer(wxVERTICAL);
    pages_col->Add(text(this, Label::Head_14, _L("Pages")), 0, wxBOTTOM, FromDIP(6));
    m_pages = new MD3DataViewListCtrl(this, wxID_ANY, wxDefaultPosition, wxSize(FromDIP(200), -1), wxDV_ROW_LINES | wxDV_SINGLE);
    m_pages->SetName(_L("Pages"));
    m_pages->AppendTextColumn(_L("Title"), wxDATAVIEW_CELL_INERT, FromDIP(190), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_pages->Bind(wxEVT_DATAVIEW_SELECTION_CHANGED, [this](wxDataViewEvent &) {
        const int row = m_pages->GetSelectedRow();
        if (row >= 0) {
            m_selected_page = row;
            m_source_pick->SetSelection(row); // show the page just chosen
        }
        refresh_blocks();
        refresh_sources();
    });
    pages_col->Add(m_pages, 1, wxEXPAND);
    auto *page_ops = new wxWrapSizer(wxHORIZONTAL);
    ops_row(this, page_ops, _L("Add a page..."), GlyphAdd, [this]() { add_page(); });
    ops_row(this, page_ops, _L("Rename..."), GlyphEdit, [this]() { rename_page(); });
    ops_row(this, page_ops, wxString(), GlyphUp, [this]() { move_page(-1); })->SetToolTip(_L("Move up"));
    ops_row(this, page_ops, wxString(), GlyphDown, [this]() { move_page(1); })->SetToolTip(_L("Move down"));
    ops_row(this, page_ops, wxString(), GlyphRemove, [this]() { remove_page(); })->SetToolTip(_L("Remove"));
    pages_col->Add(page_ops, 0, wxEXPAND);
    body->Add(pages_col, 2, wxEXPAND | wxRIGHT, pad);

    // Blocks of the selected page.
    auto *blocks_col = new wxBoxSizer(wxVERTICAL);
    m_blocks_title   = text(this, Label::Head_14, _L("Blocks"));
    blocks_col->Add(m_blocks_title, 0, wxBOTTOM, FromDIP(6));
    m_blocks = new MD3DataViewListCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxDV_ROW_LINES | wxDV_SINGLE);
    m_blocks->SetName(_L("Blocks"));
    m_blocks->AppendTextColumn(_L("Kind"), wxDATAVIEW_CELL_INERT, FromDIP(90), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_blocks->AppendTextColumn(_L("Content"), wxDATAVIEW_CELL_INERT, FromDIP(300), wxALIGN_LEFT, wxDATAVIEW_COL_RESIZABLE);
    m_blocks->Bind(wxEVT_DATAVIEW_ITEM_ACTIVATED, [this](wxDataViewEvent &) { edit_block(); });
    blocks_col->Add(m_blocks, 1, wxEXPAND);
    auto *block_ops = new wxWrapSizer(wxHORIZONTAL);
    m_block_kind    = new ComboBox(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(FromDIP(130), -1), 0, nullptr, wxCB_READONLY);
    for (BlockKind k : kKinds) m_block_kind->Append(block_label(k));
    m_block_kind->SetSelection(1);
    block_ops->Add(m_block_kind, 0, wxRIGHT | wxTOP | wxALIGN_CENTER_VERTICAL, FromDIP(6));
    ops_row(this, block_ops, _L("Add"), GlyphAdd, [this]() {
        const int k = m_block_kind->GetSelection();
        if (k >= 0) add_block(kKinds[k]);
    });
    ops_row(this, block_ops, _L("Edit..."), GlyphEdit, [this]() { edit_block(); });
    ops_row(this, block_ops, wxString(), GlyphUp, [this]() { move_block(-1); })->SetToolTip(_L("Move up"));
    ops_row(this, block_ops, wxString(), GlyphDown, [this]() { move_block(1); })->SetToolTip(_L("Move down"));
    ops_row(this, block_ops, wxString(), GlyphRemove, [this]() { remove_block(); })->SetToolTip(_L("Remove"));
    blocks_col->Add(block_ops, 0, wxEXPAND);
    body->Add(blocks_col, 4, wxEXPAND | wxRIGHT, pad);

    // Site, theme, deploy and the source.
    auto *side = new MD3ScrolledWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL | wxBORDER_NONE);
    side->SetBackgroundColour(GetBackgroundColour());
    side->SetScrollRate(0, FromDIP(12));
    auto     *col  = new wxBoxSizer(wxVERTICAL);
    const int w    = FromDIP(150);
    auto     *grid = new wxFlexGridSizer(2, FromDIP(8), FromDIP(12));
    grid->AddGrowableCol(1, 1);
    const auto row = [&](const wxString &label, wxWindow *control) {
        grid->Add(text(side, Label::Body_13, label), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(control, 1, wxEXPAND);
    };
    m_name = field(side, wxEmptyString, w * 2);
    row(_L("Site name"), m_name);
    m_description = field(side, wxEmptyString, w * 2);
    row(_L("Description"), m_description);
    {
        auto *line = new wxBoxSizer(wxHORIZONTAL);
        m_seed     = field(side, wxEmptyString, w);
        auto *pick = button(side, _L("Pick..."), GlyphPalette);
        pick->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
            wxColourData data;
            data.SetColour(wxColour(field_value(m_seed)));
            wxColourDialog d(this, &data);
            if (d.ShowModal() == wxID_OK) m_seed->GetTextCtrl()->SetValue(d.GetColourData().GetColour().GetAsString(wxC2S_HTML_SYNTAX));
        });
        line->Add(m_seed, 1, wxRIGHT, FromDIP(8));
        line->Add(pick, 0);
        grid->Add(text(side, Label::Body_13, _L("Theme colour")), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(line, 1, wxEXPAND);
    }
    m_dark = new ::CheckBox(side);
    row(_L("Dark theme"), m_dark);
    m_glass = new ::CheckBox(side);
    row(_L("Glass cards"), m_glass);
    m_engine = new ComboBox(side, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(w, -1), 0, nullptr, wxCB_READONLY);
    m_engine->Append("Docker");
    m_engine->Append("Podman");
    row(_L("Container engine"), m_engine);
    m_port = field(side, wxEmptyString, w);
    row(_L("Port on this computer"), m_port);
    m_container = field(side, wxEmptyString, w * 2);
    m_container->GetTextCtrl()->SetHint(_L("from the site name"));
    row(_L("Container name"), m_container);
    m_image = field(side, wxEmptyString, w * 2);
    row(_L("Web server image"), m_image);
    col->Add(grid, 0, wxEXPAND);

    m_checks = text(side, Label::Body_12, wxString(), true);
    col->Add(m_checks, 0, wxEXPAND | wxTOP, FromDIP(10));

    auto *actions = new wxWrapSizer(wxHORIZONTAL);
    const auto act = [&](const wxString &label, std::uint32_t glyph, std::function<void()> fn, Button::Variant v, bool needs_windows) {
        auto *b = button(side, label, glyph, v);
        b->Bind(wxEVT_BUTTON, [fn](wxCommandEvent &) { fn(); });
        actions->Add(b, 0, wxRIGHT | wxTOP, FromDIP(6));
        if (needs_windows) m_deploy_buttons.push_back(b);
    };
    act(_L("Preview in browser"), GlyphPreview, [this]() { preview(); }, Button::Variant::Outlined, false);
    act(_L("Deploy"), GlyphDeploy, [this]() { deploy(); }, Button::Variant::Filled, true);
    act(_L("Stop"), GlyphStop, [this]() { stop(false); }, Button::Variant::Outlined, true);
    act(_L("Remove the container..."), GlyphRemove, [this]() { stop(true); }, Button::Variant::Text, true);
    act(_L("Check"), GlyphRefresh, [this]() { check_status(); }, Button::Variant::Text, true);
    col->Add(actions, 0, wxEXPAND | wxTOP, FromDIP(6));
    m_status_label = text(side, Label::Body_12, wxString(), true);
    col->Add(m_status_label, 0, wxEXPAND | wxTOP, FromDIP(8));

    auto *source_row = new wxBoxSizer(wxHORIZONTAL);
    source_row->Add(text(side, Label::Head_14, _L("Source")), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(8));
    m_source_pick = new ComboBox(side, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(FromDIP(200), -1), 0, nullptr, wxCB_READONLY);
    m_source_pick->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &) { refresh_sources(); });
    source_row->Add(m_source_pick, 0, wxALIGN_CENTER_VERTICAL);
    source_row->AddStretchSpacer(1);
    auto *copy = button(side, _L("Copy"), GlyphCopy);
    copy->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
        if (wxTheClipboard->Open()) {
            wxTheClipboard->SetData(new wxTextDataObject(m_source->GetValue()));
            wxTheClipboard->Close();
        }
    });
    source_row->Add(copy, 0, wxALIGN_CENTER_VERTICAL);
    col->Add(source_row, 0, wxEXPAND | wxTOP, FromDIP(14));
    m_source = new TextArea(side, wxEmptyString, wxSize(FromDIP(380), FromDIP(220)), wxTE_READONLY | wxTE_DONTWRAP);
    m_source->SetMonospace(true);
    col->Add(m_source, 0, wxEXPAND | wxTOP, FromDIP(6));
    side->SetSizer(col);
    body->Add(side, 5, wxEXPAND);
    root->Add(body, 1, wxEXPAND | wxALL, pad);

    m_running_bar = new wxPanel(this);
    m_running_bar->SetBackgroundColour(role(MD3::Role::SecondaryContainer));
    auto *bar       = new wxBoxSizer(wxHORIZONTAL);
    m_running_what  = new Label(m_running_bar, Label::Head_14, wxString());
    m_cancel_button = button(m_running_bar, _L("Cancel"), GlyphCancel);
    m_cancel_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { m_cancel->store(true); });
    bar->Add(m_running_what, 1, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(10));
    bar->Add(m_cancel_button, 0, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(8));
    m_running_bar->SetSizer(bar);
    m_running_bar->Hide();
    root->Add(m_running_bar, 0, wxEXPAND);
    SetSizer(root);

    for (TextInput *t : {m_name, m_description, m_seed, m_port, m_container, m_image})
        t->GetTextCtrl()->Bind(wxEVT_TEXT, [this](wxCommandEvent &) { update(); });
    m_engine->Bind(wxEVT_COMBOBOX, [this](wxCommandEvent &) { update(); });
    for (::CheckBox *c : {m_dark, m_glass})
        c->Bind(wxEVT_TOGGLEBUTTON, [this](wxCommandEvent &e) {
            update();
            e.Skip();
        });
}

void WebAppBuilderPanel::read_form()
{
    if (m_filling) return;
    Project &p   = m_project;
    p.name        = into_u8(field_value(m_name));
    p.description = into_u8(field_value(m_description));
    p.theme.seed  = into_u8(field_value(m_seed));
    p.theme.dark  = m_dark->GetValue();
    p.theme.glass = m_glass->GetValue();
    p.deployment.engine    = m_engine->GetSelection() == 1 ? Engine::Podman : Engine::Docker;
    long port              = 0;
    p.deployment.port      = field_value(m_port).ToLong(&port) ? int(port) : 0;
    p.deployment.container = into_u8(field_value(m_container));
    p.deployment.image     = into_u8(field_value(m_image));
}

void WebAppBuilderPanel::write_form()
{
    m_filling        = true;
    const Project &p = m_project;
    m_name->GetTextCtrl()->SetValue(u8(p.name));
    m_description->GetTextCtrl()->SetValue(u8(p.description));
    m_seed->GetTextCtrl()->SetValue(u8(p.theme.seed));
    m_dark->SetValue(p.theme.dark);
    m_glass->SetValue(p.theme.glass);
    m_engine->SetSelection(p.deployment.engine == Engine::Podman ? 1 : 0);
    m_port->GetTextCtrl()->SetValue(wxString::Format("%d", p.deployment.port));
    m_container->GetTextCtrl()->SetValue(u8(p.deployment.container));
    m_image->GetTextCtrl()->SetValue(u8(p.deployment.image));
    m_filling = false;
    if (m_selected_page >= int(p.pages.size())) m_selected_page = 0;
    refresh_pages();
}

void WebAppBuilderPanel::refresh_pages()
{
    m_pages->DeleteAllItems();
    for (const Page &p : m_project.pages) {
        wxVector<wxVariant> cells;
        cells.push_back(u8(p.title) + (p.slug == "index" ? " (" + _L("home") + ")" : wxString()));
        m_pages->AppendItem(cells);
    }
    if (page_index() >= 0) m_pages->SelectRow(unsigned(m_selected_page));
    refresh_blocks();
}

void WebAppBuilderPanel::refresh_blocks()
{
    const int selected = m_blocks->GetSelectedRow();
    m_blocks->DeleteAllItems();
    const int p = page_index();
    m_blocks_title->SetLabel(p >= 0 ? wxString::Format(_L("Blocks on %s"), u8(m_project.pages[std::size_t(p)].title)) : _L("Blocks"));
    if (p < 0) return;
    const auto &blocks = m_project.pages[std::size_t(p)].blocks;
    for (const Block &b : blocks) {
        wxVector<wxVariant> cells;
        cells.push_back(block_label(b.kind));
        cells.push_back(block_summary(b));
        m_blocks->AppendItem(cells);
    }
    if (selected >= 0 && selected < int(blocks.size())) m_blocks->SelectRow(unsigned(selected));
}

void WebAppBuilderPanel::refresh_sources()
{
    // Page files first, then the stylesheet and the container files.
    const wxString chosen = m_source_pick->GetStringSelection();
    std::vector<wxString> names;
    for (const Page &p : m_project.pages) names.push_back(u8(page_file(p)));
    for (const char *n : {"styles.css", "Dockerfile", "nginx.conf", "compose.yaml"}) names.push_back(n);
    m_source_pick->Clear();
    for (const wxString &n : names) m_source_pick->Append(n);
    int at = 0;
    for (std::size_t i = 0; i < names.size(); ++i)
        if (names[i] == chosen) at = int(i);
    if (chosen.IsEmpty() && page_index() >= 0) at = m_selected_page;
    m_source_pick->SetSelection(at);
    const std::size_t pages = m_project.pages.size();
    std::string       source;
    if (std::size_t(at) < pages)
        source = page_html(m_project, std::size_t(at));
    else if (std::size_t(at) == pages)
        source = stylesheet(m_project.theme);
    else if (std::size_t(at) == pages + 1)
        source = dockerfile(m_project);
    else if (std::size_t(at) == pages + 2)
        source = nginx_conf();
    else
        source = compose_file(m_project);
    m_source->SetValue(u8(source));
}

void WebAppBuilderPanel::update()
{
    if (m_filling) return;
    read_form();
    const Validation v = validate(m_project);
    wxString         lines;
    for (const std::string &e : v.errors) lines << wxUniChar(0x2716) << " " << u8(e) << "\n";
    for (const std::string &n : v.warnings) lines << wxUniChar(0x2139) << " " << u8(n) << "\n";
    if (lines.IsEmpty()) lines = _L("Ready to preview and deploy.");
    m_checks->SetLabel(lines.Trim());
    m_checks->SetForegroundColour(v.ok() ? role(MD3::Role::OnSurfaceVariant) : role(MD3::Role::Error));
    m_checks->Wrap(FromDIP(380));
    const bool unsaved = to_json(m_project) != m_saved_json;
    wxString   title   = _L("Web app builder");
    if (!m_path.empty()) title += " - " + u8(fs::u8path(m_path).filename().u8string());
    if (unsaved) title += " *";
    m_title->SetLabel(title);
    for (Button *b : m_deploy_buttons) b->Enable(m_windows && !m_running && v.ok());
    m_status_label->SetLabel(m_windows ? u8(m_status) : _L("Deploying needs Windows with Docker Desktop or Podman Desktop. Preview works anywhere."));
    m_status_label->Wrap(FromDIP(380));
    refresh_sources();
    Layout();
}

void WebAppBuilderPanel::set_running(bool running, const wxString &what)
{
    m_running = running;
    m_running_what->SetLabel(what);
    m_cancel_button->Enable(running);
    m_running_bar->Show(running);
    update();
}

// ---------------------------------------------------------------- the project

void WebAppBuilderPanel::new_project()
{
    if (m_running) return;
    if (to_json(m_project) != m_saved_json) {
        MessageDialog ask(this, _L("Start a new site? Changes not saved in this one are lost."), _L("Web app builder"), wxYES_NO | wxNO_DEFAULT);
        if (ask.ShowModal() != wxID_YES) return;
    }
    m_project       = WebAppBuilder::new_project();
    m_saved_json    = to_json(m_project);
    m_path.clear();
    m_status.clear();
    m_selected_page = 0;
    write_form();
    update();
}

void WebAppBuilderPanel::open_project()
{
    if (m_running) return;
    wxFileDialog d(this, _L("Open a web app project"), wxString(), wxString(), _L("Web app project") + " (*.json)|*.json", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (d.ShowModal() != wxID_OK) return;
    std::string content, error;
    Project     p;
    if (!read_text(fs::u8path(into_u8(d.GetPath())), content) || !from_json(content, p, error)) {
        MessageDialog(this, wxString::Format(_L("This file is not a web app project: %s"), u8(error)), _L("Web app builder"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }
    m_project       = p;
    m_path          = into_u8(d.GetPath());
    m_saved_json    = to_json(m_project);
    m_status.clear();
    m_selected_page = 0;
    write_form();
    update();
}

void WebAppBuilderPanel::save_project()
{
    read_form();
    if (m_path.empty()) {
        wxFileDialog d(this, _L("Save the web app project"), wxString(), u8(container_name(m_project) + ".webapp.json"), _L("Web app project") + " (*.json)|*.json",
                       wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
        if (d.ShowModal() != wxID_OK) return;
        m_path = into_u8(d.GetPath());
    }
    const std::string json = to_json(m_project);
    if (!write_text(fs::u8path(m_path), json)) {
        MessageDialog(this, wxString::Format(_L("Could not save %s."), u8(m_path)), _L("Web app builder"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }
    // Keep a version when something changed since the last one.
    const fs::path  folder = fs::u8path(versions_folder());
    std::error_code ec;
    fs::create_directories(folder, ec);
    std::string newest_json;
    std::string newest;
    for (const auto &entry : fs::directory_iterator(folder, ec))
        if (entry.path().extension() == ".json" && entry.path().filename().u8string() > newest) newest = entry.path().filename().u8string();
    if (!newest.empty()) read_text(folder / fs::u8path(newest), newest_json);
    if (newest_json != json) {
        const std::time_t now = std::time(nullptr);
        std::tm           local{};
#ifdef _WIN32
        localtime_s(&local, &now);
#else
        localtime_r(&now, &local);
#endif
        write_text(folder / fs::u8path(version_file_name(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday, local.tm_hour, local.tm_min, local.tm_sec)), json);
    }
    m_saved_json = json;
    LocalTools::record_activity("container-web-app-builder", L("Saved"), m_project.name);
    update();
}

void WebAppBuilderPanel::show_versions()
{
    if (m_running) return;
    read_form();
    if (m_path.empty()) {
        MessageDialog(this, _L("Save the site first. Every save that changes something keeps a version beside the project file."), _L("Versions"),
                      wxOK | wxICON_INFORMATION)
            .ShowModal();
        return;
    }
    struct Version
    {
        std::string file;
        Project     project;
    };
    std::vector<Version> versions;
    std::error_code      ec;
    for (const auto &entry : fs::directory_iterator(fs::u8path(versions_folder()), ec)) {
        if (entry.path().extension() != ".json") continue;
        std::string content, error;
        Version     v;
        v.file = entry.path().u8string();
        if (read_text(entry.path(), content) && from_json(content, v.project, error)) versions.push_back(v);
    }
    std::sort(versions.begin(), versions.end(), [](const Version &a, const Version &b) { return a.file > b.file; });
    if (versions.empty()) {
        MessageDialog(this, _L("No versions kept yet."), _L("Versions"), wxOK | wxICON_INFORMATION).ShowModal();
        return;
    }
    Dialog d(this, _L("Versions"));
    auto  *lead = text(&d, Label::Body_13, _L("Newest first. Choose one to see how it differs from the site as it is now."), true);
    lead->Wrap(FromDIP(520));
    d.body->Add(lead, 0, wxBOTTOM, FromDIP(10));
    auto *pick = new ComboBox(&d, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(FromDIP(320), -1), 0, nullptr, wxCB_READONLY);
    for (const Version &v : versions) pick->Append(u8(fs::u8path(v.file).stem().u8string()));
    pick->SetSelection(0);
    d.body->Add(pick, 0, wxEXPAND);
    auto *changes = text(&d, Label::Body_12, wxString(), true);
    d.body->Add(changes, 0, wxEXPAND | wxTOP, FromDIP(10));
    const auto show = [&, this]() {
        const int at = pick->GetSelection();
        if (at < 0) return;
        const std::vector<std::string> lines = describe_changes(versions[std::size_t(at)].project, m_project);
        wxString                       all   = lines.empty() ? _L("The same as the site now.") : _L("Bringing it back undoes:");
        for (const std::string &l : lines) all << "\n  " << u8(l);
        changes->SetLabel(all);
        changes->Wrap(FromDIP(520));
        d.Fit();
    };
    pick->Bind(wxEVT_COMBOBOX, [show](wxCommandEvent &) { show(); });
    show();
    d.finish(_L("Bring it back"));
    if (d.ShowModal() != wxID_OK || pick->GetSelection() < 0) return;
    m_project       = versions[std::size_t(pick->GetSelection())].project;
    m_selected_page = 0;
    write_form();
    update(); // unsaved until Save, so this can be undone by opening the file again
}

void WebAppBuilderPanel::add_page()
{
    Dialog d(this, _L("Add a page"));
    auto  *title = field(&d, wxEmptyString, FromDIP(320));
    d.body->Add(text(&d, Label::Body_13, _L("Title")), 0, wxBOTTOM, FromDIP(6));
    d.body->Add(title, 0, wxEXPAND);
    d.finish(_L("Add"));
    if (d.ShowModal() != wxID_OK) return;
    Page page;
    page.title = into_u8(field_value(title));
    if (page.title.empty()) return;
    page.slug = unique_slug(m_project, page.title);
    page.blocks.push_back({BlockKind::Heading, page.title, "", ""});
    m_project.pages.push_back(page);
    m_selected_page = int(m_project.pages.size()) - 1;
    refresh_pages();
    update();
}

void WebAppBuilderPanel::rename_page()
{
    const int p = page_index();
    if (p < 0) return;
    Page  &page = m_project.pages[std::size_t(p)];
    Dialog d(this, _L("Rename the page"));
    auto  *title = field(&d, u8(page.title), FromDIP(320));
    d.body->Add(title, 0, wxEXPAND);
    auto *hint = text(&d, Label::Body_12, wxString::Format(_L("Its address stays %s, so links to it keep working."), u8(page_file(page))), true);
    d.body->Add(hint, 0, wxTOP, FromDIP(6));
    d.finish(_L("Save"));
    if (d.ShowModal() != wxID_OK || field_value(title).IsEmpty()) return;
    page.title = into_u8(field_value(title));
    refresh_pages();
    update();
}

void WebAppBuilderPanel::move_page(int by)
{
    const int p = page_index(), to = p + by;
    // The home page stays first.
    if (p <= 0 || to <= 0 || to >= int(m_project.pages.size())) return;
    std::swap(m_project.pages[std::size_t(p)], m_project.pages[std::size_t(to)]);
    m_selected_page = to;
    refresh_pages();
    update();
}

void WebAppBuilderPanel::remove_page()
{
    const int p = page_index();
    if (p < 0) return;
    if (p == 0) {
        MessageDialog(this, _L("The home page cannot be removed. Rename it or change its blocks instead."), _L("Web app builder"), wxOK | wxICON_INFORMATION).ShowModal();
        return;
    }
    MessageDialog ask(this, wxString::Format(_L("Remove the page %s and its blocks?"), u8(m_project.pages[std::size_t(p)].title)), _L("Web app builder"),
                      wxYES_NO | wxNO_DEFAULT);
    if (ask.ShowModal() != wxID_YES) return;
    m_project.pages.erase(m_project.pages.begin() + p);
    m_selected_page = std::max(0, p - 1);
    refresh_pages();
    update();
}

void WebAppBuilderPanel::add_block(BlockKind kind)
{
    const int p = page_index();
    if (p < 0) return;
    Block b;
    b.kind = kind;
    if (kind == BlockKind::Button) b.link = "index";
    if (kind != BlockKind::Divider) {
        BlockDialog d(this, m_project, b);
        if (d.ShowModal() != wxID_OK) return;
        b = d.result();
    }
    auto     &blocks = m_project.pages[std::size_t(p)].blocks;
    const int at     = block_index();
    blocks.insert(at >= 0 ? blocks.begin() + at + 1 : blocks.end(), b);
    refresh_blocks();
    m_blocks->SelectRow(unsigned(at >= 0 ? at + 1 : int(blocks.size()) - 1));
    update();
}

void WebAppBuilderPanel::edit_block()
{
    const int p = page_index(), at = block_index();
    if (p < 0 || at < 0) return;
    Block &b = m_project.pages[std::size_t(p)].blocks[std::size_t(at)];
    if (b.kind == BlockKind::Divider) return;
    BlockDialog d(this, m_project, b);
    if (d.ShowModal() != wxID_OK) return;
    b = d.result();
    refresh_blocks();
    update();
}

void WebAppBuilderPanel::move_block(int by)
{
    const int p = page_index(), at = block_index();
    if (p < 0 || at < 0) return;
    auto     &blocks = m_project.pages[std::size_t(p)].blocks;
    const int to     = at + by;
    if (to < 0 || to >= int(blocks.size())) return;
    std::swap(blocks[std::size_t(at)], blocks[std::size_t(to)]);
    m_blocks->SelectRow(unsigned(to));
    refresh_blocks();
    update();
}

void WebAppBuilderPanel::remove_block()
{
    const int p = page_index(), at = block_index();
    if (p < 0 || at < 0) return;
    auto &blocks = m_project.pages[std::size_t(p)].blocks;
    blocks.erase(blocks.begin() + at);
    refresh_blocks();
    update();
}

// ---------------------------------------------------------------- preview and deploy

void WebAppBuilderPanel::preview()
{
    read_form();
    const Validation v = validate(m_project);
    if (!v.ok()) {
        MessageDialog(this, _L("Fix the problems shown beside the site settings first."), _L("Web app builder"), wxOK | wxICON_INFORMATION).ShowModal();
        return;
    }
    const fs::path    folder  = fs::u8path(work_folder());
    const std::string problem = write_site(m_project, folder);
    if (!problem.empty()) {
        MessageDialog(this, wxString::Format(_L("Could not write the site: %s"), u8(problem)), _L("Web app builder"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }
    const std::size_t page = std::size_t(std::max(0, page_index()));
    wxLaunchDefaultBrowser(wxFileName::FileNameToURL(wxFileName(u8((folder / "site" / fs::u8path(page_file(m_project.pages[page]))).u8string()))));
    LocalTools::record_activity("container-web-app-builder", L("Previewed"), m_project.name);
}

void WebAppBuilderPanel::run(const wxString &what, const std::string &script, bool site,
                             std::function<void(bool, const std::string &, const std::string &)> after)
{
    if (m_running || !m_windows) return;
    m_cancel->store(false);
    set_running(true, what);
    const Project                      project = m_project;
    const std::string                  work    = work_folder();
    std::shared_ptr<bool>              alive   = m_alive;
    std::shared_ptr<std::atomic<bool>> cancel  = m_cancel;
    std::thread([this, project, work, script, site, after, alive, cancel]() {
        const fs::path folder = fs::u8path(work);
        std::string    problem;
        if (site) problem = write_site(project, folder);
        const fs::path file = folder / "run.ps1";
        // PowerShell 5 reads a script without a byte order mark as the local code page.
        if (problem.empty() && !write_text(file, "\xEF\xBB\xBF" + script)) problem = file.u8string();
        bool        ok = false;
        std::string json, why;
        if (!problem.empty())
            why = "could not write " + problem;
        else {
            Extensions::ProcessRequest r;
            r.folder     = folder;
            r.argv       = {"powershell.exe", "-NoProfile", "-NonInteractive", "-ExecutionPolicy", "Bypass", "-File", file.u8string()};
            r.timeout_ms = 20 * 60 * 1000;
            r.max_output = 1024 * 1024;
            r.cancel     = cancel.get();
            const Extensions::ProcessResult out = Extensions::run_process(r);
            const nlohmann::json            j   = last_json(out.output);
            ok   = out.status == Extensions::ProcessResult::Status::Exited && out.exit_code == 0 && j.is_object() && !j.empty();
            json = ok ? j.dump() : std::string();
            if (out.status == Extensions::ProcessResult::Status::Cancelled)
                why = "cancelled";
            else if (!ok)
                why = !out.start_error.empty() ? out.start_error : first_lines(out.errors.empty() ? out.output : out.errors, 6);
        }
        wxTheApp->CallAfter([this, alive, ok, json, why, after]() {
            if (!*alive) return;
            set_running(false);
            after(ok, json, why);
        });
    }).detach();
}

void WebAppBuilderPanel::deploy()
{
    read_form();
    if (!validate(m_project).ok()) return;
    const std::string name = m_project.name;
    run(_L("Building and starting the container"), deploy_script(m_project), true, [this, name](bool ok, const std::string &json, const std::string &why) {
        if (ok) {
            const nlohmann::json j = nlohmann::json::parse(json, nullptr, false);
            const std::string url  = j.is_object() ? j.value("url", std::string()) : std::string();
            m_status = into_u8(wxString::Format(_L("Running at %s. The page that answers is the one that was built."), u8(url)));
            if (!url.empty()) wxLaunchDefaultBrowser(u8(url));
        } else
            m_status = why == "cancelled" ? into_u8(_L("Deploy cancelled.")) : into_u8(wxString::Format(_L("Not deployed: %s"), u8(why)));
        LocalTools::record_activity("container-web-app-builder", L("Deployed"), name, ok ? "Done" : why == "cancelled" ? "Cancelled" : "Failed");
        update();
    });
}

void WebAppBuilderPanel::stop(bool remove)
{
    read_form();
    if (remove) {
        MessageDialog ask(this,
                          wxString::Format(_L("Stop and delete the container %s and its image? The project and its versions stay."), u8(container_name(m_project))),
                          _L("Remove the container"), wxYES_NO | wxNO_DEFAULT | wxICON_WARNING);
        if (ask.ShowModal() != wxID_YES) return;
    }
    const std::string name = m_project.name;
    run(remove ? _L("Removing the container") : _L("Stopping the container"), stop_script(m_project, remove), true,
        [this, remove, name](bool ok, const std::string &, const std::string &why) {
            m_status = ok ? into_u8(remove ? _L("The container and its image were removed.") : _L("Stopped."))
                          : into_u8(wxString::Format(_L("Did not finish: %s"), u8(why)));
            LocalTools::record_activity("container-web-app-builder", remove ? L("Removed the container") : L("Stopped"), name, ok ? "Done" : "Failed");
            update();
        });
}

void WebAppBuilderPanel::check_status()
{
    read_form();
    run(_L("Checking the container"), status_script(m_project), false, [this](bool ok, const std::string &json, const std::string &why) {
        if (!ok) {
            m_status = into_u8(wxString::Format(_L("Could not check: %s"), u8(why)));
        } else {
            const nlohmann::json j     = nlohmann::json::parse(json, nullptr, false);
            const std::string    state = j.is_object() ? j.value("state", std::string()) : std::string();
            if (state == "no-engine")
                m_status = into_u8(_L("No container engine was found. Install Docker Desktop or Podman Desktop and start it."));
            else if (state == "not-created")
                m_status = into_u8(_L("Not deployed yet."));
            else if (j.is_object() && j.value("running", false))
                m_status = into_u8(wxString::Format(_L("Running on port %d."), m_project.deployment.port));
            else
                m_status = into_u8(wxString::Format(_L("The container is %s."), u8(state)));
        }
        update();
    });
}

}}} // namespace Slic3r::GUI::WebAppBuilder
