#ifndef slic3r_GUI_ProjectHistoryDialog_hpp_
#define slic3r_GUI_ProjectHistoryDialog_hpp_

#include "GUI_Utils.hpp"
#include "Bulk/BulkSelection.hpp"

#include "libslic3r/ProjectHistoryManager.hpp"

#include <filesystem>
#include <future>
#include <string>
#include <vector>

#include <wx/timer.h>

class Button;
class CollapsibleFilterBar;
class Label;
class SearchField;
class StaticBox;
class MD3ScrolledWindow;
class wxFlexGridSizer;
class wxCloseEvent;
class wxCommandEvent;
class wxDataViewEvent;
class wxDataViewListCtrl;
class wxKeyEvent;
class wxSizeEvent;
class ComboBox;
class wxTextCtrl;

namespace Slic3r::GUI {

class Plater;
class RevisionGraph;
class TabStrip;

// Presents the immutable, app-local Git history for the currently open
// project. Git work stays on ProjectHistoryManager's serialized worker; this
// dialog only polls completed futures from the UI thread.
class ProjectHistoryDialog final : public DPIDialog
{
public:
    ProjectHistoryDialog(wxWindow *parent, Plater *plater);
    ~ProjectHistoryDialog() override;

    // Transfers ownership of the temporary restored archive to the caller.
    // The caller must delete the archive after Plater has loaded it.
    std::filesystem::path release_restored_snapshot();

protected:
    void on_dpi_changed(const wxRect &suggested_rect) override;
    void on_sys_color_changed() override;

private:
    enum class PendingOperation { None, List, Restore };

    void create_ui();
    void apply_theme();
    void refresh_versions();
    // Surfaces terminally-failed / quarantined project-history snapshots kept on
    // disk, with a Retry action that re-drives them through the Plater.
    void refresh_retained_failures();
    void begin_restore();
    void poll_operation(wxTimerEvent &event);
    void finish_list(ProjectHistoryListResult result);
    void finish_restore(ProjectHistoryRestoreResult result);
    void populate_versions();
    // Report search, category, status, device, date and store filters to the collapsible bar.
    void update_active_filters();
    void update_history_status();
    void update_responsive_layout();
    void update_window_constraints(bool initialize_size);
    void set_busy(PendingOperation operation, const wxString &message);
    // Single sink for the status line: every message goes through here so the
    // wrapped label, the tooltip carrying its untruncated text and the layout
    // pass the new wrapped height needs stay in step. Callers settle the
    // foreground colour and the font first; this only sets the text.
    void set_status(const wxString &message);
    void show_empty_state();
    void show_error(const wxString &message);
    void set_view(const std::string &view);
    void submit_search();
    void populate_searches();
    void compare_selection();
    void pin_selection();
    void rerun_search();
    void delete_search();
    void clear_searches();
    void update_selection();
    void cleanup_restore_temp();

    // Bulk selection over commit ids (survives filtering and reloads). The
    // list control's own selection is mirrored into m_bulk on every change and
    // re-applied to the visible rows after every populate.
    std::string bulk_id(std::size_t index) const;
    std::size_t bulk_index(const std::string &id) const;
    std::vector<std::string> visible_ids() const;
    std::vector<std::string> loaded_ids() const;
    std::vector<std::string> selected_ids_in_order() const;
    void sync_bulk_from_list();
    void apply_bulk_to_list();
    void select_visible();
    void select_all_loaded();
    void invert_selection();
    void update_bulk_controls();
    void bulk_export();
    void bulk_label();
    void notify(const wxString &text);
    void on_char_hook(wxKeyEvent &event);

    void on_refresh(wxCommandEvent &event);
    void on_export(wxCommandEvent &event);
    void on_retry_failures(wxCommandEvent &event);
    void on_restore(wxCommandEvent &event);
    void on_close_button(wxCommandEvent &event);
    void on_close_window(wxCloseEvent &event);
    void on_selection_changed(wxDataViewEvent &event);
    void on_item_activated(wxDataViewEvent &event);
    void on_load_all(wxCommandEvent &event);
    void on_size(wxSizeEvent &event);

    std::filesystem::path make_restore_destination();
    static wxString        format_timestamp(const std::chrono::system_clock::time_point &timestamp);
    static wxString        format_size(std::uint64_t bytes);
    static wxString        display_message(const std::string &message);

private:
    Plater                        *m_plater{nullptr};
    ProjectHistoryManager        *m_manager{nullptr};
    std::filesystem::path         m_project_identity;
    std::vector<ProjectHistoryVersion> m_versions;
    struct Origin {
        std::string category, name, device, status, detail;
        std::filesystem::path identity;
        ProjectHistoryManager *manager{nullptr};
    };
    struct Aggregate { ProjectHistoryListResult project; std::vector<ProjectHistoryVersion> versions; std::vector<Origin> origins; };
    std::vector<Origin> m_origins;
    std::future<Aggregate> m_aggregate_future;
    std::future<wxString> m_compare_future;
    std::string m_view{"timeline"}, m_selected_id, m_compare_id, m_restore_category, m_restore_identity, m_selected_store;
    std::size_t m_compare_index{0};
    std::vector<std::string> m_search_ids;
    ComboBox *m_category_filter{nullptr}, *m_status_filter{nullptr}, *m_store_filter{nullptr};
    wxTextCtrl *m_device_filter{nullptr}, *m_detail{nullptr};
    RevisionGraph *m_graph{nullptr};
    TabStrip *m_view_tabs{nullptr};
    wxTextCtrl *m_from_filter{nullptr}, *m_to_filter{nullptr};
    Button *m_submit_button{nullptr}, *m_compare_button{nullptr}, *m_pin_button{nullptr}, *m_rerun_button{nullptr}, *m_delete_button{nullptr}, *m_clear_button{nullptr};

    std::future<ProjectHistoryListResult>    m_list_future;
    std::future<ProjectHistoryRestoreResult> m_restore_future;
    wxTimer                                  m_poll_timer;
    PendingOperation                         m_pending{PendingOperation::None};

    std::filesystem::path m_restore_temp_dir;
    std::filesystem::path m_restored_snapshot;
    bool                  m_show_all{false};
    bool                  m_list_truncated{false};

    Label                  *m_title_label{nullptr};
    Label                  *m_subtitle_label{nullptr};
    Label                  *m_project_label{nullptr};
    Label                  *m_status_label{nullptr};
    Label                  *m_safety_label{nullptr};
    Label                  *m_failure_title_label{nullptr};
    Label                  *m_failure_detail_label{nullptr};
    StaticBox              *m_info_card{nullptr};
    StaticBox              *m_failure_card{nullptr};
    StaticBox              *m_list_card{nullptr};
    MD3ScrolledWindow      *m_content_scroll{nullptr};
    wxFlexGridSizer        *m_filter_grid{nullptr};
    CollapsibleFilterBar   *m_filters{nullptr};
    SearchField            *m_search_field{nullptr};
    wxDataViewListCtrl     *m_version_list{nullptr};
    // View-row -> m_versions index for the current (possibly filtered) list.
    std::vector<std::size_t> m_filtered_rows;
    Bulk::BulkSelection<std::string> m_bulk;
    bool                    m_syncing_selection{false};
    Label                  *m_bulk_counts_label{nullptr};
    Button                 *m_select_visible_button{nullptr};
    Button                 *m_select_all_button{nullptr};
    Button                 *m_invert_button{nullptr};
    Button                 *m_bulk_export_button{nullptr};
    Button                 *m_label_button{nullptr};
    Button                 *m_refresh_button{nullptr};
    Button                 *m_export_button{nullptr};
    Button                 *m_load_all_button{nullptr};
    Button                 *m_retry_failures_button{nullptr};
#ifdef _WIN32
    Button                 *m_publish_button{nullptr};
    std::filesystem::path   m_publish_store;
#endif
    Button                 *m_restore_button{nullptr};
    Button                 *m_close_button{nullptr};
};

} // namespace Slic3r::GUI

#endif // slic3r_GUI_ProjectHistoryDialog_hpp_
