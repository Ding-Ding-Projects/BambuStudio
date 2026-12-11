#ifndef slic3r_GUI_WebAppBuilder_WebAppBuilderPanel_hpp_
#define slic3r_GUI_WebAppBuilder_WebAppBuilderPanel_hpp_

// Local tools > Web app builder: a small website made of pages, each a list of
// blocks (headings, text, images, buttons, dividers), with a theme from one
// seed colour and optional glass cards. Preview opens the built pages in the
// browser; Deploy builds a container with Docker or Podman, starts it on a
// port of this computer and checks that the page that answers is the one
// that was built. Projects save as JSON; every save that changes something
// keeps a version beside the project, and Versions shows what each changed
// and can bring one back. The rules live in WebAppPlan.

#include "WebAppPlan.hpp"

#include <wx/panel.h>

#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <vector>

class Button;
class CheckBox;
class ComboBox;
class Label;
class MD3DataViewListCtrl;
class TextArea;
class TextInput;

namespace Slic3r { namespace GUI { namespace WebAppBuilder {

class WebAppBuilderPanel : public wxPanel
{
public:
    explicit WebAppBuilderPanel(wxWindow *parent);
    ~WebAppBuilderPanel() override;
    static void open();

private:
    void build();
    void read_form();
    void write_form();
    void refresh_pages();
    void refresh_blocks();
    void refresh_sources();
    void update();
    int  page_index() const;
    int  block_index() const;

    void new_project();
    void open_project();
    void save_project();
    void show_versions();
    void add_page();
    void rename_page();
    void move_page(int by);
    void remove_page();
    void add_block(BlockKind kind);
    void edit_block();
    void move_block(int by);
    void remove_block();
    void preview();
    void deploy();
    void stop(bool remove);
    void check_status();

    // Runs a PowerShell script in the work folder after writing the site;
    // after receives whether it finished and its last JSON line.
    void run(const wxString &what, const std::string &script, bool write_site, std::function<void(bool, const std::string &, const std::string &)> after);
    void set_running(bool running, const wxString &what = wxString());
    std::string work_folder() const;
    std::string versions_folder() const;

    Project     m_project;
    std::string m_path;
    std::string m_saved_json; // the project as last saved or opened
    std::string m_status;     // what the last check, deploy or stop said
    int         m_selected_page = 0;
    bool        m_windows = false;
    bool        m_running = false;
    bool        m_filling = false;
    std::shared_ptr<std::atomic<bool>> m_cancel;
    std::shared_ptr<bool>              m_alive;

    Label               *m_title = nullptr;
    MD3DataViewListCtrl *m_pages = nullptr;
    MD3DataViewListCtrl *m_blocks = nullptr;
    Label               *m_blocks_title = nullptr;
    ComboBox            *m_block_kind = nullptr;
    TextInput *m_name = nullptr, *m_description = nullptr, *m_seed = nullptr, *m_port = nullptr, *m_container = nullptr, *m_image = nullptr;
    ::CheckBox *m_dark = nullptr, *m_glass = nullptr;
    ComboBox   *m_engine = nullptr;
    Label      *m_checks = nullptr;
    ComboBox   *m_source_pick = nullptr;
    TextArea   *m_source = nullptr;
    Label      *m_status_label = nullptr;
    std::vector<Button *> m_deploy_buttons;
    wxWindow   *m_running_bar = nullptr;
    Label      *m_running_what = nullptr;
    Button     *m_cancel_button = nullptr;
};

}}} // namespace Slic3r::GUI::WebAppBuilder

#endif // slic3r_GUI_WebAppBuilder_WebAppBuilderPanel_hpp_
