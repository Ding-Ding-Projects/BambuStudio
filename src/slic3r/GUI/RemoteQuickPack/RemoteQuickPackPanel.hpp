#ifndef slic3r_GUI_RemoteQuickPack_RemoteQuickPackPanel_hpp_
#define slic3r_GUI_RemoteQuickPack_RemoteQuickPackPanel_hpp_

// Local tools > Remote Quick pack: Quick pack done on a GitHub-hosted Windows
// runner. Signing in uses GitHub's device code through the GitHub CLI; the
// token stays with the CLI and is never read here. A job checks every limit
// first, shows what goes public and asks before it starts, then moves the
// folder there and the disk back encrypted, in checked parts, and deletes
// the temporary repository it made, reading back that it is gone. Jobs are
// recorded so a stopped one can be resumed or cleaned up. The rules live in
// RemotePackPlan and the encryption in RemotePackCrypto.

#include "RemotePackPlan.hpp"

#include <wx/panel.h>

#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <vector>

class Button;
class Label;
class MD3DataViewListCtrl;
class TextInput;

namespace Slic3r { namespace GUI { namespace RemoteQuickPack {

class RemoteQuickPackPanel : public wxPanel
{
public:
    explicit RemoteQuickPackPanel(wxWindow *parent);
    ~RemoteQuickPackPanel() override;
    static void open();
    // Opens the panel with a folder chosen, as Quick pack's "on GitHub instead".
    static void open_with(const std::string &folder);
    void        set_folder(const std::string &folder);

private:
    void build();
    void update();
    void refresh_jobs();
    int  job_index() const;

    void check_account();
    void sign_in();
    void sign_out();
    void browse();
    void measure();
    void start();
    void resume();
    void cancel_job();
    void delete_repo();

    void run_job(Job job);
    void store(const Job &job); // keeps and saves a job's record
    void load_jobs();
    void save_jobs() const;
    std::string jobs_path() const;
    void set_running(bool running, const wxString &what = wxString());

    std::vector<Job> m_jobs;
    std::string      m_login;   // the signed-in account, empty when none
    std::vector<std::string> m_missing_scopes;
    bool        m_have_gh = false;
    bool        m_checked = false;
    bool        m_windows = false;
    bool        m_running = false;
    std::string m_folder;
    std::uint64_t m_bytes = 0, m_files = 0;
    bool        m_measured = false;
    std::string m_status;
    std::shared_ptr<std::atomic<bool>> m_cancel;
    std::shared_ptr<bool>              m_alive;

    Label     *m_account = nullptr;
    Button    *m_sign_in = nullptr, *m_sign_out = nullptr;
    TextInput *m_path = nullptr;
    MD3DataViewListCtrl *m_limits = nullptr;
    Label     *m_summary = nullptr;
    Label     *m_public = nullptr;
    Button    *m_start = nullptr;
    MD3DataViewListCtrl *m_job_list = nullptr;
    std::vector<Button *> m_job_buttons;
    Label     *m_status_label = nullptr;
    wxWindow  *m_running_bar = nullptr;
    Label     *m_running_what = nullptr;
    Button    *m_cancel_button = nullptr;
};

}}} // namespace Slic3r::GUI::RemoteQuickPack

#endif // slic3r_GUI_RemoteQuickPack_RemoteQuickPackPanel_hpp_
