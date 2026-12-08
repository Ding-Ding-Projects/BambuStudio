#pragma once

#include "wx/wxprec.h"
#include "wx/aui/auibar.h"

#include "SelectMachine.hpp"
#include "DeviceManager.hpp"


using namespace Slic3r::GUI;

class BBLTopbar : public wxAuiToolBar
{
public:
    BBLTopbar(wxWindow* pwin, wxFrame* parent);
    BBLTopbar(wxFrame* parent);
    void Init(wxFrame *parent);
    ~BBLTopbar();
    void UpdateToolbarWidth(int width);
    void Rescale();
    void OnIconize(wxAuiToolBarEvent& event);
    void OnFullScreen(wxAuiToolBarEvent& event);
    void OnCloseFrame(wxAuiToolBarEvent& event);
    void OnTopMenuToolItem(wxAuiToolBarEvent& evt);
    void OnCalibToolItem(wxAuiToolBarEvent &evt);
    void OnMouseLeftDClock(wxMouseEvent& mouse);
    void OnMouseLeftDown(wxMouseEvent& event);
    void OnMouseLeftUp(wxMouseEvent& event);
    void OnMouseMotion(wxMouseEvent& event);
    void OnMouseCaptureLost(wxMouseCaptureLostEvent& event);
    void OnMenuClose(wxMenuEvent& event);
    void OnOpenProject(wxAuiToolBarEvent& event);
    void show_publish_button(bool show);
    void OnSaveProject(wxAuiToolBarEvent& event);
    void OnUndo(wxAuiToolBarEvent& event);
    void OnRedo(wxAuiToolBarEvent& event);
    void OnModelStoreClicked(wxAuiToolBarEvent& event);
    void OnPublishClicked(wxAuiToolBarEvent &event);
    // §3.5 / §3.7 kit title-bar chips added this wave.
    void OnHistoryChip(wxAuiToolBarEvent& event);
    void OnAppearanceButton(wxAuiToolBarEvent& event);
    // Notification centre bell: toggles the NotificationCenterPanel popover
    // anchored under the bell (docs/features/workspace/notification-center.md).
    void OnNotificationBell(wxAuiToolBarEvent& event);
    // LAN model drop indicator: opens the "Invite someone to send a model" dialog.
    void OnLanDropIndicator(wxAuiToolBarEvent& event);
    void OnLanguageSwitch(wxAuiToolBarEvent& event);
    void OnUpdateChip(wxAuiToolBarEvent& event);
    // Graphite shell search field: opens the command palette.
    void OnSearchField(wxAuiToolBarEvent& event);
    void OnPrinterChip(wxAuiToolBarEvent& event);
    // Shows the title bar update chip while a downloaded update waits for a restart.
    void SetUpdateReady(bool ready);
    // Redraws the printer switcher chip now instead of waiting for its timer.
    void RefreshPrinterChip() { refresh_printer_chip(true); }

    wxAuiToolBarItem* FindToolByCurrentPosition();

    // Tools holds the local tools that used to sit at the bottom of File.
    void SetToolsMenu(wxMenu* tools_menu);
    void SetTopMenus(wxMenu* file_menu, wxMenu* edit_menu, wxMenu* view_menu,
                     wxMenu* objects_menu, wxMenu* help_menu);
    wxMenu *GetCalibMenu();
    // Headless-driver hooks (only reached through the layout probe's command
    // channel): pop a top menu by its title, or fire the first menu item whose
    // label contains `label`. Both defer through CallAfter so the sender's
    // WM_COPYDATA returns before a popup loop or a modal dialog blocks.
    bool PopupMenuByTitle(const wxString &title);
    bool InvokeMenuItem(const wxString &label);
    void SetTitle(wxString title);
    // Live update of the wordmark beside the brand tile (user-renamable display
    // name); re-fits the project chip against the new fixed-content width.
    void SetBrandLabel(const wxString& label);
    // Redraw the brand tile from the selected app logo (the shipped tile when
    // none is chosen), e.g. after Preferences > Appearance > App logo changed.
    void RefreshBrandTile();
    // §3.5 history chip label content (branch + short head). Decorative; the
    // click always opens the real version-history backend.
    void SetHistoryInfo(const wxString& branch, const wxString& head);
    // Unread badge on the notification bell (0 hides the badge). Driven by
    // NotificationManager whenever its history changes.
    void SetNotificationUnread(int count);
    void SetMaximizedSize();
    void SetWindowSize();

    void EnableSaveItem(bool enable);
    void EnableUndoItem(bool enable);
    void EnableRedoItem(bool enable);
    void EnableUndoRedoItems();
    void DisableUndoRedoItems();

    void SaveNormalRect();

    void ShowCalibrationButton(bool show = true);

private:
    wxMenu* top_menu_for_tool(int tool_id) const;
    int measure_fixed_content_width() const;
    void update_responsive_title(int width = -1);
    // Rebuild the baked history-chip bitmaps (idle + hover) from the current
    // branch/head + theme; safe to call before the item exists.
    void rebuild_history_chip();
    /**
     * \brief Add a fixed spacer of \p dip device-independent pixels that follows DPI changes in Rescale()
     */
    void AddDipSpacer(int dip);

    wxFrame* m_frame;
    wxAuiToolBarItem* m_brand_item;
    wxAuiToolBarItem* m_file_menu_item;
    wxAuiToolBarItem* m_edit_menu_item;
    wxAuiToolBarItem* m_view_menu_item;
    wxAuiToolBarItem* m_objects_menu_item;
    wxAuiToolBarItem* m_help_menu_item;
    wxRect m_normalRect;
    wxPoint m_delta;
    wxMenu* m_file_menu;
    wxMenu* m_edit_menu;
    wxMenu* m_view_menu;
    wxMenu* m_objects_menu;
    wxMenu* m_tools_menu{nullptr};
    wxAuiToolBarItem* m_tools_menu_item{nullptr};
    wxMenu* m_help_menu;
    wxMenu m_calib_menu;
    wxAuiToolBarItem* m_title_item;
    wxAuiToolBarItem* m_account_item;
    wxAuiToolBarItem* m_model_store_item;
    wxAuiToolBarItem* m_history_item{nullptr};
    wxAuiToolBarItem* m_appearance_item{nullptr};
    wxAuiToolBarItem* m_language_item{nullptr};
    wxAuiToolBarItem* m_update_item{nullptr};
    wxAuiToolBarItem* m_update_spacer{nullptr};
    bool              m_update_ready{false};
    void apply_update_visibility();
    // Graphite shell printer switcher: the selected printer on every page, opening the
    // searchable printer list without leaving the page. Refreshed by m_printer_timer.
    wxAuiToolBarItem* m_printer_item{nullptr};
    wxWindow*         m_printer_popup{nullptr};
    wxTimer*          m_printer_timer{nullptr};
    std::string       m_printer_key;
    void refresh_printer_chip(bool force = false);
    void apply_menu_labels();
    wxAuiToolBarItem* m_search_item{nullptr};
    wxAuiToolBarItem* m_search_spacer{nullptr};
    // Starts hidden; update_responsive_title() shows it once the bar is wide enough.
    bool              m_search_shown{false};
    void apply_search_visibility();
    wxAuiToolBarItem* m_notification_item{nullptr};
    int               m_notification_unread{0};
    // The popover, created on first click and reused (hidden, never destroyed
    // while the frame lives). Held as wxWindow* to keep the panel type out of
    // this header.
    wxWindow*         m_notification_center{nullptr};
    void rebuild_notification_bell();
    // LAN model drop indicator, visible only while the option is on. wxAuiToolBar has no hidden
    // tools, so its sizer items are hidden again after every Realize (realize_with_hidden_items).
    wxAuiToolBarItem* m_lan_drop_item{nullptr};
    wxAuiToolBarItem* m_lan_drop_spacer{nullptr};
    int               m_lan_drop_listener{0};
    bool              m_lan_drop_shown{false};
    void rebuild_lan_drop_indicator();
    void apply_lan_drop_visibility();
    void realize_with_hidden_items();
    wxString          m_history_branch;
    wxString          m_history_head;

    wxAuiToolBarItem *m_publish_item;
    wxAuiToolBarItem *m_save_item;
    wxAuiToolBarItem* m_undo_item;
    wxAuiToolBarItem* m_redo_item;
    wxAuiToolBarItem* m_calib_item;
    wxAuiToolBarItem* maximize_btn;

    wxBitmap m_publish_bitmap;
    wxBitmap m_publish_disable_bitmap;

    wxBitmap maximize_bitmap;
    wxBitmap window_bitmap;

    int m_toolbar_h;
    int m_skip_popup_menu_id;
    bool m_skip_popup_calib_menu;
    wxString m_full_title;
};
