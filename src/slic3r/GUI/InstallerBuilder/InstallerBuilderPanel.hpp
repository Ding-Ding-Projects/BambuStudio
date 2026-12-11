#ifndef slic3r_GUI_InstallerBuilder_InstallerBuilderPanel_hpp_
#define slic3r_GUI_InstallerBuilder_InstallerBuilderPanel_hpp_

// Local tools > Installer builder: describe an app once (name, version,
// publisher, the files it installs, shortcuts and file types), pick the
// formats to build (Inno Setup, WiX MSI, NSIS, portable zip), read each
// format's source as it changes, build every chosen format, and test an
// installer: a silent install into a throwaway folder, a SHA-256 check of
// every file against its source, a silent uninstall and a check that nothing
// is left. Projects save as JSON and an Inno Setup script can be opened as a
// project. The rules live in InstallerPlan; builds run without administrator
// permission, and a test of a per-machine installer asks for it once.

#include "InstallerPlan.hpp"

#include <wx/panel.h>

#include <atomic>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

class Button;
class ComboBox;
class Label;
class MD3DataViewListCtrl;
class TextArea;
class TextInput;
class CheckBox;

namespace Slic3r { namespace GUI { namespace InstallerBuilder {

class InstallerBuilderPanel : public wxPanel
{
public:
    explicit InstallerBuilderPanel(wxWindow *parent);
    ~InstallerBuilderPanel() override;
    static void open();

    // Adds dropped files and folders to the project.
    void add_sources(const std::vector<std::string> &paths);

private:
    struct Built
    {
        std::string output, sha256;
    };

    void build();
    void read_form();  // controls -> m_project
    void write_form(); // m_project -> controls
    void refresh_files();
    void refresh_types();
    void update(); // checks, preview and buttons

    void new_project();
    void open_project();
    void save_project(bool choose_path);
    void import_inno_script();
    void add_files();
    void add_folder();
    void change_target();
    void remove_file();
    void add_type();
    void remove_type();
    void build_all();
    void test_install();
    void show_results();

    void set_running(bool running, const wxString &what = wxString());
    std::string work_folder() const;

    Project                    m_project;
    std::string                m_path; // the project file, empty until saved
    std::map<Format, Built>    m_built;
    std::vector<std::string>   m_results;
    bool                       m_windows   = false;
    bool                       m_running   = false;
    bool                       m_filling   = false; // write_form is setting controls
    std::shared_ptr<std::atomic<bool>> m_cancel;
    std::shared_ptr<bool>              m_alive;

    TextInput  *m_name = nullptr, *m_version = nullptr, *m_publisher = nullptr, *m_app_id = nullptr, *m_folder = nullptr, *m_main_exe = nullptr,
               *m_license = nullptr, *m_output = nullptr;
    ComboBox   *m_scope = nullptr;
    ::CheckBox *m_start_menu = nullptr, *m_desktop = nullptr;
    std::vector<std::pair<Format, ::CheckBox *>> m_format_boxes;
    MD3DataViewListCtrl *m_files = nullptr;
    MD3DataViewListCtrl *m_types = nullptr;
    Label      *m_title   = nullptr;
    Label      *m_checks  = nullptr;
    ComboBox   *m_preview_format = nullptr;
    TextArea   *m_preview = nullptr;
    Label      *m_results_label = nullptr;
    Button     *m_build_button = nullptr;
    Button     *m_test_button  = nullptr;
    wxWindow   *m_running_bar  = nullptr;
    Label      *m_running_what = nullptr;
    Label      *m_running_step = nullptr;
    Button     *m_cancel_button = nullptr;
};

}}} // namespace Slic3r::GUI::InstallerBuilder

#endif // slic3r_GUI_InstallerBuilder_InstallerBuilderPanel_hpp_
