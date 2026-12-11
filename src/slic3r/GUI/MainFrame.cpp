#include "slic3r/GUI/SliceMotion.hpp"
#include <wx/wrapsizer.h>
#include "HumanDate.hpp"
#include "MainFrame.hpp"
#include "WorkflowPrintPanel.hpp"
#include "Export/ExportDatasets.hpp"
#include "Export/ExportDialog.hpp"
#include "libslic3r/GCode/GCodeProcessor.hpp"
#include "GLToolbar.hpp"
#include <wx/panel.h>
#include <wx/notebook.h>
#include <wx/listbook.h>
#include <wx/simplebook.h>
#include <wx/icon.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/menu.h>
#include <wx/progdlg.h>
#include <wx/textentry.h>
#include <wx/tooltip.h>
#include <wx/glcanvas.h>
#include <wx/filename.h>
#include <wx/filesys.h>

#include <wx/webview.h>
#include <wx/debug.h>
#include <wx/filedlg.h>
#include <wx/filepicker.h>

#include <boost/algorithm/string/predicate.hpp>
#include <boost/property_tree/ptree.hpp>
#include <boost/nowide/fstream.hpp>
#include <nlohmann/json.hpp>
#ifdef _WIN32
#include "../../browser_handoff/Protocol.hpp"
#endif
#include <boost/nowide/convert.hpp>

#include "libslic3r/Print.hpp"
#include "libslic3r/Polygon.hpp"
#include "libslic3r/SLAPrint.hpp"
#include "libslic3r/PresetBundle.hpp"
#include "libslic3r/AppConfig.hpp"
#include "libslic3r/Thread.hpp"

#include "Tab.hpp"
#include "ProgressStatusBar.hpp"
#include "3DScene.hpp"
#include "ParamsDialog.hpp"
#include "UserPresetsDialog.hpp"
#include "PrintHostDialogs.hpp"
#include "wxExtensions.hpp"
#include "GUI_ObjectList.hpp"
#include "Mouse3DController.hpp"
//#include "RemovableDriveManager.hpp"
#include "InstanceCheck.hpp"
#include "I18N.hpp"
#include "GLCanvas3D.hpp"
#include "Plater.hpp"
#include "ProjectHistoryDialog.hpp"
#include "ChangelogDialog.hpp"
#include "ConfigProfilesDialog.hpp"
#include "CommandPalette.hpp"
#include "DocsBrowserDialog.hpp"
#include "CommandPaletteIndex.hpp"
#include "ModelCreator/ModelCreatorDialog.hpp"
#include "Appearance/AppearanceEditorPopover.hpp"
#include "AppLogo/LogoRender.hpp"
#include "FilamentScanner.hpp"
#include "SmartHomeDialog.hpp"
#include "Melody/MelodyCreatorDialog.hpp"
#include "LanModelDrop/LanModelDropStation.hpp"
#include "WebViewDialog.hpp"
#include "../Utils/Process.hpp"
#include "../Utils/ExternalEditor.hpp"
#include "format.hpp"
// BBS
#include "PartPlate.hpp"
#include "Preferences.hpp"
#include "VocabularyDrop.hpp"
#include "Widgets/ProgressDialog.hpp"
#include "Widgets/Button.hpp"
#include "Widgets/MD3Menu.hpp"
#include "Widgets/Label.hpp"
#include "Widgets/StateColor.hpp"
#include "Widgets/MaterialIcon.hpp"
#include "BindDialog.hpp"
#include "../Utils/MacDarkMode.hpp"
#include "../Utils/MacUtils.hpp"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <filesystem>
#include <mutex>
#include <string_view>
#include <thread>

#include "GUI_App.hpp"
#include "NetworkPlugin/NetworkPluginInstaller.hpp"
#include "libslic3r/PerfTrace.hpp"
#include "UnsavedChangesDialog.hpp"
#include "MsgDialog.hpp"
#include "Notebook.hpp"
// BBS: session file-tabs
#include "ProjectTabBar.hpp"
#include "WorkspacePanel.hpp"
#include "libslic3r/Utils.hpp"
#include <boost/filesystem.hpp>
#include <atomic>
#include <filesystem>
#include "GUI_Factories.hpp"
#include "GUI_ObjectList.hpp"
#include "NotificationManager.hpp"
#include "MarkdownTip.hpp"
#include "ParamTooltip.hpp"
#include "NetworkTestDialog.hpp"
#include "ConfigWizard.hpp"
#include "Widgets/WebView.hpp"
#include "OllamaSuite/OllamaSuiteDialog.hpp"
#include "LocalConverter/LocalConverterPanel.hpp"
#include "Base64Toolkit/Base64ToolkitPanel.hpp"
#include "Extensions/ExtensionRuntime.hpp"
#include "LiveCharts/LiveChartsPanel.hpp"
#include "ViewTools/SnapGrid.hpp"
#include "Drawing/DrawingPanel.hpp"
#include "VirtualDisks/VirtualDisksPanel.hpp"
#include "VirtualMachines/VirtualMachinesPanel.hpp"
#include "InstallerBuilder/InstallerBuilderPanel.hpp"
#include "WebAppBuilder/WebAppBuilderPanel.hpp"
#include "RemoteQuickPack/RemoteQuickPackPanel.hpp"
#include "GameServers/ServersPanel.hpp"
#include "ElementLocks/LockService.hpp"
#include "AttentionModes/AttentionService.hpp"
#include "SetupWizard/SetupWizardDialog.hpp"
#include "FeatureServices/PackageReceipts.hpp"
#include "FeatureServices/ServiceWorkspace.hpp"
#include "FeatureServices/SurfaceRegistry.hpp"
#include "FeatureServices/ScheduledPreferences.hpp"
#include "FeatureServices/LocalSecurityServices.hpp"
#include "Documentation/OfflineDocumentation.hpp"
#include "StatusHub/StatusHubPanel.hpp"
#include "libslic3r/StatusHub/StatusHubService.hpp"
#include <wx/stdpaths.h>
#include "DailyTips.hpp"
#include "FilamentGroupPopup.hpp"
#include "FilamentMapDialog.hpp"

#include "DeviceCore/DevManager.h"
#include "DeviceManager.hpp"
#include "DeviceTab/RackColdPullDialog.hpp"
#include "slic3r/GUI/DeviceWeb/DeviceWebPage.hpp"

#ifdef _WIN32
#include <dbt.h>
#include <shlobj.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <wtsapi32.h>
#pragma comment(lib, "wtsapi32.lib")
#endif // _WIN32
#include <slic3r/GUI/CreatePresetsDialog.hpp>
#include "libslic3r/Log.hpp"
#include "FeatureFinder/FeatureCommands.hpp"
#include "FeatureFinder/FeatureFinderPanel.hpp"
#include "FeatureFinder/LocalToolsHubPanel.hpp"
#include "MultiSlice/MultiSliceDialog.hpp"
#include "libslic3r/Utils.hpp"


namespace Slic3r {
namespace GUI {

void MainFrame::show_update_build_progress()
{
    wxDialog dialog(this, wxID_ANY, _L("Upcoming update progress"), wxDefaultPosition,
                    FromDIP(wxSize(720, 560)), wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER);
    const wxFileName page(from_u8(resources_dir()) + "/web/update-progress/index.html");
    const wxString url = wxFileSystem::FileNameToURL(page) + "?language=" + wxGetApp().current_local_web_language();
#ifdef __WXMSW__
    const auto backend = wxWebViewBackendEdge;
#else
    const auto backend = wxWebViewBackendDefault;
#endif
    auto* viewer = wxWebView::New(&dialog, wxID_ANY, url, wxDefaultPosition, wxDefaultSize, backend);
    if (!viewer || !page.FileExists()) {
        MessageDialog(this, _L("The update progress view is unavailable."), dialog.GetTitle(), wxOK).ShowModal();
        return;
    }
    viewer->EnableContextMenu(false);
    viewer->Bind(wxEVT_WEBVIEW_NAVIGATING, [url](wxWebViewEvent& event) {
        if (event.GetURL() == url) return;
        event.Veto();
        if (event.GetURL() == "https://github.com/Ding-Ding-Projects/BambuStudio/releases/latest")
            wxLaunchDefaultBrowser(event.GetURL());
    });
    auto* layout = new wxBoxSizer(wxVERTICAL);
    layout->Add(viewer, 1, wxEXPAND);
    dialog.SetSizer(layout);
    dialog.CentreOnParent();
    dialog.ShowModal();
}


wxDEFINE_EVENT(EVT_SELECT_TAB, wxCommandEvent);
wxDEFINE_EVENT(EVT_HTTP_ERROR, wxCommandEvent);
wxDEFINE_EVENT(EVT_USER_LOGIN, wxCommandEvent);
wxDEFINE_EVENT(EVT_USER_LOGIN_HANDLE, wxCommandEvent);
wxDEFINE_EVENT(EVT_CHECK_PRIVACY_VER, wxCommandEvent);
wxDEFINE_EVENT(EVT_CHECK_PRIVACY_SHOW, wxCommandEvent);
wxDEFINE_EVENT(EVT_SHOW_IP_DIALOG, wxCommandEvent);
wxDEFINE_EVENT(EVT_UPDATE_MACHINE_LIST, wxCommandEvent);
wxDEFINE_EVENT(EVT_UPDATE_PRESET_CB, SimpleEvent);



// BBS: backup
wxDEFINE_EVENT(EVT_BACKUP_POST, wxCommandEvent);
wxDEFINE_EVENT(EVT_LOAD_URL, wxCommandEvent);
wxDEFINE_EVENT(EVT_LOAD_PRINTER_URL, wxCommandEvent);

static bool is_text_entry_focused()
{
    for (wxWindow *window = wxWindow::FindFocus(); window != nullptr; window = window->GetParent())
        if (dynamic_cast<wxTextEntry *>(window) != nullptr)
            return true;

    return false;
}

static bool should_skip_fit_camera_shortcut(Plater *plater)
{
    if (is_text_entry_focused())
        return true;

    if (wxGetApp().imgui()->want_text_input())
        return true;

    if (!plater)
        return false;

    auto is_gizmo_running = [](GLCanvas3D *canvas) {
        return canvas && canvas->get_gizmos_manager().is_running();
    };

    return is_gizmo_running(plater->get_view3D_canvas3D()) ||
           is_gizmo_running(plater->get_assmeble_canvas3D()) ||
           is_gizmo_running(plater->get_current_canvas3D());
}

static bool should_block_window_resize_for_assembly(Plater *plater)
{
    GLCanvas3D *canvas = plater ? plater->get_assmeble_canvas3D() : nullptr;
    return canvas && canvas->is_assembly_play_or_export_mode();
}

enum class ERescaleTarget
{
    Mainframe,
    SettingsDialog
};

#ifdef __APPLE__
class BambuStudioTaskBarIcon : public wxTaskBarIcon
{
public:
    BambuStudioTaskBarIcon(wxTaskBarIconType iconType = wxTBI_DEFAULT_TYPE) : wxTaskBarIcon(iconType) {}
    wxMenu *CreatePopupMenu() override {
        wxMenu *menu = new wxMenu;
        if (wxGetApp().app_config->get("single_instance") == "false") {
            // Only allow opening a new PrusaSlicer instance on OSX if "single_instance" is disabled,
            // as starting new instances would interfere with the locking mechanism of "single_instance" support.
            append_menu_item(menu, wxID_ANY, _L("New Window"), _L("Open a new window"),
            [](wxCommandEvent&) { start_new_slicer(); }, "", nullptr);
        }
//        append_menu_item(menu, wxID_ANY, _L("G-code Viewer") + dots, _L("Open G-code Viewer"),
//            [](wxCommandEvent&) { start_new_gcodeviewer_open_file(); }, "", nullptr);
        return menu;
    }
};
/*class GCodeViewerTaskBarIcon : public wxTaskBarIcon
{
public:
    GCodeViewerTaskBarIcon(wxTaskBarIconType iconType = wxTBI_DEFAULT_TYPE) : wxTaskBarIcon(iconType) {}
    wxMenu *CreatePopupMenu() override {
        wxMenu *menu = new wxMenu;
        append_menu_item(menu, wxID_ANY, _L("Open PrusaSlicer"), _L("Open a new PrusaSlicer"),
            [](wxCommandEvent&) { start_new_slicer(nullptr, true); }, "", nullptr);
        //append_menu_item(menu, wxID_ANY, _L("G-code Viewer") + dots, _L("Open new G-code Viewer"),
        //    [](wxCommandEvent&) { start_new_gcodeviewer_open_file(); }, "", nullptr);
        return menu;
    }
};*/
#endif // __APPLE__

// Load the icon either from the exe, or from the ico file.
static wxIcon main_frame_icon(GUI_App::EAppMode app_mode)
{
#if _WIN32
    std::wstring path(size_t(MAX_PATH), wchar_t(0));
    int len = int(::GetModuleFileName(nullptr, path.data(), MAX_PATH));
    if (len > 0 && len < MAX_PATH) {
        path.erase(path.begin() + len, path.end());
        //BBS: remove GCodeViewer as seperate APP logic
        /*if (app_mode == GUI_App::EAppMode::GCodeViewer) {
            // Only in case the slicer was started with --gcodeviewer parameter try to load the icon from prusa-gcodeviewer.exe
            // Otherwise load it from the exe.
            for (const std::wstring_view exe_name : { std::wstring_view(L"prusa-slicer.exe"), std::wstring_view(L"prusa-slicer-console.exe") })
                if (boost::iends_with(path, exe_name)) {
                    path.erase(path.end() - exe_name.size(), path.end());
                    path += L"prusa-gcodeviewer.exe";
                    break;
                }
        }*/
    }
    return wxIcon(path, wxBITMAP_TYPE_ICO);
#else // _WIN32
    return wxIcon(Slic3r::var("BambuStudio_128px.png"), wxBITMAP_TYPE_PNG);
#endif // _WIN32
}

// BBS
#ifndef __APPLE__
#define BORDERLESS_FRAME_STYLE (wxRESIZE_BORDER | wxMINIMIZE_BOX | wxMAXIMIZE_BOX | wxCLOSE_BOX)
#else
#define BORDERLESS_FRAME_STYLE (wxMINIMIZE_BOX | wxMAXIMIZE_BOX | wxCLOSE_BOX)
#endif

wxDEFINE_EVENT(EVT_SYNC_CLOUD_PRESET,     SimpleEvent);

// Accelerator prefix for menu labels. This is initialized while the DLL loads,
// before any catalog exists, so translating it here never changed the result
// and only ran the translation service during static initialization. Keep the
// untranslated literal: menu accelerators expect "Ctrl+", not a localized form.
static const wxString ctrl = wxS("Ctrl+");

MainFrame::MainFrame() :
DPIFrame(NULL, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, BORDERLESS_FRAME_STYLE, "mainframe")
    // BBS
    , m_recent_projects(18)
    , m_settings_dialog(this)
{
    PERF_TRACE("startup.creating_main_window");

    // DiffPresetDialog / PrintHostQueueDialog are created on first use (see
    // diff_dialog() / printhost_queue_dlg()) so startup skips dual PresetBundle
    // copies and queue-dialog UI build.

#ifdef __WXOSX__
    set_miniaturizable(GetHandle());
    // set_miniaturizable() 把标题栏设成透明，会踩到 macOS 27.2 的 AppKit bug，必须紧跟着装上双击缩放的hook
    install_titlebar_zoom_workaround(GetHandle());
#endif

#ifdef _WIN32
    // Enable DWM hardware-accelerated compositing for this borderless window.
    // Without this, dragging the window by the title bar causes lag because
    // DWM can't efficiently composite a frameless window during drag.
    MARGINS margins = {0, 0, 0, 1};
    DwmExtendFrameIntoClientArea((HWND)GetHandle(), &margins);

    // Lock / unlock notices, logged in MSWWindowProc to place display changes on a timeline.
    if (!::WTSRegisterSessionNotification((HWND)GetHandle(), NOTIFY_FOR_THIS_SESSION))
        BOOST_LOG_TRIVIAL(warning) << KV(log_key::ret, ::GetLastError()) << "session notification register failed";

    // Starting point for the DPI changes logged later.
    // The screen DC gives the system DPI; GetDpiForSystem does not exist before Windows 10 and stops the exe loading.
    HDC       screen_dc  = ::GetDC(nullptr);
    const int system_dpi = ::GetDeviceCaps(screen_dc, LOGPIXELSY);
    ::ReleaseDC(nullptr, screen_dc);
    BOOST_LOG_TRIVIAL(info) << "display at start window_dpi=" << GetDPI().y << " system_dpi=" << system_dpi
                            << " scale=" << scale_factor() << " em=" << em_unit() << " monitors=" << ::GetSystemMetrics(SM_CMONITORS);
#endif

    if (!wxGetApp().app_config->has("user_mode")) {
        wxGetApp().app_config->set("user_mode", "simple");
        wxGetApp().app_config->set_bool("developer_mode", false);
        wxGetApp().app_config->save();
    }

    wxGetApp().app_config->set_bool("internal_developer_mode", false);

    wxString max_recent_count_str = wxGetApp().app_config->get("max_recent_count");
    long max_recent_count = 18;
    if (max_recent_count_str.ToLong(&max_recent_count))
        set_max_recent_count((int)max_recent_count);

    // BBS
    m_recent_projects.SetMenuPathStyle(wxFH_PATH_SHOW_ALWAYS);
    MarkdownTip::Recreate(this);

    // Fonts were created by the DPIFrame constructor for the monitor, on which the window opened.
    wxGetApp().update_fonts(this);

    // Paint the frame's own client area with the caption surface. Any region a
    // child does not cover (e.g. the caption row while the topbar catches up
    // with an external resize) otherwise shows the stock wxFrame APPWORKSPACE
    // grey — which the dark remap turns into a light #94959f band to the right
    // of the window controls in dark mode.
    SetBackgroundColour(StateColor::semantic(MD3::Role::SurfaceContainerLow));

#ifndef __APPLE__
    m_topbar         = new BBLTopbar(this);
    FeatureFinder::Commands::instance().add("preferences", []() { wxGetApp().open_preferences(); });
    FeatureFinder::Commands::instance().add("notification-centre", [this]() {
        if (m_topbar == nullptr) return;
        wxAuiToolBarEvent event;
        m_topbar->OnNotificationBell(event);
    });
#else
    // custom dock menu items
    m_taskbar_icon = std::make_unique<BambuStudioTaskBarIcon>(wxTBI_DOCK);

    // custom topbar
    auto panel_topbar = new wxPanel(this, wxID_ANY);
    // Title-bar surface role (matches BBLTopbar's SurfaceContainerLow background).
    panel_topbar->SetBackgroundColour(StateColor::semantic(MD3::Role::SurfaceContainerLow));
    auto sizer_tobar = new wxBoxSizer(wxVERTICAL);
    panel_topbar->SetSizer(sizer_tobar);
    panel_topbar->Layout();
#endif

    //wxAuiToolBar* toolbar = new wxAuiToolBar();
/*
#ifndef __WXOSX__ // Don't call SetFont under OSX to avoid name cutting in ObjectList
    this->SetFont(this->normal_font());
#endif
    // Font is already set in DPIFrame constructor
*/

#ifdef __APPLE__
	m_reset_title_text_colour_timer = new wxTimer();
	m_reset_title_text_colour_timer->SetOwner(this);
	Bind(wxEVT_TIMER, [this](auto& e) {
		set_title_colour_after_set_title(GetHandle());
		m_reset_title_text_colour_timer->Stop();
	});
	this->Bind(wxEVT_FULLSCREEN, [this](wxFullScreenEvent& e) {
		set_tag_when_enter_full_screen(e.IsFullScreen());
		if (!e.IsFullScreen()) {
            if (m_reset_title_text_colour_timer) {
                m_reset_title_text_colour_timer->Stop();
                m_reset_title_text_colour_timer->Start(500);
            }
            m_mac_fullscreen = false;
        } else {
            m_mac_fullscreen = true;
        }
        auto int_event = new IntEvent(EVT_NOTICE_FULL_SCREEN_CHANGED, e.IsFullScreen() ? 1 : 0);
        wxQueueEvent(wxGetApp().plater(), int_event);
		e.Skip();
	});
#endif

#ifdef __APPLE__
    // Initialize the docker task bar icon.
    switch (wxGetApp().get_app_mode()) {
    default:
    case GUI_App::EAppMode::Editor:
        m_taskbar_icon = std::make_unique<BambuStudioTaskBarIcon>(wxTBI_DOCK);
        m_taskbar_icon->SetIcon(wxIcon(Slic3r::var("BambuStudio-mac_256px.ico"), wxBITMAP_TYPE_ICO), "BambuStudio");
        break;
    case GUI_App::EAppMode::GCodeViewer:
        break;
    }
#endif // __APPLE__

    // The selected app logo, or the icon from the exe / the ico file.
    apply_app_logo_icon();

    // initialize tabpanel and menubar
    {
        PERF_TRACE("startup.mainframe.init_tabpanel");
        init_tabpanel();
    }
    {
        PERF_TRACE("startup.mainframe.menubar");
        if (wxGetApp().is_gcode_viewer())
            init_menubar_as_gcodeviewer();
        else
            init_menubar_as_editor();
    }

    // ONE frame-level accelerator table. wxWindow::SetAcceleratorTable()
    // replaces, it does not merge: the palette chord used to be installed in
    // its own one-entry table and silently wiped the Ctrl+Numpad tab chords.
    // Every frame accelerator now comes from PaletteIndex::main_frame_accelerators()
    // (tests/command_palette asserts the numpad entries and Ctrl+Shift+F
    // coexist in that list).
    {
        const std::vector<wxAcceleratorEntry> entries = PaletteIndex::main_frame_accelerators();
        SetAcceleratorTable(wxAcceleratorTable(static_cast<int>(entries.size()), entries.data()));

        // Ctrl+Numpad1..6 fake the Ctrl+1..6 window-menu chords on Windows:
        // select workspace tab N-1 when that page exists.
        for (int n = 1; n <= PaletteIndex::kNumpadTabCount; ++n) {
            const size_t tab = static_cast<size_t>(n - 1);
            Bind(wxEVT_MENU, [this, tab](wxCommandEvent &) {
                if (m_tabpanel != nullptr && tab < m_tabpanel->GetPageCount())
                    select_tab(tab);
            }, PaletteIndex::kNumpadTabBaseId + n - 1);
        }

        // Ctrl+Shift+F opens the command palette from anywhere in the frame:
        // one searchable surface over every menu command, workspace tab,
        // Preferences setting, documentation article and the quick-settings
        // rows (theme / density / accent).
        Bind(wxEVT_MENU, [this](wxCommandEvent &) { CommandPalette::ShowPalette(this); },
             PaletteIndex::kPaletteCommandId);
        Bind(wxEVT_MENU, [this](wxCommandEvent &) { DocsBrowserDialog::ShowArticle(this); },
             PaletteIndex::kDocsCommandId);
        // Ctrl+Shift+E opens the per-element appearance editor beside the
        // focused control; the chord lives in the same single table.
        Bind(wxEVT_MENU, [](wxCommandEvent &) { AppearanceEditor::open_for_focused(); },
             PaletteIndex::kAppearanceEditorCommandId);
    }

    // BBS
    //wxAcceleratorEntry entries[13];
    //int index = 0;
    //entries[index++].Set(wxACCEL_CTRL, (int)'N', wxID_HIGHEST + wxID_NEW);
    //entries[index++].Set(wxACCEL_CTRL, (int)'O', wxID_HIGHEST + wxID_OPEN);
    //entries[index++].Set(wxACCEL_CTRL, (int)'S', wxID_HIGHEST + wxID_SAVE);
    //entries[index++].Set(wxACCEL_CTRL | wxACCEL_SHIFT, (int)'S', wxID_HIGHEST + wxID_SAVEAS);
    //entries[index++].Set(wxACCEL_CTRL, (int)'X', wxID_HIGHEST + wxID_CUT);
    ////entries[index++].Set(wxACCEL_CTRL, (int)'I', wxID_HIGHEST + wxID_ADD);
    //entries[index++].Set(wxACCEL_CTRL, (int)'A', wxID_HIGHEST + wxID_SELECTALL);
    //entries[index++].Set(wxACCEL_NORMAL, (int)27 /* escape */, wxID_HIGHEST + wxID_CANCEL);
    //entries[index++].Set(wxACCEL_CTRL, (int)'Z', wxID_HIGHEST + wxID_UNDO);
    //entries[index++].Set(wxACCEL_CTRL, (int)'Y', wxID_HIGHEST + wxID_REDO);
    //entries[index++].Set(wxACCEL_CTRL, (int)'C', wxID_HIGHEST + wxID_COPY);
    //entries[index++].Set(wxACCEL_CTRL, (int)'V', wxID_HIGHEST + wxID_PASTE);
    //entries[index++].Set(wxACCEL_CTRL, (int)'P', wxID_HIGHEST + wxID_PREFERENCES);
    //entries[index++].Set(wxACCEL_CTRL, (int)'I', wxID_HIGHEST + wxID_FILE6);
    //wxAcceleratorTable accel(sizeof(entries) / sizeof(entries[0]), entries);
    //SetAcceleratorTable(accel);

    //Bind(wxEVT_MENU, [this](wxCommandEvent&) { m_plater->new_project(); }, wxID_HIGHEST + wxID_NEW);
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) { m_plater->load_project(); }, wxID_HIGHEST + wxID_OPEN);
    //// BBS: close save project
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) { if (m_plater) m_plater->save_project(); }, wxID_HIGHEST + wxID_SAVE);
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) { if (m_plater) m_plater->save_project(true); }, wxID_HIGHEST + wxID_SAVEAS);
    ////Bind(wxEVT_MENU, [this](wxCommandEvent&) { if (m_plater) m_plater->add_model(); }, wxID_HIGHEST + wxID_ADD);
    ////Bind(wxEVT_MENU, [this](wxCommandEvent&) { m_plater->remove_selected(); }, wxID_HIGHEST + wxID_DELETE);
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) {
    //        if (!can_add_models())
    //            return;
    //        if (m_plater) {
    //            m_plater->add_model();
    //        }
    //    }, wxID_HIGHEST + wxID_FILE6);
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) { m_plater->select_all(); }, wxID_HIGHEST + wxID_SELECTALL);
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) { m_plater->deselect_all(); }, wxID_HIGHEST + wxID_CANCEL);
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) {
    //    if (m_plater->is_view3D_shown())
    //        m_plater->undo();
    //    }, wxID_HIGHEST + wxID_UNDO);
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) {
    //    if (m_plater->is_view3D_shown())
    //        m_plater->redo();
    //    }, wxID_HIGHEST + wxID_REDO);
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) { m_plater->copy_selection_to_clipboard(); }, wxID_HIGHEST + wxID_COPY);
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) { m_plater->paste_from_clipboard(); }, wxID_HIGHEST + wxID_PASTE);
    //Bind(wxEVT_MENU, [this](wxCommandEvent&) { m_plater->cut_selection_to_clipboard(); }, wxID_HIGHEST + wxID_CUT);
    Bind(wxEVT_SIZE, [this](wxSizeEvent&) {
            BOOST_LOG_TRIVIAL(trace) << "mainframe: size changed, is maximized = " << this->IsMaximized();
#ifndef __APPLE__
            if (this->IsMaximized()) {
                m_topbar->SetWindowSize();
            } else {
                m_topbar->SetMaximizedSize();
            }
            // Keep the caption row spanning the full client width even when the
            // early-outs below skip the frame Layout() (assembly view block /
            // interactive-resize throttle). A stale-width topbar left a light
            // unpainted band right of the window controls in dark captures.
            if (m_topbar) {
                const int client_w = GetClientSize().GetWidth();
                if (client_w > 0 && m_topbar->GetSize().GetWidth() != client_w)
                    m_topbar->UpdateToolbarWidth(client_w);
            }
#endif
        if (should_block_window_resize_for_assembly(m_plater))
            return;

#ifdef _WIN32
        if (m_is_in_move_or_resize) {
            ULONGLONG now = GetTickCount64();
            if (now - m_last_resize_layout_ms < 33) {
                // Throttling the full layout keeps the 3D views cheap while dragging, but the
                // topbar cannot be skipped: it is a child window, so a stale (still wider) topbar
                // keeps its window controls and title laid out past the frame's client area, where
                // they are clipped away - leaving what looks like empty space where the buttons were.
                if (m_topbar) m_topbar->UpdateToolbarWidth(GetClientSize().GetWidth());
                return;
            }
            m_last_resize_layout_ms = now;
        }
#endif
        Refresh();
        Layout();
        wxQueueEvent(wxGetApp().plater(), new SimpleEvent(EVT_NOTICE_CHILDE_SIZE_CHANGED));
        });

    //BBS
    Bind(EVT_SELECT_TAB, [this](wxCommandEvent&evt) {
        TabPosition pos = (TabPosition)evt.GetInt();
        m_tabpanel->SetSelection(pos);
    });

    Bind(EVT_SYNC_CLOUD_PRESET, &MainFrame::on_select_default_preset, this);

//    Bind(wxEVT_MENU,
//        [this](wxCommandEvent&)
//        {
//            PreferencesDialog dlg(this);
//            dlg.ShowModal();
//#if ENABLE_GCODE_LINES_ID_IN_H_SLIDER
//            if (dlg.seq_top_layer_only_changed() || dlg.seq_seq_top_gcode_indices_changed())
//#else
//            if (dlg.seq_top_layer_only_changed())
//#endif // ENABLE_GCODE_LINES_ID_IN_H_SLIDER
//                plater()->refresh_print();
//        }, wxID_HIGHEST + wxID_PREFERENCES);


    // set default tooltip timer in msec
    // SetAutoPop supposedly accepts long integers but some bug doesn't allow for larger values
    // (SetAutoPop is not available on GTK.)
    wxToolTip::SetAutoPop(32767);

    m_loaded = true;

    // initialize layout
    m_main_sizer = new wxBoxSizer(wxVERTICAL);
    wxSizer* sizer = new wxBoxSizer(wxVERTICAL);
#ifndef __APPLE__
     sizer->Add(m_topbar, 0, wxEXPAND);
#else
     sizer->Add(panel_topbar, 0, wxEXPAND);
#endif // __WINDOWS__

    // BBS: session file-tabs. The project bar lives in the top-level frame sizer,
    // BETWEEN the title bar and the workspace tabs, so the layout reads
    // title-bar -> project-tabs -> workspace-tabs -> canvas.
    m_project_tabbar = new ProjectTabBar(this);
    Bind(EVT_PROJECT_TAB_SWITCH, [this](wxCommandEvent& e) { switch_project_tab(e.GetInt()); });
    Bind(EVT_PROJECT_TAB_CLOSE,  [this](wxCommandEvent& e) { close_project_tab(e.GetInt()); });
    Bind(EVT_PROJECT_TAB_NEW,    [this](wxCommandEvent&)   { new_project_tab(); });
    // Dock host: the strip and the workspace share one box sizer whose
    // orientation follows the strip's dock edge (top by default; left/right
    // turn it into a side rail beside the workspace).
    m_project_dock_sizer = new wxBoxSizer(wxVERTICAL);
    sizer->Add(m_project_dock_sizer, 1, wxEXPAND);
    Bind(EVT_TABSTRIP_DOCK_CHANGED, [this](wxCommandEvent& e) {
        if (e.GetEventObject() == m_project_tabbar) {
            place_project_tabbar();
            Layout();
        }
    });

    // Restore persisted tab entries; seed a single tab for the current (Untitled)
    // project when none were restored so single-tab use behaves exactly like today.
    m_project_tabbar->LoadFromConfig();
    if (m_project_tabbar->Count() == 0) {
        const wxString cur_file  = m_plater ? m_plater->get_project_filename(".3mf") : wxString();
        wxString       cur_title = m_plater ? m_plater->get_project_name() : wxString();
        if (cur_title.IsEmpty())
            cur_title = _L("Untitled");
        m_project_tabbar->AddTab(into_u8(cur_file), cur_title, /*activate=*/true);
    } else if (m_project_tabbar->GetActive() < 0) {
        m_project_tabbar->SetActive(0);
    }
    // Defer the first activation (loading the active tab's document) until the frame
    // and canvases are realized and the app finished its own startup file loading.
    CallAfter([this]() { reconcile_initial_project_tab(); });

    place_project_tabbar();
    SetSizerAndFit(sizer);
    // initialize layout from config
    update_layout();
    sizer->SetSizeHints(this);
    // Panels without their own drop target (Home, Device, Settings) pass drops up
    // to the frame, so a vocabulary file can be dropped anywhere on the window.
    SetDropTarget(VocabularyDrop::create_drop_target(this));

#ifdef WIN32
    // SetMaximize already position window at left/top corner, even if Windows Task Bar is at left side.
    // Not known why, but fix it here
    this->Bind(wxEVT_MAXIMIZE, [this](auto &e) {
        wxDisplay display(this);
        auto pos = display.GetClientArea().GetPosition();
        HWND      hWnd = GetHandle();
        RECT      borderThickness;
        get_window_frame_for_dpi(hWnd, GetWindowLongPtr(hWnd, GWL_STYLE), borderThickness);
        Move(pos + wxPoint{borderThickness.left, borderThickness.top});
        e.Skip();
    });
#endif // WIN32
    // BBS
    Fit();

    const wxSize min_size = wxGetApp().get_min_size(); //wxSize(76*wxGetApp().em_unit(), 49*wxGetApp().em_unit());

    SetMinSize(min_size/*wxSize(760, 490)*/);
    SetSize(wxSize(FromDIP(1200), FromDIP(800)));

    Layout();

    update_title();

    // declare events
    Bind(wxEVT_CLOSE_WINDOW, [this](wxCloseEvent& event) {
        BOOST_LOG_TRIVIAL(info) << "mainframe received close_widow event";
        // A restart asked for by the "update is ready" notification only stands for a close that goes
        // all the way through. It is taken here and handed back once every check below has passed (or
        // when the project page replays the close), so a cancelled prompt leaves no restart behind
        // for a later, unrelated quit.
        const bool restart_after_update = wxGetApp().take_restart_after_update();
        if (event.CanVeto() && m_plater->get_view3D_canvas3D()->get_gizmos_manager().is_in_editing_mode(true)) {
            // prevents to open the save dirty project dialog
            event.Veto();
            BOOST_LOG_TRIVIAL(info) << "cancelled by gizmo in editing";
            return;
        }

        //BBS:
        //if (event.CanVeto() && !wxGetApp().check_and_save_current_preset_changes(_L("Application is closing"), _L("Closing Application while some presets are modified."))) {
        //    event.Veto();
        //    return;
        //}
        // Runs before close_with_confirm() so that a save triggered from here marks
        // the plater dirty in time for the "save project" prompt to pick it up.
        if (event.CanVeto() && !confirm_project_page_can_leave([this, restart_after_update] {
                // The page answers later and replays the close: the request goes with it.
                if (restart_after_update)
                    wxGetApp().set_restart_after_update(true);
                Close();
            })) {
            event.Veto();
            BOOST_LOG_TRIVIAL(info) << "cancelled or deferred by the project page";
            return;
        }

        auto check = [](bool yes_or_no) {
            if (yes_or_no)
                return true;
            return wxGetApp().check_and_save_current_preset_changes(_L("Application is closing"), _L("Closing Application while some presets are modified."));
        };

        // BBS: close save project
        int result;
        if (((result = m_plater->close_with_confirm(check, event.CanVeto())) == wxID_CANCEL) && event.CanVeto()) {
            event.Veto();
            BOOST_LOG_TRIVIAL(info) << "cancelled by close_with_confirm selection";
            return;
        }
        if (event.CanVeto() && !wxGetApp().check_print_host_queue()) {
            event.Veto();
            return;
        }
        if (GLCanvas3D *canvas = m_plater->get_assmeble_canvas3D()) {
            canvas->close_project_and_save_assembly_steps_tree();
        }

    #if 0 // BBS
        //if (m_plater != nullptr) {
        //    int saved_project = m_plater->save_project_if_dirty(_L("Closing Application. Current project is modified."));
        //    if (saved_project == wxID_CANCEL) {
        //        event.Veto();
        //        return;
        //    }
        //    // check unsaved changes only if project wasn't saved
        //    else if (plater()->is_project_dirty() && saved_project == wxID_NO && event.CanVeto() &&
        //             (plater()->is_presets_dirty() && !wxGetApp().check_and_save_current_preset_changes(_L("Application is closing"), _L("Closing Application while some presets are modified.")))) {
        //        event.Veto();
        //        return;
        //    }
        //}
    #endif

        try {
            NetworkAgent* agent = GUI::wxGetApp().getAgent();
            if (agent) {
                json j;

                auto get_value = [&agent](const std::string& name) -> std::string {
                    std::string value = "";
                    agent->track_get_property(name, value);
                    if (value == "")
                        value = "0";

                    return value;
                };

                j["auto_orient"] = get_value("auto_orient");
                j["auto_arrange"] = get_value("auto_arrange");
                j["split_to_objects"] = get_value("split_to_objects");
                j["split_to_part"] = get_value("split_to_part");
                j["custom_height"] = get_value("custom_height");
                j["move"] = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::Move));
                j["rotate"] = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::Rotate));
                j["scale"] = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::Scale));
                j["flatten"] = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::Flatten));
                j["cut"] = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::Cut));
                j["meshboolean"] = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::MeshBoolean));
                j["custom_support"] = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::FdmSupports));
                j["custom_fuzzyskin"]      = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::FuzzySkin));
                j["custom_seam"] = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::Seam));
                j["text_shape"] = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::Text));
                j["measure"]            = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::Measure));
                j["assembly"]               = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::Assembly));
                j["color_painting"] = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::MmuSegmentation));
                j["brimears"]            = get_value(GLGizmosManager::convert_gizmo_type_to_string(GLGizmosManager::EType::BrimEars));
                j["assembly_view"] = get_value("assembly_view");
                j["assembly_view_export_pdf"] = get_value("assembly_view_export_pdf");
                j["assembly_view_export_markdown"] = get_value("assembly_view_export_markdown");
                j["assembly_view_export_mp4"] = get_value("assembly_view_export_mp4");

                agent->track_event("key_func", j.dump());

                j.clear();
                j["auto_arrange_duration"] = get_value("arrange_duration");
                j["custom_height_duration"] = get_value("layersediting_duration");
                j["move_duration"] = get_value("Move_duration");
                j["rotate_duration"] = get_value("Rotate_duration");
                j["scale_duration"] = get_value("Scale_duration");
                j["flatten_duration"] = get_value("Lay on face_duration");
                j["cut_duration"] = get_value("Cut_duration");
                j["brimears_duration"]         = get_value("Brimears_duration");
                j["meshboolean_duration"] = get_value("Mesh Boolean_duration");
                j["custom_support_duration"] = get_value("Supports Painting_duration");
                j["custom_seam_duration"] = get_value("Seam painting_duration");
                j["text_shape_duration"] = get_value("Text shape_duration");
                j["color_painting_duration"] = get_value("Color Painting_duration");
                j["fuzzyskin_painting_duration"] = get_value("FuzzySkin Painting_duration");
                j["assembly_duration"]         = get_value("Assemble_duration");
                j["measure_duration"]         = get_value("Measure_duration");
                j["assembly_view_duration"] = get_value("assembly_view_duration");

                agent->track_event("key_func_duration", j.dump());

                j.clear();
                j["default_menu"] = get_value("default_menu");
                j["object_menu"] = get_value("object_menu");
                j["part_menu"] = get_value("part_menu");
                j["multi_selection_menu"] = get_value("multi_selection_menu");
                j["plate_menu"] = get_value("plate_menu");
                j["assemble_object_menu"] = get_value("assemble_object_menu");
                j["assemble_multi_selection_menu"] = get_value("assemble_multi_selection_menu");
                agent->track_event("menu_click", j.dump());

                j.clear();
                j["device_page"] = get_value("select_device_page");
                j["status"] = get_value("status");
                j["sd_card"] = get_value("sd_card");
                j["HMS"] = get_value("HMS");
                j["update"] = get_value("update");
                agent->track_event("device_ctrl", j.dump());
            }
        }
        catch (...) {
            BOOST_LOG_TRIVIAL(warning) << current_exception_message();
        }

        MarkdownTip::ExitTip();

        // Plater::reset() tears down every ObjectList node. An open cell editor (e.g. the plate name
        // being renamed) still refers to one of them through the renderer's own item, and shutdown()'s
        // Show(false) kill-focuses that editor, which reads the item back. Close the editor here, while
        // the node it points at is still alive.
        if (ObjectList* obj_list = wxGetApp().obj_list())
            obj_list->cancel_item_editing();

        m_plater->reset();
        this->shutdown();
        // propagate event

        wxGetApp().remove_mall_system_dialog();
        // Every check has passed and the frame is going away: the restart, if one was asked for, stands.
        if (restart_after_update)
            wxGetApp().set_restart_after_update(true);
        event.Skip();
        BOOST_LOG_TRIVIAL(info) << "mainframe finished process close_widow event";
    });

    //FIXME it seems this method is not called on application start-up, at least not on Windows. Why?
    // The same applies to wxEVT_CREATE, it is not being called on startup on Windows.
    Bind(wxEVT_ACTIVATE, [this](wxActivateEvent& event) {
        if (m_plater != nullptr && event.GetActive())
            m_plater->on_activate();
        event.Skip();
    });

// OSX specific issue:
// When we move application between Retina and non-Retina displays, The legend on a canvas doesn't redraw
// So, redraw explicitly canvas, when application is moved
//FIXME maybe this is useful for __WXGTK3__ as well?
#if __APPLE__
    Bind(wxEVT_MOVE, [](wxMoveEvent& event) {
        wxGetApp().plater()->get_current_canvas3D()->set_as_dirty();
        wxGetApp().plater()->get_current_canvas3D()->request_extra_frame();
        event.Skip();
    });
#endif

    update_ui_from_settings();    // FIXME (?)

    if (m_plater != nullptr) {
        // BBS
        update_slice_print_status(eEventSliceUpdate, true, true);

        // BBS: backup project
        if (wxGetApp().app_config->get("backup_switch") == "true") {
            std::string backup_interval;
            if (!wxGetApp().app_config->get("app", "backup_interval", backup_interval))
                backup_interval = "10";
            Slic3r::set_backup_interval(boost::lexical_cast<long>(backup_interval));
        } else {
            Slic3r::set_backup_interval(0);
        }
        Slic3r::set_backup_callback([this](int action) {
            if (action == 0) {
                wxPostEvent(this, wxCommandEvent(EVT_BACKUP_POST));
            }
            else if (action == 1) {
                if (!m_plater->up_to_date(false, true)) {
                    m_plater->export_3mf(m_plater->model().get_backup_path() + "/.3mf", SaveStrategy::Backup);
                    m_plater->up_to_date(true, true);
                }
            }
         });
        Bind(EVT_BACKUP_POST, [](wxCommandEvent& e) {
            Slic3r::run_backup_ui_tasks();
            });
;    }
    this->Bind(wxEVT_CHAR_HOOK, [this](wxKeyEvent &evt) {
        const int key_code = evt.GetKeyCode();
#ifdef __APPLE__
        if (evt.CmdDown() && (evt.GetKeyCode() == 'H')) {
            // Pass Cmd+H through to the macOS application menu so the
            // standard "Hide BambuStudio" action fires.  Without evt.Skip()
            // wxEVT_CHAR_HOOK consumes the event and macOS never sees it.
            evt.Skip();
            return;
        }
        if (evt.CmdDown() && !evt.ShiftDown() && (evt.GetKeyCode() == 'M')) {
            this->Iconize();
            return;
        }
        if (evt.CmdDown() && evt.GetKeyCode() == 'Q') { wxPostEvent(this, wxCloseEvent(wxEVT_CLOSE_WINDOW)); return;}
        if (evt.CmdDown() && evt.RawControlDown() && evt.GetKeyCode() == 'F') {
            EnableFullScreenView(true);
            if (IsFullScreen()) {
                ShowFullScreen(false);
            } else {
                ShowFullScreen(true);
            }
            return;}
#endif
        // on_action_slice_plate already switches to the Preview tab via select_view_3D("Preview").
        // Do NOT also SetSelection(tpPreview) here: that posts a second preview-enter event whose
        // do_reslice would run the version-policy guard a second time (double dialog on a blocked version).
        if (evt.CmdDown() && evt.GetKeyCode() == 'R') {
            if (wxGetApp().check_slice_version_policy() && m_slice_enable) {
                wxGetApp().plater()->update(true, true);
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_SLICE_PLATE));
                if (m_tabpanel && m_tabpanel->GetSelection() != (int) tpPreview) {
                    m_tabpanel->ChangeSelection(tpPreview);
                    m_last_selected_tab = tpPreview;
                }
            }
            return;
        }
        if (evt.CmdDown() && evt.ShiftDown() && evt.GetKeyCode() == 'G') {
            m_plater->apply_background_progress();
            m_print_enable = get_enable_print_status();
            m_print_btn->Enable(m_print_enable);
            update_workflow_print_summary();
            if (m_print_enable) {
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_PRINT_PLATE));
            }
            evt.Skip();
            return;
        }
        else if (evt.CmdDown() && evt.GetKeyCode() == 'G') { if (can_export_gcode()) { wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_EXPORT_SLICED_FILE)); } evt.Skip(); return; }
        if (evt.CmdDown() && evt.GetKeyCode() == 'J') { printhost_queue_dlg()->Show(); return; }
        if (evt.CmdDown() && evt.GetKeyCode() == 'N') { new_project_tab(); return;}
        if (evt.CmdDown() && evt.GetKeyCode() == 'O') { open_project_tab(); return;}
        if (evt.CmdDown() && evt.ShiftDown() && evt.GetKeyCode() == 'S') { if (can_save_as()) m_plater->save_project(true); return;}
        else if (evt.CmdDown() && evt.GetKeyCode() == 'S') { if (can_save()) save_project(); return;}
        if (evt.CmdDown() && evt.GetKeyCode() == 'F') {
            if (m_plater && (m_tabpanel->GetSelection() == TabPosition::tp3DEditor || m_tabpanel->GetSelection() == TabPosition::tpPreview)) {
                m_plater->sidebar().can_search();
            }
        }
#ifdef __APPLE__
        if (evt.CmdDown() && evt.GetKeyCode() == ',')
#else
        if (evt.CmdDown() && evt.GetKeyCode() == 'P')
#endif
        {
            PreferencesDialog dlg(this);
            dlg.ShowModal();
#if ENABLE_GCODE_LINES_ID_IN_H_SLIDER
            if (dlg.seq_top_layer_only_changed() || dlg.seq_seq_top_gcode_indices_changed())
#else
            if (dlg.seq_top_layer_only_changed())
#endif // ENABLE_GCODE_LINES_ID_IN_H_SLIDER
                plater()->refresh_print();

            // Refresh recent list if time format changed
            if (dlg.use_12h_time_format_changed() && m_webview) {
                wxGetApp().CallAfter([this]() {
                    if (m_webview) {
                        m_webview->SendRecentList(-1);
                    }
                });
            }
            return;
        }

        if (evt.CmdDown() && evt.GetKeyCode() == 'I') {
            if (!can_add_models()) return;
            if (m_plater) { m_plater->add_file(); }
            return;
        }

        if (!evt.HasAnyModifiers() && (evt.GetKeyCode() == 'Z' || evt.GetKeyCode() == 'z')) {
            if (!should_skip_fit_camera_shortcut(m_plater))
                view_zoom_to_fit();
            else
                evt.Skip();
            return;
        }

        // The single-letter scene shortcuts (gizmos, arrange, auto-orient, labels) are dispatched from
        // GLCanvas3D::on_char and GLGizmosManager::on_char, which both listen to wxEVT_CHAR. A CJK input
        // method in native mode claims plain character keys, so the WM_CHAR those events are built from
        // never arrives and none of the shortcuts fire. wxEVT_CHAR_HOOK still carries the raw key, so
        // rebuild the wxEVT_CHAR from it and hand it to the focused canvas. Consuming the hook event also
        // keeps TranslateMessage from running, hence no duplicate when no input method is in the way -- but
        // it suppresses wxEVT_KEY_DOWN as well, so the preview stays out of this: its one-layer mode reads
        // a plain L from Preview::update_layers_slider_from_canvas, which listens to wxEVT_KEY_DOWN.
        if (key_code >= 'A' && key_code <= 'Z' && !evt.CmdDown() && m_plater != nullptr &&
            !m_plater->is_preview_shown() && !wxGetApp().imgui()->want_text_input()) {
            GLCanvas3D *canvas = m_plater->get_current_canvas3D();
            auto *target = canvas != nullptr ? (wxWindow *) canvas->get_wxglcanvas() : nullptr;
            if (target != nullptr && target == wxWindow::FindFocus()) {
                wxKeyEvent e(evt);
                e.SetEventType(wxEVT_CHAR);
                e.SetEventObject(target);
                wxPostEvent(target, e);
                return;
            }
        }

        // Pass 3D view preset shortcuts directly to the current canvas. (Only 0-7 currently used but reserve 8 & 9 anyway.)
        if (evt.CmdDown() && ((key_code >= '0' && key_code <= '9') || (key_code >= WXK_NUMPAD0 && key_code <= WXK_NUMPAD9)) && m_plater) {
            if (auto *canvas = m_plater->canvas3D()) {
                if (auto *target = (wxWindow*)canvas->get_wxglcanvas()) {
                    wxKeyEvent e(evt);
                    e.SetEventType(wxEVT_KEY_UP);
                    e.SetEventObject(target);
                    wxPostEvent(target, e);
                }
            }
            return;
        }

        evt.Skip();
    });

    Bind(wxEVT_SHOW, [this](wxShowEvent &evt) {
        DeviceManager *manger = wxGetApp().getDeviceManager();
        if (manger) {
            evt.IsShown() ? manger->start_refresher() : manger->stop_refresher();
        }
    });
    Bind(wxEVT_IDLE, ([this](wxIdleEvent &e) {
             if (m_topbar && m_plater) {
                 m_topbar->EnableSaveItem(can_save());
                 m_topbar->EnableUndoItem(m_plater->can_undo());
                 m_topbar->EnableRedoItem(m_plater->can_redo());
             }
             // Keep the unsaved-changes "*" in the title in sync on all platforms (#9987).
             if (m_plater)
                 update_title();
         }));
#ifdef _MSW_DARK_MODE
    wxGetApp().UpdateDarkUIWin(this);
#endif // _MSW_DARK_MODE

    wxGetApp().persist_window_geometry(this, true);
    wxGetApp().persist_window_geometry(&m_settings_dialog, true);
}

#ifdef __WIN32__
// Orca: Fix maximized window overlaps taskbar when taskbar auto hide is enabled (#8085)
// Adopted from https://gist.github.com/MortenChristiansen/6463580
static void AdjustWorkingAreaForAutoHide(const HWND hWnd, MINMAXINFO *mmi)
{
    const auto taskbarHwnd = FindWindowA("Shell_TrayWnd", nullptr);
    if (!taskbarHwnd) { return; }
    const auto monitorContainingApplication = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONULL);
    const auto monitorWithTaskbarOnIt       = MonitorFromWindow(taskbarHwnd, MONITOR_DEFAULTTONULL);
    if (monitorContainingApplication != monitorWithTaskbarOnIt) { return; }
    APPBARDATA abd;
    abd.cbSize = sizeof(APPBARDATA);
    abd.hWnd   = taskbarHwnd;

    // Find if task bar has auto-hide enabled
    const auto uState = (UINT) SHAppBarMessage(ABM_GETSTATE, &abd);
    if ((uState & ABS_AUTOHIDE) != ABS_AUTOHIDE) { return; }

    RECT borderThickness;
    get_window_frame_for_dpi(hWnd, GetWindowLongPtr(hWnd, GWL_STYLE) & ~WS_CAPTION, borderThickness);

    // Determine taskbar position
    SHAppBarMessage(ABM_GETTASKBARPOS, &abd);
    const auto &rc = abd.rc;
    if (rc.top == rc.left && rc.bottom > rc.right) {
        // Left
        const auto offset = borderThickness.left + 2;
        mmi->ptMaxPosition.x += offset;
        mmi->ptMaxTrackSize.x -= offset;
        mmi->ptMaxSize.x -= offset;
    } else if (rc.top == rc.left && rc.bottom < rc.right) {
        // Top
        const auto offset = borderThickness.top + 2;
        mmi->ptMaxPosition.y += offset;
        mmi->ptMaxTrackSize.y -= offset;
        mmi->ptMaxSize.y -= offset;
    } else if (rc.top > rc.left) {
        // Bottom
        const auto offset = borderThickness.bottom + 2;
        mmi->ptMaxSize.y -= offset;
        mmi->ptMaxTrackSize.y -= offset;
    } else {
        // Right
        const auto offset = borderThickness.right + 2;
        mmi->ptMaxSize.x -= offset;
        mmi->ptMaxTrackSize.x -= offset;
    }
}

// Constrain the maximized size/position to the monitor work area. This frame is borderless
// (no wxCAPTION), so Windows defaults ptMaxSize/ptMaxPosition to the whole monitor - covering
// the taskbar. wxWidgets' HandleGetMinMaxInfo only touches the track size, never ptMaxSize, so
// without this a plain Maximize() (e.g. the startup restore in window_pos_restore, which does not
// go through the topbar maximize button) leaves the taskbar hidden until the first restore.
static void ClampMaxToWorkArea(const HWND hWnd, MINMAXINFO *mmi)
{
    const auto monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    if (!monitor) { return; }
    MONITORINFO mi;
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfo(monitor, &mi)) { return; }
    const RECT &work      = mi.rcWork;      // excludes a normal (non-auto-hide) taskbar
    const RECT &monitorRc = mi.rcMonitor;

    // WM_NCCALCSIZE above does NOT return 0 when maximized, so DefWindowProc still subtracts the
    // maximized non-client frame from the client area. If ptMaxSize were exactly the work area, the
    // visible client would end up shorter/narrower by that frame. Grow ptMaxSize by the frame so the
    // client fills the work area, and shift ptMaxPosition by the same amount to keep it aligned - the
    // off-screen overhang is clipped to the monitor by Windows, matching BBLTopbar::OnFullScreen.
    RECT frame;
    get_window_frame_for_dpi(hWnd, GetWindowLongPtr(hWnd, GWL_STYLE), frame);

    mmi->ptMaxPosition.x = (work.left - monitorRc.left) + frame.left;
    mmi->ptMaxPosition.y = (work.top - monitorRc.top) + frame.top;
    mmi->ptMaxSize.x     = (work.right - work.left) + (frame.right - frame.left);
    mmi->ptMaxSize.y     = (work.bottom - work.top) + (frame.bottom - frame.top);
}

/**
 * \brief Log the system messages that can change the window DPI or layout
 *
 * These come rarely (lock, sleep, monitor plug, scale change), so each one is logged.
 * They give the timeline for layout that breaks after the screen is locked.
 */
void MainFrame::log_display_message(WXUINT nMsg, WXWPARAM wParam, WXLPARAM lParam)
{
    switch (nMsg) {
    case WM_DPICHANGED: {
        const RECT *rc = reinterpret_cast<const RECT *>(lParam);
        // Windows already reports the new DPI for the window here; the old one is in the "DPI changed" log.
        BOOST_LOG_TRIVIAL(info) << "WM_DPICHANGED window_dpi=" << GetDPI().y << " new_dpi=" << HIWORD(wParam)
                                << " suggested=" << rc->left << "," << rc->top << " " << rc->right - rc->left << "x" << rc->bottom - rc->top
                                << " client=" << GetClientSize().x << "x" << GetClientSize().y;
        break;
    }
    case WM_DISPLAYCHANGE:
        BOOST_LOG_TRIVIAL(info) << "WM_DISPLAYCHANGE " << LOWORD(lParam) << "x" << HIWORD(lParam) << " bpp=" << wParam
                                << " window_dpi=" << GetDPI().y << " monitors=" << ::GetSystemMetrics(SM_CMONITORS);
        break;
    case WM_SETTINGCHANGE:
        BOOST_LOG_TRIVIAL(info) << "WM_SETTINGCHANGE action=" << wParam;
        break;
    case WM_WTSSESSION_CHANGE: {
        const char *name = "other";
        switch (wParam) {
        case WTS_SESSION_LOCK: name = "lock"; break;
        case WTS_SESSION_UNLOCK: name = "unlock"; break;
        case WTS_CONSOLE_CONNECT: name = "console_connect"; break;
        case WTS_CONSOLE_DISCONNECT: name = "console_disconnect"; break;
        case WTS_REMOTE_CONNECT: name = "remote_connect"; break;
        case WTS_REMOTE_DISCONNECT: name = "remote_disconnect"; break;
        }
        BOOST_LOG_TRIVIAL(info) << "WM_WTSSESSION_CHANGE " << name << " code=" << wParam << " window_dpi=" << GetDPI().y;
        break;
    }
    case WM_POWERBROADCAST:
        // PBT_POWERSETTINGCHANGE repeats often and is not useful here.
        if (wParam != PBT_POWERSETTINGCHANGE)
            BOOST_LOG_TRIVIAL(info) << "WM_POWERBROADCAST event=" << wParam << " (4=suspend 7=resume 18=auto resume)";
        break;
    }
}

WXLRESULT MainFrame::MSWWindowProc(WXUINT nMsg, WXWPARAM wParam, WXLPARAM lParam)
{
    if (nMsg == WM_COPYDATA && lParam) {
        const auto *data = reinterpret_cast<const COPYDATASTRUCT *>(lParam);
        if (data->dwData == BrowserHandoff::message_id) {
            if (!plater() || IsBeingDeleted() || !data->lpData || !data->cbData || data->cbData > BrowserHandoff::max_message)
                return 0;
            try {
                const char *bytes = static_cast<const char *>(data->lpData);
                const auto request = nlohmann::json::parse(bytes, bytes + data->cbData);
                if (!BrowserHandoff::valid_capture(request))
                    return 0;
                const bool queued = plater()->request_model_download(wxString::FromUTF8(request.at("url").get_ref<const std::string &>().c_str()) +
                    "&name=" + wxString::FromUTF8(request.at("fileName").get_ref<const std::string &>().c_str()));
                return queued ? BrowserHandoff::message_id : 0;
            } catch (const std::exception &) {
                return 0;
            }
        }
    }
    /* When we have a custom titlebar in the window, we don't need the non-client area of a normal window
     * to be painted. In order to achieve this, we handle the "WM_NCCALCSIZE" which is responsible for the
     * size of non-client area of a window and set the return value to 0. Also we have to tell the
     * application to not paint this area on activate and deactivation events so we also handle
     * "WM_NCACTIVATE" message. */
    log_display_message(nMsg, wParam, lParam);

    switch (nMsg) {
    case WM_NCACTIVATE: {
        /* Returning 0 from this message disable the window from receiving activate events which is not
        desirable. However When a visual style is not active (?) for this window, "lParam" is a handle to an
        optional update region for the nonclient area of the window. If this parameter is set to -1,
        DefWindowProc does not repaint the nonclient area to reflect the state change. */
        lParam = -1;
        break;
    }
    /* To remove the standard window frame, you must handle the WM_NCCALCSIZE message, specifically when
    its wParam value is TRUE and the return value is 0 */
    case WM_NCCALCSIZE:
        if (wParam) {
            HWND hWnd = GetHandle();
            /* Detect whether window is maximized or not. We don't need to change the resize border when win is
             *  maximized because all resize borders are gone automatically */
            WINDOWPLACEMENT wPos;
            // GetWindowPlacement fail if this member is not set correctly.
            wPos.length = sizeof(wPos);
            GetWindowPlacement(hWnd, &wPos);
            if (wPos.showCmd != SW_SHOWMAXIMIZED) {
                RECT borderThickness;
                get_window_frame_for_dpi(hWnd, GetWindowLongPtr(hWnd, GWL_STYLE) & ~WS_CAPTION, borderThickness);
                borderThickness.left *= -1;
                borderThickness.top *= -1;
                NCCALCSIZE_PARAMS *sz = reinterpret_cast<NCCALCSIZE_PARAMS *>(lParam);
                // Add 1 pixel to the top border to make the window resizable from the top border
                sz->rgrc[0].top += 1; // borderThickness.top;
                sz->rgrc[0].left += borderThickness.left;
                sz->rgrc[0].right -= borderThickness.right;
                sz->rgrc[0].bottom -= borderThickness.bottom;
                return 0;
            }
        }
        break;
    case WM_GETMINMAXINFO: {
        if (lParam) {
            HWND hWnd = GetHandle();
            auto mmi = (MINMAXINFO *) lParam;
            HandleGetMinMaxInfo(mmi);
            ClampMaxToWorkArea(hWnd, mmi);
            AdjustWorkingAreaForAutoHide(hWnd, mmi);
            return 0;
        }
        break;
    }
    case WM_ENTERSIZEMOVE:
        if (should_block_window_resize_for_assembly(m_plater))
            return 0;
        m_is_in_move_or_resize = true;
        break;
    case WM_EXITSIZEMOVE:
        m_is_in_move_or_resize = false;
        if (should_block_window_resize_for_assembly(m_plater))
            return 0;
        Refresh();
        Layout();
        wxQueueEvent(wxGetApp().plater(), new SimpleEvent(EVT_NOTICE_CHILDE_SIZE_CHANGED));
        break;
    }
    return wxFrame::MSWWindowProc(nMsg, wParam, lParam);
}

#endif

void  MainFrame::show_log_window()
{
    m_log_window = new wxLogWindow(this, _L("Logging"), true, false);
    m_log_window->Show();
}

DiffPresetDialog &MainFrame::diff_dialog()
{
    if (!m_diff_dialog)
        m_diff_dialog = std::make_unique<DiffPresetDialog>(this);
    return *m_diff_dialog;
}

PrintHostQueueDialog *MainFrame::printhost_queue_dlg()
{
    if (!m_printhost_queue_dlg)
        m_printhost_queue_dlg = new PrintHostQueueDialog(this);
    return m_printhost_queue_dlg;
}

//BBS GUI refactor: remove unused layout new/dlg
void MainFrame::update_layout()
{
    auto restore_to_creation = [this]() {
        auto clean_sizer = [](wxSizer* sizer) {
            while (!sizer->GetChildren().IsEmpty()) {
                sizer->Detach(0);
            }
        };

        // On Linux m_plater needs to be removed from m_tabpanel before to reparent it
        int plater_page_id = m_tabpanel->FindPage(m_plater);
        if (plater_page_id != wxNOT_FOUND)
            m_tabpanel->RemovePage(plater_page_id);

        if (m_plater->GetParent() != this)
            m_plater->Reparent(this);

        if (m_tabpanel->GetParent() != this)
            m_tabpanel->Reparent(this);

        plater_page_id = (m_plater_page != nullptr) ? m_tabpanel->FindPage(m_plater_page) : wxNOT_FOUND;
        if (plater_page_id != wxNOT_FOUND) {
            m_tabpanel->DeletePage(plater_page_id);
            m_plater_page = nullptr;
        }

        clean_sizer(m_main_sizer);
        clean_sizer(m_settings_dialog.GetSizer());

        if (m_settings_dialog.IsShown())
            m_settings_dialog.Close();

        m_tabpanel->Hide();
        m_plater->Hide();
        if (m_prepare_action_bar)
            m_prepare_action_bar->Hide();

        Layout();
    };

    //BBS GUI refactor: remove unused layout new/dlg
    //ESettingsLayout layout = wxGetApp().is_gcode_viewer() ? ESettingsLayout::GCodeViewer : ESettingsLayout::Old;
    ESettingsLayout layout =  ESettingsLayout::Old;

    if (m_layout == layout)
        return;

    wxBusyCursor busy;

    Freeze();

    // Remove old settings
    if (m_layout != ESettingsLayout::Unknown)
        restore_to_creation();

    ESettingsLayout old_layout = m_layout;
    m_layout = layout;

    // From the very beginning the Print settings should be selected
    //m_last_selected_tab = m_layout == ESettingsLayout::Dlg ? 0 : 1;
    m_last_selected_tab = 1;

    // Set new settings
    switch (m_layout)
    {
    case ESettingsLayout::Old:
    {
        m_plater->Reparent(m_tabpanel);
        m_tabpanel->InsertPage(tp3DEditor, m_plater, _L("Prepare"), std::string("tab_3d_active"), std::string("tab_3d_active"), false);
        m_tabpanel->InsertPage(tpPreview, m_plater, _L("Preview"), std::string("tab_preview_active"), std::string("tab_preview_active"), false);
        m_tabpanel->SetWorkflowPages(tp3DEditor, tpPreview, m_tabpanel->FindPage(m_workflow_print), tpMonitor);
        // Attention modes: hidden until Time awareness, One thing at a time or Focus is on.
        m_main_sizer->Add(AttentionModes::create_strip(this), 0, wxEXPAND);
        AttentionModes::init();
        m_main_sizer->Add(m_tabpanel, 1, wxEXPAND | wxTOP, 0);
        m_main_sizer->Add(m_prepare_action_bar, 0, wxEXPAND);
        show_option(m_tabpanel->GetSelection() == tp3DEditor || m_tabpanel->GetSelection() == tpPreview);

        m_tabpanel->Bind(wxCUSTOMEVT_NOTEBOOK_SEL_CHANGED, [this](wxCommandEvent& evt)
        {
            // jump to 3deditor under preview_only mode
            if (evt.GetId() == tp3DEditor){
                wxCommandEvent event(EVT_SWITCH_TO_PREPARE_TAB);
                wxPostEvent(m_plater, event);
                if(!preview_only_hint())
                    return;
            }
            else if (evt.GetId() == tpCalibration) {
                m_calibration->update_all();
            } else if (evt.GetId() == tpPreview && !wxGetApp().check_slice_version_policy()) {
                if (wxWindow *cur = m_tabpanel->GetCurrentPage()) cur->SetFocus();
                return;
            }
            evt.Skip();
        });

        m_plater->Show();
        m_tabpanel->Show();

        break;
    }
    case ESettingsLayout::GCodeViewer:
    {
        m_main_sizer->Add(m_plater, 1, wxEXPAND);
        //BBS: add bed exclude area
        m_plater->set_bed_shape({{0.0, 0.0}, {200.0, 0.0}, {200.0, 200.0}, {0.0, 200.0}}, {}, {}, 0.0, {}, {}, {}, {}, true);
        m_plater->get_collapse_toolbar().set_enabled(false);
        m_plater->enable_sidebar(false);
        m_plater->Show();
        break;
    }
    default:
        break;
    }

    //BBS GUI refactor: remove unused layout new/dlg
//#ifdef __APPLE__
//    // Using SetMinSize() on Mac messes up the window position in some cases
//    // cf. https://groups.google.com/forum/#!topic/wx-users/yUKPBBfXWO0
//    // So, if we haven't possibility to set MinSize() for the MainFrame,
//    // set the MinSize() as a half of regular  for the m_plater and m_tabpanel, when settings layout is in slNew mode
//    // Otherwise, MainFrame will be maximized by height
//    if (m_layout == ESettingsLayout::New) {
//        wxSize size = wxGetApp().get_min_size();
//        size.SetHeight(int(0.5 * size.GetHeight()));
//        m_plater->SetMinSize(size);
//        m_tabpanel->SetMinSize(size);
//    }
//#endif

#ifdef __APPLE__
    m_plater->sidebar().change_top_border_for_mode_sizer(m_layout != ESettingsLayout::Old);
#endif

    Layout();
    Thaw();
}

// Called when closing the application and when switching the application language.
void MainFrame::shutdown()
{
    BOOST_LOG_TRIVIAL(info) << "MainFrame::shutdown enter";
    // BBS: session file-tabs — persist tab entries and groups before teardown.
    if (m_project_tabbar)
        m_project_tabbar->SaveToConfig();

    // The rich parameter tooltip is a wxPopupTransientWindow parented to this frame. Both teardown
    // paths funnel through here (app close, and the language-switch GUI rebuild via recreate_GUI),
    // so destroy it and null its singleton before the frame goes away — otherwise the dangling
    // s_self is a use-after-free on the next hover. Reset also rebuilds the store in the new
    // language after a switch.
    ParamTooltip::Shutdown();

#ifdef __APPLE__
    if (m_sync_dialog_pending_activate) {
        wxGetApp().Unbind(wxEVT_ACTIVATE_APP, &MainFrame::on_activate_app_show_sync_dialog, this);
        m_sync_dialog_pending_activate = false;
    }
#endif // __APPLE__

    // BBS: backup -- quiesce the worker before this frame is destroyed. Stops the periodic
    // timer, drops the UI callback and any queued Backup UI posts so the backup thread cannot
    // invoke a callback (wxPostEvent / export_3mf) against this MainFrame after it goes away.
    Slic3r::stop_backup();
    Slic3r::set_backup_callback(nullptr);
#ifdef _WIN32
	if (m_hDeviceNotify) {
		::UnregisterDeviceNotification(HDEVNOTIFY(m_hDeviceNotify));
		m_hDeviceNotify = nullptr;
	}
    ::WTSUnRegisterSessionNotification((HWND)GetHandle());
 	if (m_ulSHChangeNotifyRegister) {
        SHChangeNotifyDeregister(m_ulSHChangeNotifyRegister);
        m_ulSHChangeNotifyRegister = 0;
 	}
#endif // _WIN32

    if (m_plater != nullptr) {
        // Footprint for crashes in the deferred canvas and gizmo teardown that follows.
        if (GLCanvas3D *canvas = m_plater->get_view3D_canvas3D())
            BOOST_LOG_TRIVIAL(info) << KV(log_key::gizmo, GLGizmosManager::convert_gizmo_type_to_string(
                                             canvas->get_gizmos_manager().get_current_type()))
                                    << "tear down canvases";

        m_plater->get_ui_job_worker().cancel_all();
        m_plater->stop_jobs();

        // Unbinding of wxWidgets event handling in canvases needs to be done here because on MAC,
        // when closing the application using Command+Q, a mouse event is triggered after this lambda is completed,
        // causing a crash
        m_plater->unbind_canvas_event_handlers();

        // Cleanup of canvases' volumes needs to be done here or a crash may happen on some Linux Debian flavours
        m_plater->reset_canvas_volumes();
    }

    // Weird things happen as the Paint messages are floating around the windows being destructed.
    // Avoid the Paint messages by hiding the main window.
    // Also the application closes much faster without these unnecessary screen refreshes.
    // In addition, there were some crashes due to the Paint events sent to already destructed windows.
    this->Show(false);

    if (m_settings_dialog.IsShown())
        // call Close() to trigger call to lambda defined into GUI_App::persist_window_geometry()
        m_settings_dialog.Close();

    if (m_plater != nullptr) {
        // Stop the background thread (Windows and Linux).
        // Disconnect from a 3DConnextion driver (OSX).
        m_plater->get_mouse3d_controller().shutdown();
        // Store the device parameter database back to appconfig.
        m_plater->get_mouse3d_controller().save_config(*wxGetApp().app_config);
    }

    // stop agent
    NetworkAgent* agent = wxGetApp().getAgent();
    if (agent)
        agent->track_enable(false);

    // Stop the background thread of the removable drive manager, so that no new updates will be sent to the Plater.
    //wxGetApp().removable_drive_manager()->shutdown();
	//stop listening for messages from other instances
	wxGetApp().other_instance_message_handler()->shutdown(this);
    // Save the slic3r.ini.Usually the ini file is saved from "on idle" callback,
    // but in rare cases it may not have been called yet.
    wxGetApp().app_config->save();
//         if (m_plater)
//             m_plater->print = undef;
//         Slic3r::GUI::deregister_on_request_update_callback();

    // set to null tabs and a plater
    // to avoid any manipulations with them from App->wxEVT_IDLE after of the mainframe closing
    wxGetApp().tabs_list.clear();
    wxGetApp().model_tabs_list.clear();
    wxGetApp().shutdown();
    // BBS: why clear ?
    //wxGetApp().plater_ = nullptr;

    BOOST_LOG_TRIVIAL(info) << "exit";
}

void MainFrame::update_filament_tab_ui()
{
    wxGetApp().get_tab(Preset::Type::TYPE_FILAMENT)->reload_config();
    wxGetApp().get_tab(Preset::Type::TYPE_FILAMENT)->update_dirty();
    wxGetApp().get_tab(Preset::Type::TYPE_FILAMENT)->update_tab_ui();
}

void MainFrame::on_app_display_name_changed()
{
    // Live rename from Preferences > Appearance > App name. The title cache is
    // keyed on the project part only, so poison it (a control character no
    // sanitized title can equal) or update_title() would short-circuit on an
    // unchanged project name, including the empty one.
    m_title_cache = wxString::FromUTF8("\x1f");
#ifdef __WINDOWS__
    if (m_topbar)
        m_topbar->SetBrandLabel(wxGetApp().app_display_name());
#endif
    update_title();
}

void MainFrame::on_app_logo_changed()
{
#ifdef __WINDOWS__
    if (m_topbar)
        m_topbar->RefreshBrandTile();
#endif
    apply_app_logo_icon();
}

void MainFrame::apply_app_logo_icon()
{
    const wxIconBundle icons = AppLogoUI::icon_bundle(wxGetApp().app_logo_settings());
    if (icons.IsEmpty())
        SetIcon(main_frame_icon(wxGetApp().get_app_mode()));
    else
        SetIcons(icons);
}

void MainFrame::update_title()
{
    if (!m_plater)
        return;
    // Prepend "* " while the project has unsaved changes (#9987), on top of the project name
    // that is already shown: in the custom topbar on Windows, and in the native window title
    // on macOS/Linux (both set by Plater::priv::set_project_name).
    const wxString name  = m_plater->get_project_name();
    const bool     dirty = m_plater->is_project_dirty();
    // BBS: keep the active project tab's label + dirty dot in lock-step with the live
    // Plater document. Runs before the title-cache short-circuit so the dot always
    // tracks; gated until the startup reconcile so it never clobbers restored labels.
    // Suppressed during a tab switch: load_snapshot_from fires update_title() internally
    // while the OUTGOING tab is still active, which would otherwise rewrite that tab's
    // label to the incoming project and clear its dirty dot. switch_project_tab does an
    // explicit sync after SetActive() instead.
    if (m_project_tabs_ready && !m_project_tab_switching && m_project_tabbar &&
        m_project_tabbar->GetActive() >= 0) {
        m_project_tabbar->SetActiveTitle(name.IsEmpty() ? _L("Untitled") : name);
        m_project_tabbar->SetActiveDirty(dirty);
    }
    const wxString title = (dirty && !name.IsEmpty()) ? ("* " + name) : name;
    if (title == m_title_cache)
        return;
    m_title_cache = title;
#ifdef __WINDOWS__
    if (m_topbar)
        m_topbar->SetTitle(title);
    // Also reflect the "*" in the window/taskbar title, which set_project_name builds
    // as "<name> - <display name>" (the user-renamable label, not the product id).
    SetTitle(title + " - " + wxGetApp().app_display_name());
#else
    SetTitle(title);
#ifdef __APPLE__
    if (!title.IsEmpty())
        update_title_colour_after_set_title();
#endif
#endif
}

void MainFrame::show_calibration_button(bool show, bool is_BBL)
{
#ifdef __APPLE__
    bool shown = m_menubar->FindMenu(_L("Calibration")) != wxNOT_FOUND;
    if (shown == show)
        ;
    else if (show)
        m_menubar->Insert(3, m_calib_menu, wxString::Format("&%s", _L("Calibration")));
    else
        m_menubar->Remove(3);
#else
    topbar()->ShowCalibrationButton(show);
#endif
    show = is_BBL;
    // STUDIO-18116: locate the Calibration tab by its page pointer instead of relying on
    // the hardcoded `tpCalibration` enum index. The enum value (6) is calibrated for the
    // multi_machine-enabled layout (8 pages); when multi_machine is disabled the actual
    // notebook only has 7 pages and Calibration sits at index 5 while the Filament Manager
    // tab sits at index 6. Calling RemovePage(tpCalibration=6) in that situation removes
    // the Filament Manager tab instead, which is exactly the "no Filament Manager tab on
    // first launch" symptom users hit when no BBL preset is selected yet.
    int cal_page_id = m_tabpanel->FindPage(m_calibration);
    auto shown2 = cal_page_id != wxNOT_FOUND;
    if (shown2 == show)
        ;
    else if (show) {
        // Insert right before the Filament Manager tab (or append if it isn't there) so
        // the visual order stays Project / Calibration / Filament Manager regardless of
        // how many leading plater pages update_layout() has inserted.
        int fm_page_id = m_web_device ? m_tabpanel->FindPage(m_web_device) : wxNOT_FOUND;
        size_t insert_at = (fm_page_id != wxNOT_FOUND)
                               ? static_cast<size_t>(fm_page_id)
                               : m_tabpanel->GetPageCount();
        m_tabpanel->InsertPage(insert_at, m_calibration, _L("Calibration"),
                               std::string("tab_monitor_active"),
                               std::string("tab_monitor_active"), false);
    } else {
        m_tabpanel->RemovePage(static_cast<size_t>(cal_page_id));
    }
}

void MainFrame::update_title_colour_after_set_title()
{
#ifdef __APPLE__
    set_title_colour_after_set_title(GetHandle());
#endif
}

// ----------------------------------------------------------------------------
// BBS: session file-tabs orchestration (see ProjectTabBar.hpp / SHARED CONTRACT).
// The app keeps ONE live Plater document. Switching tabs snapshots the outgoing
// tab (only when dirty) to a per-tab temp .3mf and loads the target, reusing the
// shipped Backup/Restore round-trip (Plater::save_snapshot_to / load_snapshot_from).
// Switch latency is inherent (full deserialize + GL rebuild); undo history and the
// camera reset on switch — that is acceptable for this design.
// ----------------------------------------------------------------------------
namespace {
// RAII guard that serializes tab operations so a click landing mid-switch is ignored
// (mirrors Plater's m_loading_project re-entrancy guard).
struct TabOpGuard {
    bool& m_flag;
    explicit TabOpGuard(bool& f) : m_flag(f) { m_flag = true; }
    ~TabOpGuard() { m_flag = false; }
    TabOpGuard(const TabOpGuard&) = delete;
    TabOpGuard& operator=(const TabOpGuard&) = delete;
};

// A fresh, unique temp path under data_dir()/cache/project_tabs for one tab's snapshot.
std::string make_project_tab_snapshot_path()
{
    namespace fs = boost::filesystem;
    static std::atomic<uint64_t> s_counter{0};
    fs::path dir = fs::path(data_dir()) / "cache" / "project_tabs";
    boost::system::error_code ec;
    fs::create_directories(dir, ec);
    const std::string stamp = wxDateTime::UNow().GetValue().ToString().ToStdString();
    const uint64_t    seq   = s_counter.fetch_add(1);
    fs::path file = dir / (std::string("tab_") + stamp + "_" + std::to_string(seq) + ".3mf");
    return file.string();
}

// A rejected incoming load may already have reset the single live Plater.
// Restore the outgoing tab before returning control to the tab strip.
bool restore_project_tab_document(Plater* plater, ProjectTabBar* tabbar, const ProjectTab& tab,
                                  ProjectLoadContext context = ProjectLoadContext())
{
    bool restored = false;
    if (!tab.snapshot_path.empty()) {
        // A dirty tab needs the private document bytes and Restore semantics.
        restored = plater->load_snapshot_from(tab.snapshot_path, context);
    } else if (!tab.file_path.empty()) {
        // A known-clean real file must use the ordinary load path. Restore
        // semantics would mark the Plater dirty while the tab model is clean.
        try {
            plater->load_project(wxString::FromUTF8(tab.file_path), "-", &restored,
                                 /*skip_close_confirmation=*/true, context);
        } catch (const std::exception& ex) {
            BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": clean tab rollback threw: " << ex.what();
        } catch (...) {
            BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": clean tab rollback threw";
        }
    } else {
        restored = plater->new_project(/*skip_confirm=*/true, /*silent=*/true) != wxID_CANCEL;
    }
    if (!restored)
        return false;
    // Restore the on-disk identity after loading a private snapshot. An empty
    // file_path must stay empty so Save opens Save As for an Untitled tab.
    plater->set_project_filename(wxString::FromUTF8(tab.file_path));
    tabbar->SetActiveTitle(tab.title.IsEmpty() ? _L("Untitled") : tab.title);
    tabbar->SetActiveDirty(tab.dirty);
    return true;
}

// AppConfig::save() does not report stream/rename failures. Verify the bounded
// on-disk JSON before allowing an automatic load that could fail or crash.
bool persist_project_tab_restore_marker(AppConfig* cfg, const std::string& target)
{
    if (!cfg)
        return false;
    try {
        cfg->set("project_tab_recovery", "pending_path", target);
        cfg->save();
        constexpr std::size_t limit = 16 * 1024 * 1024;
        boost::nowide::ifstream input(cfg->config_path(), std::ios::binary);
        if (!input) return false;
        std::string bytes(limit + 1, '\0');
        input.read(&bytes[0], static_cast<std::streamsize>(bytes.size()));
        const auto count = input.gcount();
        if (input.bad() || count <= 0 || static_cast<std::size_t>(count) > limit)
            return false;
        bytes.resize(static_cast<std::size_t>(count));
        // Windows appends a checksum line after the JSON object.
        const auto end = bytes.rfind('}');
        if (end == std::string::npos) return false;
        const auto saved = nlohmann::json::parse(bytes.begin(), bytes.begin() + end + 1);
        return saved.at("project_tab_recovery").at("pending_path").get<std::string>() == target;
    } catch (...) {
        // Do not log configuration contents or private paths.
        return false;
    }
}

void clear_project_tab_restore_marker(const std::string& restored_path)
{
    AppConfig* cfg = wxGetApp().app_config;
    if (cfg && !restored_path.empty() &&
        cfg->get("project_tab_recovery", "pending_path") == restored_path &&
        !persist_project_tab_restore_marker(cfg, ""))
        BOOST_LOG_TRIVIAL(warning) << "Project recovery marker could not be cleared.";
}
} // namespace

void MainFrame::place_project_tabbar()
{
    if (!m_project_dock_sizer || !m_project_tabbar || !m_main_sizer)
        return;
    m_project_dock_sizer->Detach(m_project_tabbar);
    m_project_dock_sizer->Detach(m_main_sizer);
    using MD3::Tabs::DockEdge;
    const DockEdge edge        = m_project_tabbar->GetDockEdge();
    const bool     strip_first = edge == DockEdge::Top || edge == DockEdge::Left;
    m_project_dock_sizer->SetOrientation(MD3::Tabs::is_vertical(edge) ? wxHORIZONTAL : wxVERTICAL);
    if (strip_first)
        m_project_dock_sizer->Add(m_project_tabbar, 0, wxEXPAND | wxALL, FromDIP(4));
    m_project_dock_sizer->Add(m_main_sizer, 1, wxEXPAND);
    if (!strip_first)
        m_project_dock_sizer->Add(m_project_tabbar, 0, wxEXPAND | wxALL, FromDIP(4));
    m_project_dock_sizer->Layout();
}

bool MainFrame::save_active_tab_snapshot_if_dirty()
{
    if (!m_plater || !m_project_tabbar)
        return true;
    const int active = m_project_tabbar->GetActive();
    if (active < 0 || active >= m_project_tabbar->Count())
        return true;
    // Serialize ONLY the outgoing tab, and only when it actually has unsaved changes:
    // a clean tab is reproduced by reloading its file_path, so no snapshot is needed.
    if (!m_plater->is_project_dirty())
        return true;
    ProjectTab& t = m_project_tabbar->TabAt(active);
    if (t.snapshot_path.empty())
        t.snapshot_path = make_project_tab_snapshot_path();
    const bool ok = m_plater->save_snapshot_to(t.snapshot_path);
    if (ok)
        t.dirty = true;
    else
        BOOST_LOG_TRIVIAL(warning) << __FUNCTION__ << ": failed to snapshot outgoing project tab " << active;
    return ok;
}

void MainFrame::switch_project_tab(int target)
{
    if (!m_plater || !m_project_tabbar)
        return;
    if (m_project_tab_switching) // ignore a click that lands mid-switch
        return;
    if (target < 0 || target >= m_project_tabbar->Count())
        return;
    if (target == m_project_tabbar->GetActive())
        return;

    TabOpGuard guard(m_project_tab_switching);

    // p->reset() inside the load path already settles/stops any background slicing.
    if (!save_active_tab_snapshot_if_dirty())
        return;

    const int         outgoing_index = m_project_tabbar->GetActive();
    const ProjectTab  outgoing       = m_project_tabbar->TabAt(outgoing_index);
    ProjectTab&       tgt                  = m_project_tabbar->TabAt(target);
    const bool        loaded_from_snapshot = !tgt.snapshot_path.empty();
    const std::string load_path            = loaded_from_snapshot ? tgt.snapshot_path : tgt.file_path;
    bool loaded = false;
    if (loaded_from_snapshot)
        loaded = m_plater->load_snapshot_from(load_path);
    else if (!load_path.empty()) {
        try {
            m_plater->load_project(wxString::FromUTF8(load_path), "-", &loaded,
                                  /*skip_close_confirmation=*/true);
        } catch (...) {
            BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": selected tab load threw";
        }
    } else
        loaded = m_plater->new_project(/*skip_confirm=*/true, /*silent=*/true) != wxID_CANCEL;
    if (!loaded) {
        const bool restored = restore_project_tab_document(m_plater, m_project_tabbar, outgoing);
        BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": incoming tab load failed; outgoing restored=" << restored;
        MessageDialog(this, restored ? _L("Could not open the selected project tab. The current project was restored.")
                                     : _L("Could not open the selected project tab or restore the current project."),
                      _L("Open project tab"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }

    // Restore the tab's real on-disk identity. Loading from a temp snapshot leaves the
    // project filename pointing at the snapshot, which would misdirect Ctrl+S and the
    // window title and pollute Recent Projects; re-point it at the tab's real file.
    // (A never-saved dirty tab has no real file — its title stays the tab label; Save
    // then correctly behaves as Save As. Tracked as a followup.)
    if (loaded_from_snapshot && !tgt.file_path.empty())
        m_plater->set_project_filename(wxString::FromUTF8(tgt.file_path));

    m_project_tabbar->SetActive(target);
    // Explicit tab-bar sync: update_title()'s own sync is suppressed while
    // m_project_tab_switching is set (see update_title), so set the incoming tab's
    // label + dirty dot here from the tab model.
    m_project_tabbar->SetActiveTitle(tgt.title.IsEmpty() ? _L("Untitled") : tgt.title);
    m_project_tabbar->SetActiveDirty(tgt.dirty);
    update_title();
    m_project_tabbar->SaveToConfig();
    clear_project_tab_restore_marker(load_path);
}

void MainFrame::close_project_tab(int index)
{
    if (!m_plater || !m_project_tabbar)
        return;
    if (m_project_tab_switching)
        return;
    const int count = m_project_tabbar->Count();
    if (index < 0 || index >= count)
        return;

    const int active = m_project_tabbar->GetActive();

    TabOpGuard guard(m_project_tab_switching);
    std::string saved_tab_recovery_snapshot;

    if (index == active) {
        // close_with_confirm() may mark the live undo state saved even when
        // the user chooses Discard. Preserve exact outgoing bytes first so a
        // failed replacement can abort the close without losing those edits.
        if (!save_active_tab_snapshot_if_dirty())
            return;
        // Active tab: reuse the plater's unsaved-changes confirmation (same second-check
        // as the app-close path). Cancel aborts the close.
        auto check = [](bool yes_or_no) {
            if (yes_or_no)
                return true;
            return wxGetApp().check_and_save_current_preset_changes(
                _L("Close project tab"), _L("Closing a project tab while some presets are modified."));
        };
        const int close_result = m_plater->close_with_confirm(check);
        if (close_result == wxID_CANCEL) {
            // The live document remains active. Its pre-confirmation snapshot
            // is now redundant and would become stale after a later edit/save.
            ProjectTab& tab = m_project_tabbar->TabAt(active);
            tab.snapshot_path.clear();
            tab.file_path = into_u8(m_plater->get_project_filename(".3mf"));
            tab.title = m_plater->get_project_name();
            tab.dirty = m_plater->is_project_dirty();
            m_project_tabbar->SetActiveTitle(tab.title.IsEmpty() ? _L("Untitled") : tab.title);
            m_project_tabbar->SetActiveDirty(tab.dirty);
            m_project_tabbar->SaveToConfig();
            // Retain the detached file on disk as a recovery source if a save
            // attempt caused Cancel; it is no longer selected by this tab.
            return;
        }
        if (close_result == wxID_YES) {
            // Save As may have assigned a different real filename while the
            // tab-operation guard suppresses update_title() synchronization.
            // Treat that saved document as the outgoing tab. Keep its older
            // private snapshot on disk until a replacement or rollback loads.
            ProjectTab& tab = m_project_tabbar->TabAt(active);
            saved_tab_recovery_snapshot = tab.snapshot_path;
            tab.file_path = into_u8(m_plater->get_project_filename(".3mf"));
            tab.title = m_plater->get_project_name();
            tab.dirty = false;
            tab.snapshot_path.clear();
        }
    } else {
        // Background tab with unsaved changes (its edits live only in the temp snapshot):
        // confirm before discarding them, since the live plater can't run its own
        // save-confirm on a project it doesn't currently hold.
        ProjectTab& t = m_project_tabbar->TabAt(index);
        if (t.dirty || !t.snapshot_path.empty()) {
            MessageDialog dlg(this, _L("This project tab has unsaved changes that will be lost. Close it anyway?"),
                              _L("Close project tab"), wxYES_NO | wxNO_DEFAULT | wxICON_WARNING);
            if (dlg.ShowModal() != wxID_YES)
                return;
        }
    }

    // Load the replacement while the outgoing tab still exists. If loading
    // fails, keep its tab and restore its document rather than closing it.
    if (index == active) {
        const ProjectTab outgoing = m_project_tabbar->TabAt(active);
        bool loaded = false;
        if (count == 1) {
            loaded = m_plater->new_project(/*skip_confirm=*/true, /*silent=*/true) != wxID_CANCEL;
        } else {
            const int neighbour = index + 1 < count ? index + 1 : index - 1;
            const ProjectTab& next = m_project_tabbar->TabAt(neighbour);
            const std::string path = next.snapshot_path.empty() ? next.file_path : next.snapshot_path;
            loaded = !path.empty()
                ? m_plater->load_snapshot_from(path)
                : m_plater->new_project(/*skip_confirm=*/true, /*silent=*/true) != wxID_CANCEL;
            if (loaded && !next.snapshot_path.empty() && !next.file_path.empty())
                m_plater->set_project_filename(wxString::FromUTF8(next.file_path));
        }
        if (!loaded) {
            const bool restored = restore_project_tab_document(m_plater, m_project_tabbar, outgoing);
            if (restored && !saved_tab_recovery_snapshot.empty()) {
                boost::system::error_code ec;
                boost::filesystem::remove(boost::filesystem::path(saved_tab_recovery_snapshot), ec);
            } else if (!restored && !saved_tab_recovery_snapshot.empty()) {
                // The newly saved file could not be reloaded. Retain the
                // pre-confirmation snapshot as a recovery source for this tab.
                ProjectTab& tab = m_project_tabbar->TabAt(active);
                tab.snapshot_path = saved_tab_recovery_snapshot;
                tab.dirty = true;
            }
            m_project_tabbar->SaveToConfig();
            BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": replacement tab load failed; outgoing restored=" << restored;
            MessageDialog(this, restored ? _L("Could not close this project tab. The project was restored.")
                                         : _L("Could not close this project tab or restore its project."),
                          _L("Close project tab"), wxOK | wxICON_WARNING).ShowModal();
            return;
        }
    }

    if (!saved_tab_recovery_snapshot.empty()) {
        boost::system::error_code ec;
        boost::filesystem::remove(boost::filesystem::path(saved_tab_recovery_snapshot), ec);
    }

    // Best-effort cleanup of this tab's temp snapshot.
    {
        ProjectTab& t = m_project_tabbar->TabAt(index);
        if (!t.snapshot_path.empty()) {
            boost::system::error_code ec;
            boost::filesystem::remove(boost::filesystem::path(t.snapshot_path), ec);
        }
    }

    m_project_tabbar->CloseTab(index);
    const int remaining = m_project_tabbar->Count();

    if (remaining == 0) {
        // Never leave the app tab-less: start a fresh Untitled tab.
        wxString t = m_plater->get_project_name();
        if (t.IsEmpty())
            t = _L("Untitled");
        m_project_tabbar->AddTab(std::string(), t, /*activate=*/true);
        update_title();
    } else if (index == active) {
        // The replacement document was loaded before removing the visible tab.
        int neighbour = index;
        if (neighbour >= remaining)
            neighbour = remaining - 1;
        m_project_tabbar->SetActive(neighbour);
        ProjectTab& n = m_project_tabbar->TabAt(neighbour);
        m_project_tabbar->SetActiveTitle(n.title.IsEmpty() ? _L("Untitled") : n.title);
        m_project_tabbar->SetActiveDirty(n.dirty);
        update_title();
    } else {
        // Closed a background tab: keep the live document; fix the active index.
        const int new_active = (active > index) ? active - 1 : active;
        m_project_tabbar->SetActive(new_active);
    }
    m_project_tabbar->SaveToConfig();
}

void MainFrame::new_project_tab()
{
    if (!m_plater || !m_project_tabbar)
        return;
    if (m_project_tab_switching)
        return;
    if (!can_start_new_project())
        return;

    TabOpGuard guard(m_project_tab_switching);

    // Preserve the current tab, then open a fresh Untitled tab alongside it. The
    // outgoing document is already handled, so skip new_project's own confirm.
    if (!save_active_tab_snapshot_if_dirty())
        return;
    if (m_plater->new_project(/*skip_confirm=*/true) == wxID_CANCEL)
        return;

    wxString t = m_plater->get_project_name();
    if (t.IsEmpty())
        t = _L("Untitled");
    m_project_tabbar->AddTab(std::string(), t, /*activate=*/true);
    update_title();
    m_project_tabbar->SaveToConfig();
}

void MainFrame::open_project_tab()
{
    if (!m_plater || !m_project_tabbar)
        return;
    if (m_project_tab_switching)
        return;
    if (!can_open_project())
        return;

    // Ask for the file first (app-modal dialog blocks the tab bar), then load it into
    // a new tab. Delegating to open_project_in_tab keeps the re-entrancy guard scoped
    // to the load rather than the dialog.
    wxFileDialog dialog(this, _L("Open project or workspace"),
                        from_u8(wxGetApp().app_config->get_last_dir()), wxEmptyString,
                        _L("Bambu workspace (*.bambu-workspace)|*.bambu-workspace") + "|" + file_wildcards(FT_PROJECT),
                        wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (dialog.ShowModal() != wxID_OK)
        return;
    open_project_in_tab(dialog.GetPath());
}

bool MainFrame::open_workspace_file(const wxString& filename)
{
    if (!m_project || !m_project->open_workspace(std::filesystem::u8path(into_u8(filename))))
        return false;
    select_tab(tpProject);
    add_to_recent_projects(filename);
    return true;
}

void MainFrame::open_workspace_member(const WorkspaceMemberSelection& selection)
{
    if (!m_plater || !m_project_tabbar || m_project_tab_switching || !can_open_project()) return;
    for (int index = 0; index < m_project_tabbar->Count(); ++index) {
        const auto &tab = m_project_tabbar->TabAt(index);
        if (tab.workspace_bundle_id == selection.bundle_id && tab.workspace_member_id == selection.member_id) {
            switch_project_tab(index);
            if (m_project_tabbar->GetActive() == index)
                select_tab(tp3DEditor);
            return;
        }
    }
    TabOpGuard guard(m_project_tab_switching);
    if (!save_active_tab_snapshot_if_dirty()) return;
    // WorkspacePanel owns its extracted file only until another bundle opens.
    // A tab needs an independent, private copy for later tab switches.
    const std::string copied_path = make_project_tab_snapshot_path();
    std::error_code error;
    if (!std::filesystem::copy_file(selection.staged_project_path,
                                    std::filesystem::u8path(copied_path),
                                    std::filesystem::copy_options::none, error) || error) {
        MessageDialog(this, _L("Could not stage the workspace project for editing."),
                      _L("Open workspace project"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }
    bool loaded = false;
    const ProjectTab outgoing = m_project_tabbar->TabAt(m_project_tabbar->GetActive());
    try {
        m_plater->load_project(from_u8(copied_path), "-", &loaded, /*skip_close_confirmation=*/true);
    } catch (const std::exception& ex) {
        BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": workspace member load threw: " << ex.what();
    } catch (...) {
        BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": workspace member load threw";
    }
    if (!loaded) {
        std::filesystem::remove(std::filesystem::u8path(copied_path), error);
        const bool restored = restore_project_tab_document(m_plater, m_project_tabbar, outgoing);
        BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": workspace member load failed; outgoing restored=" << restored;
        return;
    }
    wxString title = m_plater->get_project_name();
    if (title.IsEmpty()) title = _L("Untitled");
    m_project_tabbar->AddWorkspaceMemberTab(selection.bundle_id, selection.member_id,
                                            copied_path, title, /*activate=*/true);
    update_title();
    m_project_tabbar->SaveToConfig();
    select_tab(tp3DEditor);
}

void MainFrame::open_project_in_tab(const wxString& filename)
{
    if (!m_plater || !m_project_tabbar)
        return;
    if (m_project_tab_switching)
        return;
    if (filename.IsEmpty())
        return;
    if (std::filesystem::u8path(into_u8(filename)).extension() == ".bambu-workspace") {
        open_workspace_file(filename);
        return;
    }

    TabOpGuard guard(m_project_tab_switching);

    // Preserve the current tab, then load the file into the single live plater. We
    // already handled the outgoing document, so skip load_project's close confirmation.
    if (!save_active_tab_snapshot_if_dirty())
        return;
    const ProjectTab outgoing = m_project_tabbar->TabAt(m_project_tabbar->GetActive());
    bool loaded = false;
    try {
        m_plater->load_project(filename, "-", &loaded, /*skip_close_confirmation=*/true);
    } catch (const std::exception& ex) {
        BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": project load threw: " << ex.what();
    } catch (...) {
        BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": project load threw";
    }
    if (!loaded) {
        const bool restored = restore_project_tab_document(m_plater, m_project_tabbar, outgoing);
        BOOST_LOG_TRIVIAL(error) << __FUNCTION__ << ": project load failed; outgoing restored=" << restored;
        MessageDialog(this, restored ? _L("Could not open the selected project. The current project was restored.")
                                     : _L("Could not open the selected project or restore the current project."),
                      _L("Open project"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }

    wxString t = m_plater->get_project_name();
    if (t.IsEmpty())
        t = _L("Untitled");
    m_project_tabbar->AddTab(into_u8(filename), t, /*activate=*/true);
    update_title();
    m_project_tabbar->SaveToConfig();
    clear_project_tab_restore_marker(into_u8(filename));
}

void MainFrame::reconcile_initial_project_tab()
{
    if (!m_plater || !m_project_tabbar)
        return;
    int active = m_project_tabbar->GetActive();
    if (active < 0) {
        if (m_project_tabbar->Count() == 0) {
            m_project_tabs_ready = true;
            update_title();
            return;
        }
        active = 0;
        m_project_tabbar->SetActive(0);
    }

    // If the app already established a real document at startup (command-line open,
    // recovery, etc.), keep it — update_title() below relabels the active tab to match.
    const wxString live_filename = m_plater->get_project_filename(".3mf");
    const bool live_has_document = !live_filename.IsEmpty() ||
        !m_plater->model().objects.empty() || m_plater->is_project_dirty();
    if (live_has_document) {
        // CLI imports may have geometry but no filename. Give the real live
        // document its own tab rather than relabeling a different saved target.
        const std::string live_path = into_u8(live_filename);
        int matching = -1;
        if (!live_path.empty()) {
            for (int i = 0; i < m_project_tabbar->Count(); ++i)
                if (m_project_tabbar->TabAt(i).file_path == live_path &&
                    m_project_tabbar->TabAt(i).snapshot_path.empty()) {
                    matching = i;
                    break;
                }
        }
        if (matching >= 0)
            m_project_tabbar->SetActive(matching);
        else
            m_project_tabbar->AddTab(live_path,
                m_plater->get_project_name().IsEmpty() ? _L("Untitled") : m_plater->get_project_name(), true);
        m_project_tabbar->SetActiveDirty(m_plater->is_project_dirty());
        m_project_tabbar->SaveToConfig();
        clear_project_tab_restore_marker(live_path);
    } else {
        // Fresh Untitled document: lazily restore the tab the user left on last session.
        const ProjectTab  t         = m_project_tabbar->TabAt(active);
        const std::string load_path = t.snapshot_path.empty() ? t.file_path : t.snapshot_path;
        if (!load_path.empty()) {
            AppConfig* cfg = wxGetApp().app_config;
            const bool previously_interrupted = cfg &&
                cfg->get("project_tab_recovery", "pending_path") == load_path;
            bool restored = false;
            ProjectRestoreResult restore_result = ProjectRestoreResult::Failed;
            boost::system::error_code ec;
            if (!previously_interrupted &&
                boost::filesystem::exists(boost::filesystem::path(load_path), ec)) {
                // Persist before entering the loader: a crash must not create an
                // automatic retry loop on the next launch. The target stays in
                // the tab layout and is never deleted or replaced here.
                if (persist_project_tab_restore_marker(cfg, load_path)) {
                    TabOpGuard guard(m_project_tab_switching);
                    restored = restore_project_tab_document(m_plater, m_project_tabbar, t,
                        {ProjectLoadMode::AutomaticStartup, &restore_result});
                }
            }
            if (restored) {
                if (cfg) cfg->set("project_tab_recovery", "pending_path", "");
            } else {
                // Keep the failed tab inactive. This gives the empty Plater its
                // own identity, so title synchronization and Save cannot overwrite
                // the retained project's tab or file. Selecting that tab retries
                // through the normal explicit-switch recovery path.
                // A detached failure or deferred decision has not applied any
                // project state. Keep the pristine document and its presets.
                // Only a failure after publication needs a recovery reset.
                if (restore_result == ProjectRestoreResult::ApplicationStarted &&
                    m_plater->new_project(/*skip_confirm=*/true, /*silent=*/true) == wxID_CANCEL) {
                    m_plater->get_notification_manager()->push_notification(into_u8(
                        _L("An empty recovery project could not be created. The retained project tab has not been changed. Save the current document before trying again.")));
                    // Do not synchronize an unestablished document into the
                    // retained tab after a history-preservation failure.
                    return;
                }
                m_project_tabbar->AddTab("", _L("Untitled"), /*activate=*/true);
                m_plater->get_notification_manager()->push_notification(into_u8(
                    restore_result == ProjectRestoreResult::InteractionRequired
                    ? _L("The previous project needs review before it can be restored. Its tab and file have been kept. Select that tab to review the import options, or use File > Open.")
                    : _L("The previous project could not be restored. Its tab and file have been kept. Select that tab to retry, or use File > Open to choose another project.")));
            }
            m_project_tabbar->SaveToConfig();
            if (cfg) cfg->save();
        }
    }
    m_project_tabs_ready = true;
    update_title();
}

WorkflowPrintSummary MainFrame::workflow_print_summary()
{
    WorkflowPrintSummary summary;
    summary.output_label = m_print_btn ? m_print_btn->GetLabel() : _L("Print");
    summary.slice_label = m_slice_btn ? m_slice_btn->GetLabel() : _L("Slice plate");
    summary.plate = _L("No plate selected");
    summary.estimate = _L("Time estimate unavailable until slicing completes");
    summary.material = _L("Material estimate unavailable until slicing completes");
    if (!m_plater || !m_print_btn || !m_slice_btn) return summary;

    auto& plates = m_plater->get_partplate_list();
    auto* plate = plates.get_plate_count() > 0 ? plates.get_curr_plate() : nullptr;
    const bool imported = m_plater->only_gcode_mode() || m_plater->using_exported_file();
    auto& state = summary.availability;
    state.has_content = imported || (plate && !plate->empty());
    state.slicing = m_plater->is_background_process_slicing();
    state.slice_ready = imported || (plate && plate->is_slice_result_valid());
    state.slice_enabled = plate && m_slice_btn->IsEnabled() && get_enable_slice_status();
    state.combined_enabled = m_slice_print_btn && m_slice_send_btn &&
                             m_slice_print_btn->IsEnabled() && m_slice_send_btn->IsEnabled() &&
                             !state.slicing && !imported && plate &&
                             !m_plater->sidebar().has_broken_mixed_filament() &&
                             (plate->can_slice() || plate->is_slice_result_ready_for_print());
    if (plate) {
        // Preserve transient can_print=false from the existing status update,
        // while rechecking the current output mode and plate at activation.
        const bool ready = get_enable_print_status(summary.disabled_reason);
        state.output_enabled = ready && m_print_btn->IsEnabled();
        // An all-plates action can be ready while the selected plate is empty.
        // The card below deliberately continues to identify the selected plate.
        state.has_content = state.has_content || state.output_enabled;
        state.slice_ready = state.slice_ready || state.output_enabled;
        summary.plate = plate->get_plate_name().empty()
            ? wxString::Format(_L("Plate %d"), plates.get_curr_plate_index() + 1)
            : from_u8(plate->get_plate_name());
        if (state.slice_ready) {
            if (auto* result = plate->get_slice_result(); result && !result->print_statistics.modes.empty()) {
                const float seconds = result->print_statistics.modes.front().time;
                if (seconds > 0.0f)
                    summary.estimate = _L("Estimated time") + ": " + from_u8(short_time(get_time_dhms(seconds)));
            }
            if (auto* print = plate->fff_print()) {
                const auto& statistics = print->print_statistics();
                if (statistics.total_weight > 0.0 || statistics.total_used_filament > 0.0)
                    summary.material = _L("Material") + ": " + wxString::Format("%.1f g / %.2f m",
                        statistics.total_weight, statistics.total_used_filament / 1000.0);
            }
        }
    }
    if (wxGetApp().preset_bundle)
        summary.printer = _L("Printer preset") + ": " +
                          from_u8(wxGetApp().preset_bundle->printers.get_edited_preset().name);
    if (state.slicing)
        summary.disabled_reason = _L("Wait for slicing to finish before sending output.");
    else if (!state.has_content)
        summary.disabled_reason = _L("Add a model in Prepare or open a sliced file.");
    else if (!state.output_enabled && summary.disabled_reason.empty())
        summary.disabled_reason = m_print_btn->GetToolTipText().empty()
            ? _L("The selected output action is not available for the current plate.")
            : m_print_btn->GetToolTipText();
    return summary;
}

void MainFrame::update_workflow_print_summary()
{
    if (m_workflow_print && m_workflow_print->IsShown())
        m_workflow_print->RefreshSummary();
}

void MainFrame::show_print_preparation()
{
    if (m_tabpanel && m_workflow_print) {
        const int page = m_tabpanel->FindPage(m_workflow_print);
        if (page != wxNOT_FOUND) select_tab(static_cast<size_t>(page));
    }
}

void MainFrame::run_workflow_print_action(WorkflowPrint::Action action, wxWindow* anchor)
{
    using A = WorkflowPrint::Action;
    if (action == A::Prepare || action == A::Preview || action == A::Monitor) {
        // Use the same request path as a navigation button, including preview-only
        // confirmation, version checks, and notebook page-changing validation.
        const int page = action == A::Prepare ? tp3DEditor : action == A::Preview ? tpPreview : tpMonitor;
        wxCommandEvent event(wxCUSTOMEVT_NOTEBOOK_SEL_CHANGED, page);
        event.SetEventObject(m_tabpanel);
        m_tabpanel->GetEventHandler()->ProcessEvent(event);
        return;
    }
    SideButton* source = nullptr;
    switch (action) {
    case A::Output: source = m_print_btn; break;
    case A::OutputOptions: source = m_print_option_btn; break;
    case A::Slice: source = m_slice_btn; break;
    case A::SliceAndPrint: source = m_slice_print_btn; break;
    case A::SliceAndSend: source = m_slice_send_btn; break;
    default: return;
    }
    if (!source || !source->IsEnabled()) return;
    // Process synchronously. The original callbacks still own validation,
    // pending continuations, explicit output dispatch and final confirmation.
    wxCommandEvent event(wxEVT_BUTTON, source->GetId());
    event.SetEventObject(anchor ? anchor : source);
    source->GetEventHandler()->ProcessEvent(event);
    update_workflow_print_summary();
}

void MainFrame::show_option(bool show)
{
    if (!m_prepare_action_bar)
        return;

    const bool should_show = show && m_layout == ESettingsLayout::Old;
    if (should_show)
        update_prepare_action_bar_content();
    if (m_prepare_action_bar->IsShown() == should_show)
        return;

    m_prepare_action_bar->Show(should_show);
    if (m_main_sizer)
        m_main_sizer->Layout();
    Layout();
    // The notebook page is sized separately from its controller. Its earlier
    // selection event can see the old client height while the frame is laying
    // out the newly visible bar. Refit the selected page after native layout.
    if (m_tabpanel)
        m_tabpanel->PostSizeEvent();
}

namespace {

// Stable child name so the two update paths can recover the second (detail)
// line of the two-tier print estimate without a new MainFrame member.
constexpr const char *PREPARE_ESTIMATE_DETAIL_NAME = "md3_prepare_estimate_detail";

// The window ground the Prepare action bar sits on. The Slice and Print pills
// paint the corners outside their rounded shape with it, so the bar and the
// pills must name the same role: when they drifted apart (the bar moved to
// Surface while the corners stayed on SurfaceContainerLow) every pill showed
// light square corners.
wxColour prepare_bar_surface()
{
    return StateColor::semantic(MD3::Role::Surface);
}

// Roboto Mono 15/500 for the estimate's time line (MD3 Prepare kit line 1).
// Derived from the 14px mono preset so the platform's design-px -> point
// scaling is inherited rather than re-derived.
wxFont prepare_estimate_time_font()
{
    wxFont font = ::Label::Mono_14;
    if (font.IsOk())
        font.SetFractionalPointSize(font.GetFractionalPointSize() * 15.0 / 14.0);
    font.SetNumericWeight(500);
    return font;
}

// Two-tier estimate styling (MD3 Prepare kit §67-70): line 1 = print time in
// Roboto Mono 15/500 OnSurface; line 2 = weight / length in 11px
// OnSurfaceVariant. Applied both at build time and on Rescale/theme rebuild.
// Active-plate chip, board .chip: SecondaryContainer with no border, a 500
// weight 13 px label and a 20 px GridView glyph, 12 / 8 / 14 padding, 12 px
// radius; hover is an 8 % OnSecondaryContainer state layer.
void style_plate_chip(Button *chip)
{
    using R = MD3::Role;
    const wxColour fill = StateColor::semantic(R::SecondaryContainer);
    const wxColour on   = StateColor::semantic(R::OnSecondaryContainer);
    const StateColor background(
        std::pair{prepare_bar_surface(), (int) StateColor::Disabled},
        std::pair{MD3::stateLayer(fill, on, 0.12), (int) StateColor::Pressed},
        std::pair{MD3::stateLayer(fill, on, 0.08), (int) StateColor::Hovered},
        std::pair{fill, (int) StateColor::Normal});
    chip->SetBackgroundColor(background);
    chip->SetBorderColor(StateColor(std::pair{StateColor::semantic(R::SurfaceContainerHighest), (int) StateColor::Disabled},
                                    std::pair{fill, (int) StateColor::Normal}));
    chip->SetBorderWidth(0);
    chip->SetTextColor(StateColor(std::pair{StateColor::semantic(R::Outline), (int) StateColor::Disabled},
                                  std::pair{on, (int) StateColor::Normal}));
    wxFont font = ::Label::Body_13;
    font.SetNumericWeight(500);
    chip->SetFont(font);
    chip->SetPaddingSize(wxSize(chip->FromDIP(12), chip->FromDIP(8)));
    chip->SetCornerRadius(chip->FromDIP(12));
    chip->SetMinSize(chip->FromDIP(wxSize(96, 40)));
}

void style_prepare_estimate(wxStaticText *time_line, wxStaticText *detail_line)
{
    if (time_line) {
        time_line->SetFont(prepare_estimate_time_font());
        time_line->SetForegroundColour(StateColor::semantic(MD3::Role::OnSurface));
    }
    if (detail_line) {
        detail_line->SetFont(::Label::Mono_12); // a number line takes the number face
        detail_line->SetForegroundColour(StateColor::semantic(MD3::Role::OnSurfaceVariant));
    }
}

} // namespace

void MainFrame::place_side_actions()
{
    if (!m_side_tools || !m_side_row_top || !m_side_row_bottom || !m_side_actions || !m_prepare_action_bar)
        return;
    const int width = m_prepare_action_bar->GetClientSize().GetWidth() - 2 * FromDIP(MD3::Metrics::active().padding);
    if (width <= 0)
        return;
    const int actions = m_side_actions->CalcMin().GetWidth();
    int       info    = m_side_row_top->CalcMin().GetWidth();
    if (m_side_actions_on_top)
        info -= actions;
    // The group stays on the top row while the plate, estimate and group fit
    // side by side with a little air; otherwise the whole group moves to a
    // second row, right-aligned, so Slice and Print stay together.
    const bool fits = info + FromDIP(24) + actions <= width;
    if (fits == m_side_actions_on_top)
        return;
    (m_side_actions_on_top ? m_side_row_top : m_side_row_bottom)->Detach(m_side_actions);
    (fits ? m_side_row_top : m_side_row_bottom)->Add(m_side_actions, 0, wxALIGN_CENTER_VERTICAL);
    m_side_tools->Show(m_side_row_bottom, !fits);
    m_side_actions_on_top = fits;
}

void MainFrame::update_prepare_action_bar_content()
{
    update_workflow_print_summary();
    if (!m_prepare_action_bar || !m_plater)
        return;

    int left_sidebar_width = 0;
    int right_sidebar_width = 0;
    Sidebar &sidebar = m_plater->sidebar();
    if (!m_plater->is_sidebar_collapsed() && sidebar.IsShown()) {
        const int sidebar_width = std::max(0, sidebar.GetSize().GetWidth());
        if (m_plater->get_sidebar_docking_state() == Sidebar::Left)
            left_sidebar_width = sidebar_width;
        else if (m_plater->get_sidebar_docking_state() == Sidebar::Right)
            right_sidebar_width = sidebar_width;
    }
    // The spacers are applied at the end of this function, once the estimate
    // labels below have their final text: their width is clamped against what
    // the tool row needs, and the row's minimum depends on that text.

    PartPlateList &plates = m_plater->get_partplate_list();
    PartPlate *plate = plates.get_plate_count() > 0 ? plates.get_curr_plate() : nullptr;
    if (m_prepare_plate_button) {
        if (plate) {
            const wxString plate_label = plate->get_plate_name().empty()
                ? wxString::Format(_L("Plate %d"), plates.get_curr_plate_index() + 1)
                : from_u8(plate->get_plate_name());
            m_prepare_plate_button->SetLabel(plate_label);
            m_prepare_plate_button->SetToolTip(plate_label);
            m_prepare_plate_button->Enable(true);
        } else {
            m_prepare_plate_button->SetLabel(wxEmptyString);
            m_prepare_plate_button->SetToolTip(wxEmptyString);
            m_prepare_plate_button->Enable(false);
        }
    }
    // Per-tab differentiation: the bar now shows on both plater tabs (Prepare
    // and Preview). Adding a plate is a Prepare-only affordance, so its button
    // hides on Preview; the plate picker, estimate, Slice pill (re-slicing from
    // Preview is legitimate) and Print button stay on both tabs.
    const bool on_preview = m_tabpanel != nullptr && m_tabpanel->GetSelection() == tpPreview;
    if (m_prepare_add_plate_button) {
        m_prepare_add_plate_button->Show(!on_preview);
        m_prepare_add_plate_button->Enable(m_plater->can_add_plate());
    }

    if (m_prepare_estimate_label) {
        // Two-tier estimate (MD3 Prepare kit §67-70): line 1 is the print time,
        // line 2 is the material weight / length ("23.4 g · 7.85 m").
        wxString time_text = _L("Not sliced");
        wxString detail_text;
        if (plate && plate->is_slice_result_valid()) {
            if (GCodeProcessorResult *result = plate->get_slice_result(); result != nullptr && !result->print_statistics.modes.empty()) {
                const float seconds = result->print_statistics.modes.front().time;
                double grams  = 0.0;
                double meters = 0.0;
                if (auto *print = plate->fff_print(); print != nullptr) {
                    grams  = print->print_statistics().total_weight;
                    meters = print->print_statistics().total_used_filament / 1000.0; // mm -> m
                }
                if (seconds > 0.0f) {
                    time_text = from_u8(short_time(get_time_dhms(seconds)));
                    if (grams > 0.0)
                        detail_text = wxString::Format("%.1f g", grams);
                    if (meters > 0.0) {
                        if (!detail_text.empty())
                            detail_text += wxString::FromUTF8(" \xC2\xB7 "); // middle dot
                        detail_text += wxString::Format("%.2f m", meters);
                    }
                }
            }
        }
        // A duration is a number and keeps the monospace face; "Not sliced" is
        // a sentence, so it uses the body face in the muted colour.
        const bool has_time = !detail_text.empty() || time_text != _L("Not sliced");
        m_prepare_estimate_label->SetFont(has_time ? prepare_estimate_time_font() : ::Label::Body_13);
        m_prepare_estimate_label->SetForegroundColour(
            StateColor::semantic(has_time ? MD3::Role::OnSurface : MD3::Role::OnSurfaceVariant));
        m_prepare_estimate_label->SetLabel(time_text);
        if (wxWindow *detail = m_prepare_action_bar->FindWindow(PREPARE_ESTIMATE_DETAIL_NAME))
            static_cast<wxStaticText *>(detail)->SetLabel(detail_text);
    }

    place_side_actions();

    // The canvas-alignment spacers are proportion-0 sizer items and the tool row
    // is proportion 1. Once a row cannot fit every minimum, wxBoxSizer stops
    // distributing and pays the fixed items first, giving the proportional ones
    // only the remainder (wxBoxSizer::RepositionChildren, degenerate case): it
    // truncates the first item that no longer fits and allocates zero to every
    // item after it. At a sidebar-width spacer plus a 344px sidebar on an 832px
    // frame the row was short by 214px, which reached the Slice pill as a 92px
    // window rendering "Slice pl" and the Print pill as a 0px window rendering
    // nothing. Cosmetic alignment with the 3D canvas never outranks a primary
    // action, so the spacers may claim only what the row does not need.
    // The spacers are the row's siblings, not its children, so its minimum is
    // independent of them and reading it here cannot feed back into itself.
    if (m_side_tools) {
        const int bar_width = m_prepare_action_bar->GetClientSize().GetWidth();
        if (bar_width > 0) {
            const int row_min = m_side_tools->CalcMin().GetWidth()
                              + 2 * FromDIP(MD3::Metrics::active().padding);
            const int spare = std::max(0, bar_width - row_min);
            left_sidebar_width  = std::min(left_sidebar_width, spare);
            right_sidebar_width = std::min(right_sidebar_width, spare);
        }
    }
    if (m_prepare_left_sidebar_spacer)
        m_prepare_left_sidebar_spacer->SetMinSize(wxSize(left_sidebar_width, 0));
    if (m_prepare_right_sidebar_spacer)
        m_prepare_right_sidebar_spacer->SetMinSize(wxSize(right_sidebar_width, 0));

    if (wxSizer *sizer = m_prepare_action_bar->GetSizer())
        sizer->Layout();
    m_prepare_action_bar->Layout();
    // Wrapped action rows grow vertically instead of truncating primary actions.
    if (m_side_tools) {
        const int height = std::max(FromDIP(MD3::Metrics::prepare_actions_height),
                                   m_side_tools->CalcMin().GetHeight() + FromDIP(12));
        if (m_prepare_action_bar->GetMinSize().GetHeight() != height) {
            m_prepare_action_bar->SetMinSize(wxSize(-1, height));
            if (m_main_sizer) m_main_sizer->Layout();
            if (m_tabpanel) m_tabpanel->PostSizeEvent();
        }
    }
    m_prepare_action_bar->Refresh(false);

    // wx zero-sizes a starved child in silence, so a lost primary action leaves
    // no trace but the screenshot. Record the shortfall when the row is still
    // over-subscribed after the clamp (a frame narrower than the row's own
    // minimum, where there is nothing left to reclaim). Only a changed shortfall
    // is reported, so dragging a too-narrow frame cannot flood the log.
    if (m_side_tools) {
        const int row_min = m_side_tools->CalcMin().GetWidth();
        const int row_got = m_side_tools->GetSize().GetWidth();
        static int reported_deficit = 0;
        const int  deficit = row_got > 0 && row_got < row_min ? row_min - row_got : 0;
        if (deficit != reported_deficit) {
            reported_deficit = deficit;
            if (deficit > 0)
                BOOST_LOG_TRIVIAL(warning)
                    << "prepare action bar: tool row allocated " << row_got << "px against a "
                    << row_min << "px minimum; wx truncates the first control that no longer fits"
                       " and allocates 0px to every control after it";
        }
    }
}

void MainFrame::update_prepare_action_bar_style()
{
    if (!m_prepare_action_bar || !m_prepare_action_bar_divider)
        return;

    const int bar_height = FromDIP(MD3::Metrics::prepare_actions_height);
    const int divider_height = std::max(1, FromDIP(1));

    m_prepare_action_bar->SetMinSize(wxSize(-1, bar_height));
    m_prepare_action_bar->SetMaxSize(wxDefaultSize);
    // Graphite shell: the plate, estimate and Slice/Print controls float on the
    // window ground under the canvas instead of sitting on a separate band.
    const wxColour bar_bg = prepare_bar_surface();
    m_prepare_action_bar->SetBackgroundColour(bar_bg);

    // Re-seed every direct child's window background with the bar surface. The
    // children were created BEFORE the bar's themed background landed, so their
    // Create-time snapshots kept the stock light panel grey — in dark mode that
    // showed as white squares behind the rounded controls (expand button, the
    // dashed add-plate pill corners) and as light slabs behind the transparent
    // slice/print sub-panels. The divider and the vertical split rule are the
    // two children whose backgrounds ARE their visible content, so they keep
    // their OutlineVariant fills (re-applied just below).
    for (wxWindow *child : m_prepare_action_bar->GetChildren()) {
        if (child == m_prepare_action_bar_divider || child == m_prepare_split_line)
            continue;
        child->SetBackgroundColour(bar_bg);
    }

    m_prepare_action_bar_divider->SetMinSize(wxSize(-1, divider_height));
    m_prepare_action_bar_divider->SetMaxSize(wxSize(-1, divider_height));
    m_prepare_action_bar_divider->SetBackgroundColour(StateColor::semantic(MD3::Role::OutlineVariant));
    // Graphite shell: no hairline between the canvas and the floating controls.
    m_prepare_action_bar_divider->Hide();

    if (m_prepare_split_line) {
        // Re-apply the OutlineVariant tone and DPI-scaled geometry so the divider
        // stays theme-correct and crisp across monitor/DPI changes.
        m_prepare_split_line->SetBackgroundColour(StateColor::semantic(MD3::Role::OutlineVariant));
        m_prepare_split_line->SetMinSize(wxSize(FromDIP(1), FromDIP(22)));
    }
    if (m_prepare_expand_btn) {
        // Re-derive the ghost IconButton's neutral rest fill/geometry now that the
        // bar's surface is applied (Rescale re-runs the MD3 styling), keeping it
        // theme- and DPI-correct.
        m_prepare_expand_btn->Rescale();
    }

    if (m_prepare_plate_button) {
        style_plate_chip(m_prepare_plate_button);
        m_prepare_plate_button->Rescale();
    }
    if (m_prepare_add_plate_button) {
        // Add-plate (MD3 digest 3.2): dashed 1px Outline border, transparent
        // (bar-surface) fill, 12px radius, OnSurfaceVariant glyph.
        const StateColor background(
            std::pair{StateColor::semantic(MD3::Role::SurfaceContainerHigh), (int) StateColor::Hovered},
            std::pair{bar_bg, (int) StateColor::Normal});
        m_prepare_add_plate_button->SetBackgroundColor(background);
        m_prepare_add_plate_button->SetBorderColor(StateColor(StateColor::semantic(MD3::Role::Outline)));
        m_prepare_add_plate_button->SetBorderWidth(FromDIP(1));
        m_prepare_add_plate_button->SetBorderStyle(wxPENSTYLE_SHORT_DASH);
        m_prepare_add_plate_button->SetTextColor(StateColor(StateColor::semantic(MD3::Role::OnSurfaceVariant)));
        m_prepare_add_plate_button->SetCornerRadius(FromDIP(12));
        m_prepare_add_plate_button->SetMinSize(FromDIP(wxSize(40, 40)));
        m_prepare_add_plate_button->Rescale();
    }
    if (m_prepare_estimate_label) {
        // Two-tier print estimate (MD3 Prepare kit §67-70): time line in Roboto
        // Mono 15/500 OnSurface, weight/length line in 11px OnSurfaceVariant.
        wxStaticText *detail = nullptr;
        if (wxWindow *w = m_prepare_action_bar->FindWindow(PREPARE_ESTIMATE_DETAIL_NAME))
            detail = static_cast<wxStaticText *>(w);
        style_prepare_estimate(m_prepare_estimate_label, detail);
        m_prepare_estimate_label->SetMinSize(FromDIP(wxSize(118, -1)));
    }

    // wxSizer borders are pixel values, so refresh the horizontal inset when
    // the window crosses monitors with different DPI scales.
    if (wxSizer* sizer = m_prepare_action_bar->GetSizer()) {
        if (wxSizerItem* content = sizer->GetItem(static_cast<size_t>(1)); content && content->GetSizer()) {
            if (wxSizerItem *actions = content->GetSizer()->GetItem(static_cast<size_t>(1)))
                actions->SetBorder(FromDIP(MD3::Metrics::active().padding));
        }
        sizer->Layout();
    }

    update_prepare_action_bar_content();
    m_prepare_action_bar->Refresh(false);
    m_prepare_action_bar_divider->Refresh(false);
}

void MainFrame::init_tabpanel()
{
    // wxNB_NOPAGETHEME: Disable Windows Vista theme for the Notebook background. The theme performance is terrible on Windows 10
    // with multiple high resolution displays connected.
   // BBS
    {
        PERF_TRACE("startup.mainframe.notebook");
        m_prepare_action_bar = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE);
        m_prepare_action_bar_divider = new wxPanel(m_prepare_action_bar, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE);
        m_side_tools = create_side_tools(m_prepare_action_bar);

        auto* action_bar_sizer = new wxBoxSizer(wxVERTICAL);
        auto* action_row_sizer = new wxBoxSizer(wxHORIZONTAL);
        m_prepare_left_sidebar_spacer = action_row_sizer->Add(0, 0, 0);
        action_row_sizer->Add(m_side_tools, 1, wxEXPAND | wxLEFT | wxRIGHT,
                              FromDIP(MD3::Metrics::active().padding));
        m_prepare_right_sidebar_spacer = action_row_sizer->Add(0, 0, 0);
        action_bar_sizer->Add(m_prepare_action_bar_divider, 0, wxEXPAND);
        action_bar_sizer->Add(action_row_sizer, 1, wxEXPAND);
        m_prepare_action_bar->SetSizer(action_bar_sizer);
        // The spacer clamp in update_prepare_action_bar_content() is a function of
        // the bar's own width, and no other path re-runs it when only the frame
        // width changes: the sidebar hooks below fire on sidebar events, and a
        // fixed-width sidebar does not resize when the frame is merely made
        // narrower. Re-running the content pass here cannot re-enter, because it
        // only lays the bar's children out; wrapped rows can increase its height
        // while its width comes from m_main_sizer. The width guard keeps an interactive drag from
        // re-running it for events that carry no new width.
        m_prepare_action_bar->Bind(wxEVT_SIZE, [this, last_width = -1](wxSizeEvent &event) mutable {
            event.Skip();
            const int width = event.GetSize().GetWidth();
            if (width == last_width)
                return;
            last_width = width;
            CallAfter([this]() { update_prepare_action_bar_content(); });
        });
        update_prepare_action_bar_style();
        m_prepare_action_bar->Hide();

        // Graphite shell: workspaces live in a left navigation rail.
        m_tabpanel = new Notebook(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, nullptr, wxNB_LEFT | wxTAB_TRAVERSAL | wxNB_NOPAGETHEME);
        // Match the tab-bar (ButtonsListCtrl) Surface role; the strip repaints over it.
        m_tabpanel->SetBackgroundColour(StateColor::semantic(MD3::Role::Surface));

#ifndef __WXOSX__ // Don't call SetFont under OSX to avoid name cutting in ObjectList
        m_tabpanel->SetFont(Slic3r::GUI::wxGetApp().normal_font());
#endif
        m_tabpanel->Hide();
        m_settings_dialog.set_tabpanel(m_tabpanel);
    }

    m_tabpanel->Bind(wxEVT_NOTEBOOK_PAGE_CHANGING, [this](wxBookCtrlEvent& e) {
        int old_sel = e.GetOldSelection();
        int new_sel = e.GetSelection();

        //if (bool test = false) {
        //    SupportRecommendDialog* dialog = new SupportRecommendDialog(nullptr, _L("Notice"));;

        //    wxArrayString params;
        //    params.Add(wxString::FromUTF8("支撑独立层高：关闭"));
        //    params.Add(wxString::FromUTF8("支撑独立层高：关闭"));
        //    params.Add(wxString::FromUTF8("支撑独立层高：关闭"));
        //    params.Add(wxString::FromUTF8("支撑独立层高：关闭"));
        //    params.Add(wxString::FromUTF8("支撑独立层高：关闭"));
        //    params.Add(wxString::FromUTF8("支撑独立层高：关闭"));
        //    params.Add(wxString::FromUTF8("支撑独立层高：关闭"));
        //    params.Add(wxString::FromUTF8("支撑独立层高：关闭"));
        //    params.Add(wxString::FromUTF8("支撑独立层高：关闭"));

        //    std::vector<wxString> objects;
        //    for (int i = 0; i < 10; i++) {
        //        objects.push_back("ABCABCABCABC");
        //    }

        //    std::vector<std::tuple<int, wxColour, wxString>> mainMat;
        //    mainMat.push_back(std::make_tuple(2, *wxRED, "Bambu PLA Basic"));
        //    mainMat.push_back(std::make_tuple(5, *wxBLUE, "Bambu PLA Basic"));
        //    mainMat.push_back(std::make_tuple(3, *wxGREEN, "Bambu PLA Basic"));
        //    mainMat.push_back(std::make_tuple(1, *wxWHITE, "Bambu PLA Basic"));

        //    dialog->AddSupportComboCard(objects, mainMat, std::make_tuple(1, *wxWHITE, "Bambu PLA Basic"), params);
        //    dialog->AddSupportComboCard(objects, mainMat, std::make_tuple(1, *wxWHITE, "Bambu PLA Basic"), params);
        //    dialog->ShowModal();
        //}

        if (old_sel != wxNOT_FOUND &&
            new_sel != old_sel &&
            m_project != nullptr &&
            m_tabpanel->GetPage((size_t)old_sel) == m_project &&
            !confirm_project_page_can_leave([this, new_sel] { m_tabpanel->SetSelection(new_sel); })) {
            e.Veto();
            return;
        }
        if (wxGetApp().preset_bundle &&
            wxGetApp().preset_bundle->printers.get_edited_preset().is_bbl_vendor_preset(wxGetApp().preset_bundle) &&
            new_sel == tpMonitor) {
            if (!wxGetApp().getAgent()) {
                e.Veto();
                BOOST_LOG_TRIVIAL(info) << boost::format("skipped tab switch from %1% to %2%, lack of network plugins") %
                    old_sel % new_sel;
                // Installing by itself: the notice shows progress, and the
                // Device page opens normally once the plug-in is ready.
                if (NetworkPluginInstaller::automatic() && NetworkPluginInstaller::request(true))
                    return;
                if (m_plater) {
                    wxCommandEvent* evt = new wxCommandEvent(EVT_INSTALL_PLUGIN_HINT);
                    wxQueueEvent(m_plater, evt);
                }
                if (m_confirm_download_plugin_dlg == nullptr){
                    m_confirm_download_plugin_dlg = new SecondaryCheckDialog(this, wxID_ANY, _L("Install network plug-in"), SecondaryCheckDialog::ButtonStyle::ONLY_CONFIRM);
                    m_confirm_download_plugin_dlg->SetSize(wxSize(FromDIP(270), FromDIP(158)));
                    m_confirm_download_plugin_dlg->update_text(_L("Please Install network plug-in before log in."));
                    m_confirm_download_plugin_dlg->update_btn_label(_L("Install Network Plug-in"), "");

                    m_confirm_download_plugin_dlg->Bind(EVT_SECONDARY_CHECK_CONFIRM, [this](wxCommandEvent& e) {
                        this->m_confirm_download_plugin_dlg->Close();
                        wxGetApp().ShowDownNetPluginDlg();
                        return;
                        });
                }
                int xPos = GetRect().GetX() + (GetSize().x - m_confirm_download_plugin_dlg->GetSize().x) / 2;
                int yPos = GetRect().GetY() + (GetSize().y - m_confirm_download_plugin_dlg->GetSize().y) / 2;
                m_confirm_download_plugin_dlg->SetPosition(wxPoint(xPos, yPos));
                m_confirm_download_plugin_dlg->on_show();
            }
        }
        else {
            if (new_sel == tpMonitor && wxGetApp().preset_bundle != nullptr) {
                auto cfg = wxGetApp().preset_bundle->printers.get_edited_preset().config;
                wxString url;
                if (cfg.has("print_host_webui") && !cfg.opt_string("print_host_webui").empty()) {
                    url = cfg.opt_string("print_host_webui");
                } else if (cfg.has("print_host") && !cfg.opt_string("print_host").empty()) {
                    url = cfg.opt_string("print_host");
                }
                else {
                    ;
                }
                if (url.empty()) {
                    wxString url = wxString::Format("file://%s/web/device/missing_connection.html?lang=%s",
                                                    from_u8(resources_dir()), wxGetApp().current_local_web_language());
                    m_printer_view->load_url(url);
                }
            }
        }
    });

#ifdef __WXMSW__
    m_tabpanel->Bind(wxEVT_BOOKCTRL_PAGE_CHANGED, [this](wxBookCtrlEvent& e) {
#else
    m_tabpanel->Bind(wxEVT_NOTEBOOK_PAGE_CHANGED, [this](wxBookCtrlEvent& e) {
#endif
        if (e.GetEventObject() != m_tabpanel){
            return;// The event maybe from child TabPanel
        }

        //BBS
        wxWindow* panel = m_tabpanel->GetCurrentPage();
        int sel = m_tabpanel->GetSelection();
        // The navigation strip is chrome rendered ABOVE the per-workspace
        // data-scheme scope, so its accent must ALWAYS stay the brand/seed value
        // (MD3 §4/§13). Only the workspace body/canvas adopts the Preview/Device
        // scheme; the tab bar never does, so it is pinned to Brand here rather
        // than switched with the selected page.
        m_tabpanel->GetBtnsListCtrl()->SetColorScheme(MD3::ColorScheme::Brand);
        //wxString page_text = m_tabpanel->GetPageText(sel);
        m_last_selected_tab = m_tabpanel->GetSelection();
        if (panel == m_plater) {
            if (sel == tp3DEditor) {
                wxPostEvent(m_plater, SimpleEvent(EVT_GLVIEWTOOLBAR_3D));
                m_param_panel->OnActivate();
            }
            else if (sel == tpPreview) {
                wxPostEvent(m_plater, SimpleEvent(EVT_GLVIEWTOOLBAR_PREVIEW));
                m_param_panel->OnActivate();
            }
        }

        //else if (panel == m_param_panel)
        //    m_param_panel->OnActivate();
        else if (panel == m_workflow_print) {
            // Review is observational. Do not select Preview, which can initiate slicing.
            update_workflow_print_summary();
        }
        else if (panel == m_monitor) {
            //monitor
            NetworkAgent* agent = GUI::wxGetApp().getAgent();
            if (agent)
                agent->track_update_property("select_device_page", std::to_string(++select_device_page_count));
            m_monitor->on_activate();
        }
        else if (panel == m_web_device) {
#if defined(__WXOSX__)
            // Defer hash navigation until after the notebook paints (macOS + WKWebView).
            CallAfter([this]() {
                if (m_web_device && m_tabpanel && m_tabpanel->GetCurrentPage() == m_web_device)
                    m_web_device->NavigateTo("/filament_manager", /*re_init=*/true);
            });
#else
            // Switching back to this tab: re-run init() to pick up changes.
            m_web_device->NavigateTo("/filament_manager", /*re_init=*/true);
#endif
        }

        // The Slice/Print actions serve both plater workflows: users slice on
        // Prepare and print (or re-slice) from Preview. Keep the entire bar in
        // sync with the selected page so programmatic tab changes and layout
        // rebuilds cannot leave individual controls behind; Prepare-only
        // affordances (add plate) are toggled per-tab inside
        // update_prepare_action_bar_content(), which show_option() runs.
        show_option(sel == tp3DEditor || sel == tpPreview);
#if defined(__WXOSX__)
        // macOS root cause fix: suspend the Filament Manager WKWebView whenever it
        // is not the visible tab. Its live React SPA, if left mounted in a hidden
        // webview, keeps the CFRunLoop busy and starves wxEVT_IDLE app-wide, which
        // freezes the 3D canvas / tab switching on the prepare page and breaks the
        // language-switch GUI rebuild. Returning to the tab reloads it (NavigateTo).
        if (m_web_device && panel != m_web_device)
            m_web_device->Suspend();
#endif
#ifndef __APPLE__
        if (sel == tp3DEditor) {
            m_topbar->EnableUndoRedoItems();
        }
        else {
            m_topbar->DisableUndoRedoItems();
        }
#endif
#ifndef __WXGTK__
        // macOS: avoid moving first responder into WKWebView on Filament Manager (STUDIO-18111).
        if (panel
#if defined(__WXOSX__)
            && panel != m_web_device
#endif
        )
            panel->SetFocus();
#endif
    });

    if (wxGetApp().is_editor()) {
        {
            PERF_TRACE("startup.mainframe.webview_home");
            m_webview = new WebViewPanel(m_tabpanel);
            Bind(EVT_LOAD_URL, [this](wxCommandEvent &evt) {
                wxString url = evt.GetString();
                select_tab(MainFrame::tpHome);
                m_webview->load_url(url);
            });
            m_tabpanel->AddPage(m_webview, _L("Home"), "tab_home_active", "tab_home_active", false);
            m_tabpanel->SetPageToolTip(tpHome, _L("Home"));
        }
        {
            PERF_TRACE("startup.mainframe.params_panel");
            m_param_panel = new ParamsPanel(m_tabpanel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBK_LEFT | wxTAB_TRAVERSAL);
        }
    }

    {
        PERF_TRACE("startup.mainframe.plater");
        m_plater = new Plater(this, this);
        m_plater->SetBackgroundColour(StateColor::semantic(MD3::Role::SurfaceDim));
        m_plater->Hide();

        wxGetApp().plater_ = m_plater;
    }

    // Keep the bottom action row aligned with the live docked sidebar and the
    // selected plate without hard-coding the Material sidebar width. These
    // events also cover sidebar collapse/restore and user resizing.
    m_plater->sidebar().Bind(wxEVT_SIZE, [this](wxSizeEvent &event) {
        CallAfter([this]() { update_prepare_action_bar_content(); });
        event.Skip();
    });
    m_plater->sidebar().Bind(wxEVT_SHOW, [this](wxShowEvent &event) {
        CallAfter([this]() { update_prepare_action_bar_content(); });
        event.Skip();
    });
    m_plater->Bind(EVT_GLCANVAS_PLATE_SELECT, [this](SimpleEvent &event) {
        CallAfter([this]() { update_prepare_action_bar_content(); });
        event.Skip();
    });

    {
        PERF_TRACE("startup.mainframe.preset_tabs");
        create_preset_tabs();
    }

        //BBS add pages
    {
        PERF_TRACE("startup.mainframe.monitor");
        m_monitor = new MonitorPanel(m_tabpanel, wxID_ANY, wxDefaultPosition, wxDefaultSize);
        m_monitor->SetBackgroundColour(StateColor::semantic(MD3::Role::SurfaceDim));
        m_tabpanel->AddPage(m_monitor, _L("Monitor"), std::string("tab_monitor_active"), std::string("tab_monitor_active"), false);
    }

    {
        PERF_TRACE("startup.mainframe.printer_view");
        m_printer_view = new PrinterWebView(m_tabpanel);
        Bind(EVT_LOAD_PRINTER_URL, [this](wxCommandEvent &evt) {
            wxString url = evt.GetString();
            //select_tab(MainFrame::tpMonitor);
            m_printer_view->load_url(url);
        });
        m_printer_view->Hide();
    }

    if (wxGetApp().is_enable_multi_machine()) {
        PERF_TRACE("startup.mainframe.multi_machine");
        m_multi_machine = new MultiMachinePage(m_tabpanel, wxID_ANY, wxDefaultPosition, wxDefaultSize);
        m_multi_machine->SetBackgroundColour(StateColor::semantic(MD3::Role::SurfaceDim));
        // TODO: change the bitmap
        m_tabpanel->AddPage(m_multi_machine, _L("Multi-device"), std::string("tab_multi_active"), std::string("tab_multi_active"), false);
    }

    {
        PERF_TRACE("startup.mainframe.project_panel");
        m_project = new ProjectPanel(m_tabpanel, wxID_ANY, wxDefaultPosition, wxDefaultSize);
        m_project->workspace_panel()->set_member_open_handler(
            [this](const WorkspaceMemberSelection& selection) { open_workspace_member(selection); });
        m_project->SetBackgroundColour(StateColor::semantic(MD3::Role::SurfaceDim));
        m_tabpanel->AddPage(m_project, _L("Project"), std::string("tab_auxiliary_avtice"), std::string("tab_auxiliary_avtice"), false);
    }

    {
        PERF_TRACE("startup.mainframe.calibration_panel");
        m_calibration = new CalibrationPanel(m_tabpanel, wxID_ANY, wxDefaultPosition, wxDefaultSize);
        m_calibration->SetBackgroundColour(StateColor::semantic(MD3::Role::SurfaceDim));
        m_tabpanel->AddPage(m_calibration, _L("Calibration"), std::string("tab_calibration_active"), std::string("tab_calibration_active"), false);
    }

    if (!wxGetApp().is_fila_manager_disabled()) {
        PERF_TRACE("startup.mainframe.filament_manager_page");
        m_web_device = new DeviceWebPage(m_tabpanel);
        m_tabpanel->AddPage(m_web_device, _L("Filament"), std::string("tab_filament_active"), std::string("tab_filament_active"), false);
    }

    // Append review so existing page IDs and palette destinations stay stable.
    m_workflow_print = new WorkflowPrintPanel(m_tabpanel,
        [this]() { return workflow_print_summary(); },
        [this](WorkflowPrint::Action action, wxWindow* anchor) { run_workflow_print_action(action, anchor); });
    m_workflow_print->Hide();
    m_tabpanel->AddPage(m_workflow_print, _L("Print"), "tab_monitor_active", "tab_monitor_active", false);

    // Settings is a navigation action rather than a synthetic notebook page.
    // This preserves every established TabPosition/page index while matching
    // the Material navigation model used by the main workspaces.
    m_tabpanel->AddNavigationAction(_L("Select Printer"), "printer", [this](wxWindow *anchor) {
        show_printer_selector(anchor);
    });
    m_tabpanel->AddNavigationAction(_L("Settings"), "settings", [](wxWindow *) {
        wxGetApp().open_preferences();
    });

    if (m_plater) {
        // Skip sync on_config_change here: GUI_App suspends it across MainFrame
        // + load_current_presets and applies full_config once before Show().
        auto full_config = wxGetApp().preset_bundle->full_config();
        // nozzle_diameter is undefined when SLA printer is selected
        // BBS
        if (full_config.has("filament_colour")) {
            m_plater->on_filament_count_change(full_config.option<ConfigOptionStrings>("filament_colour")->values.size());
        }
    }
}


// OrcaSlicer
void MainFrame::show_device(bool bBBLPrinter) {
  if (m_tabpanel->GetPage(tpMonitor) != m_monitor &&
      m_tabpanel->GetPage(tpMonitor) != m_printer_view) {
    BOOST_LOG_TRIVIAL(error) << "Failed to find device tab";
    return;
  }
  if (bBBLPrinter) {
    if (m_tabpanel->GetPage(tpMonitor) != m_monitor) {
        m_printer_view->Show(false);
        m_monitor->Show(false);
        m_tabpanel->RemovePage(tpMonitor);
        m_tabpanel->InsertPage(tpMonitor, m_monitor, _L("Monitor"),
                             std::string("tab_monitor_active"),
                             std::string("tab_monitor_active"), false);
    }
  } else {
    if (m_tabpanel->GetPage(tpMonitor) != m_printer_view) {
        m_printer_view->Show(false);
        m_monitor->Show(false);
        m_tabpanel->RemovePage(tpMonitor);
        m_tabpanel->InsertPage(tpMonitor, m_printer_view, _L("Monitor"),
                          std::string("tab_monitor_active"),
                          std::string("tab_monitor_active"), false);
    }
  }
  // Re-register the visual role after replacing the monitor page in place.
  m_tabpanel->SetWorkflowPages(tp3DEditor, tpPreview, m_tabpanel->FindPage(m_workflow_print), tpMonitor);
}


bool MainFrame::preview_only_hint()
{
    if (m_plater && (m_plater->only_gcode_mode() || (m_plater->using_exported_file()))) {
        BOOST_LOG_TRIVIAL(info) << boost::format("skipped tab switch from %1% to %2% in preview mode")%m_tabpanel->GetSelection() %tp3DEditor;

        ConfirmBeforeSendDialog confirm_dlg(this, wxID_ANY, _L("Warning"));
        confirm_dlg.Bind(EVT_SECONDARY_CHECK_CONFIRM, [this](wxCommandEvent& e) {
            preview_only_to_editor = true;
        });
        confirm_dlg.update_btn_label(_L("Yes"), _L("No"));
        auto filename = m_plater->get_preview_only_filename();

        confirm_dlg.update_text(filename + " " + _L("will be closed before creating a new model. Do you want to continue?"));
        confirm_dlg.on_show();
        if (preview_only_to_editor) {
            m_plater->new_project();
            preview_only_to_editor = false;
        }

        return false;
    }

    return true;
}

#ifdef WIN32
void MainFrame::register_win32_callbacks()
{
    //static GUID GUID_DEVINTERFACE_USB_DEVICE  = { 0xA5DCBF10, 0x6530, 0x11D2, 0x90, 0x1F, 0x00, 0xC0, 0x4F, 0xB9, 0x51, 0xED };
    //static GUID GUID_DEVINTERFACE_DISK        = { 0x53f56307, 0xb6bf, 0x11d0, 0x94, 0xf2, 0x00, 0xa0, 0xc9, 0x1e, 0xfb, 0x8b };
    //static GUID GUID_DEVINTERFACE_VOLUME      = { 0x71a27cdd, 0x812a, 0x11d0, 0xbe, 0xc7, 0x08, 0x00, 0x2b, 0xe2, 0x09, 0x2f };
    static GUID GUID_DEVINTERFACE_HID           = { 0x4D1E55B2, 0xF16F, 0x11CF, 0x88, 0xCB, 0x00, 0x11, 0x11, 0x00, 0x00, 0x30 };

    // Register USB HID (Human Interface Devices) notifications to trigger the 3DConnexion enumeration.
    DEV_BROADCAST_DEVICEINTERFACE NotificationFilter = { 0 };
    NotificationFilter.dbcc_size = sizeof(DEV_BROADCAST_DEVICEINTERFACE);
    NotificationFilter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
    NotificationFilter.dbcc_classguid = GUID_DEVINTERFACE_HID;
    m_hDeviceNotify = ::RegisterDeviceNotification(this->GetHWND(), &NotificationFilter, DEVICE_NOTIFY_WINDOW_HANDLE);

// or register for file handle change?
//      DEV_BROADCAST_HANDLE NotificationFilter = { 0 };
//      NotificationFilter.dbch_size = sizeof(DEV_BROADCAST_HANDLE);
//      NotificationFilter.dbch_devicetype = DBT_DEVTYP_HANDLE;

    // Using Win32 Shell API to register for media insert / removal events.
    LPITEMIDLIST ppidl;
    if (SHGetSpecialFolderLocation(this->GetHWND(), CSIDL_DESKTOP, &ppidl) == NOERROR) {
        SHChangeNotifyEntry shCNE;
        shCNE.pidl       = ppidl;
        shCNE.fRecursive = TRUE;
        // Returns a positive integer registration identifier (ID).
        // Returns zero if out of memory or in response to invalid parameters.
        m_ulSHChangeNotifyRegister = SHChangeNotifyRegister(this->GetHWND(),        // Hwnd to receive notification
            SHCNE_DISKEVENTS,                                                       // Event types of interest (sources)
            SHCNE_MEDIAINSERTED | SHCNE_MEDIAREMOVED,
            //SHCNE_UPDATEITEM,                                                     // Events of interest - use SHCNE_ALLEVENTS for all events
            WM_USER_MEDIACHANGED,                                                   // Notification message to be sent upon the event
            1,                                                                      // Number of entries in the pfsne array
            &shCNE);                                                                // Array of SHChangeNotifyEntry structures that
                                                                                    // contain the notifications. This array should
                                                                                    // always be set to one when calling SHChnageNotifyRegister
                                                                                    // or SHChangeNotifyDeregister will not work properly.
        assert(m_ulSHChangeNotifyRegister != 0);    // Shell notification failed
    } else {
        // Failed to get desktop location
        assert(false);
    }

    {
        static constexpr int device_count = 1;
        RAWINPUTDEVICE devices[device_count] = { 0 };
        // multi-axis mouse (SpaceNavigator, etc.)
        devices[0].usUsagePage = 0x01;
        devices[0].usUsage = 0x08;
        if (! RegisterRawInputDevices(devices, device_count, sizeof(RAWINPUTDEVICE)))
            BOOST_LOG_TRIVIAL(error) << "RegisterRawInputDevices failed";
    }
}
#endif // _WIN32

void MainFrame::create_preset_tabs()
{
    wxGetApp().update_label_colours_from_appconfig();

    //BBS: GUI refactor
    //m_param_panel = new ParamsPanel(m_tabpanel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBK_LEFT | wxTAB_TRAVERSAL);
    m_param_dialog = new ParamsDialog(m_plater);

    add_created_tab(new TabPrint(m_param_panel), "cog");
    add_created_tab(new TabPrintPlate(m_param_panel), "cog");
    add_created_tab(new TabPrintObject(m_param_panel), "cog");
    add_created_tab(new TabPrintPart(m_param_panel), "cog");
    add_created_tab(new TabPrintLayer(m_param_panel), "cog");
    add_created_tab(new TabFilament(m_param_dialog->panel()), "spool");
    /* BBS work around to avoid appearance bug */
    //add_created_tab(new TabSLAPrint(m_param_panel));
    //add_created_tab(new TabSLAMaterial(m_param_panel));
    add_created_tab(new TabPrinter(m_param_dialog->panel()), "printer");

    m_param_panel->rebuild_panels();
    m_param_dialog->panel()->rebuild_panels();
    //m_tabpanel->AddPage(m_param_panel, "Parameters", "notebook_presets_active");
    //m_tabpanel->InsertPage(tpSettings, m_param_panel, _L("Parameters"), std::string("cog"));
}

void MainFrame::add_created_tab(Tab* panel,  const std::string& bmp_name /*= ""*/)
{
    panel->create_preset_tab();

    if (panel->type() == Preset::TYPE_PLATE) {
        wxGetApp().tabs_list.pop_back();
        wxGetApp().plate_tab = panel;
    }
    // BBS: model config
    if (panel->type() == Preset::TYPE_MODEL) {
        wxGetApp().tabs_list.pop_back();
        wxGetApp().model_tabs_list.push_back(panel);
    }
}

bool MainFrame::is_active_and_shown_tab(wxPanel* panel)
{
    if (panel == m_param_panel)
        panel = m_plater;
    else
        return m_param_dialog->IsShown();

    if (m_tabpanel->GetCurrentPage() != panel)
        return false;
    return true;
}

bool MainFrame::confirm_project_page_can_leave(std::function<void()> retry)
{
    if (m_project == nullptr || !m_project->is_editing_page())
        return true;

    const bool dirty_known = m_project_leave_checked;
    m_project_leave_checked = false;
    bool page_dirty = m_project_leave_dirty;

    if (!dirty_known) {
        // Whether anything actually changed is only known inside the page, and the
        // answer arrives as a separate message, so hold the action back and replay
        // it from the callback.
        const long long now = wxGetUTCTimeMillis().GetValue();
        if (m_project_leave_query_ms == 0 || now - m_project_leave_query_ms < 1500) {
            m_project_leave_query_ms = now;
            m_project->query_unsaved_changes([this, retry](bool dirty) {
                m_project_leave_checked  = true;
                m_project_leave_dirty    = dirty;
                m_project_leave_query_ms = 0;
                CallAfter(retry);
            });
            return false;
        }
        // The page never answered. Prompt rather than risk discarding edits.
        m_project_leave_query_ms = 0;
        page_dirty = true;
    }

    if (!page_dirty)
        return true;

    MessageDialog dlg(this,
                      _L("The current page has unsaved changes. You can continue editing or choose to save/discard before leaving."),
                      _L("Save"),
                      wxYES_NO | wxCANCEL | wxYES_DEFAULT | wxCENTRE);
    dlg.SetButtonLabel(wxID_YES, _L("Save"));
    dlg.SetButtonLabel(wxID_NO, _L("Discard"));
    dlg.SetButtonLabel(wxID_CANCEL, _L("Stay on this page"));
    const int ret = dlg.ShowModal();
    if (ret == wxID_YES) {
        m_project->save_project([this, retry] {
            m_project_leave_checked  = true;
            m_project_leave_dirty    = false;
            CallAfter(retry);
        });
        return false;
    }

    // wxID_NO drops the edits and lets the action through; cancel stays on the page.
    return ret == wxID_NO;
}

bool MainFrame::can_start_new_project() const
{
    /*return m_plater && (!m_plater->get_project_filename(".3mf").IsEmpty() ||
                        GetTitle().StartsWith('*')||
                        wxGetApp().has_current_preset_changes() ||
                        !m_plater->model().objects.empty());*/
    return (m_plater && !m_plater->is_background_process_slicing());
}

bool MainFrame::can_open_project() const
{
    return (m_plater && !m_plater->is_background_process_slicing());
}

bool  MainFrame::can_add_models() const
{
    return (m_plater && !m_plater->is_background_process_slicing() && !m_plater->only_gcode_mode() && !m_plater->using_exported_file());
}

bool MainFrame::can_save() const
{
    return (m_plater != nullptr) &&
        !m_plater->get_view3D_canvas3D()->get_gizmos_manager().is_in_editing_mode(false) &&
        m_plater->is_project_dirty() && !m_plater->using_exported_file() && !m_plater->only_gcode_mode();
}

bool MainFrame::request_slice_and_print(bool dialog_reslice)
{
    if (!m_plater || !m_slice_print_btn) return false;
    update_slice_print_status(eEventSliceUpdate);
    if (!m_slice_print_btn->IsEnabled()) return false;
    const auto* plate = m_plater->get_partplate_list().get_curr_plate();
    const auto index = m_plater->get_partplate_list().get_curr_plate_index();
    const auto model_id = m_plater->model().id();
    CallAfter([this, plate, index, model_id, dialog_reslice] {
        if (!m_plater || !m_slice_print_btn || m_plater->model().id() != model_id ||
            m_plater->get_partplate_list().get_curr_plate_index() != index ||
            m_plater->get_partplate_list().get_curr_plate() != plate) return;
        update_slice_print_status(eEventSliceUpdate);
        if (!m_slice_print_btn->IsEnabled()) return;
        wxCommandEvent event(wxEVT_BUTTON, m_slice_print_btn->GetId());
        event.SetInt(dialog_reslice ? 1 : 0);
        event.SetEventObject(m_slice_print_btn);
        m_slice_print_btn->GetEventHandler()->ProcessEvent(event);
    });
    return true;
}

bool MainFrame::request_slice_and_send()
{
    if (!m_slice_send_btn || !m_slice_send_btn->IsEnabled()) return false;
    wxCommandEvent event(wxEVT_BUTTON, m_slice_send_btn->GetId());
    event.SetEventObject(m_slice_send_btn);
    wxPostEvent(m_slice_send_btn, event);
    return true;
}

bool MainFrame::can_save_as() const
{
    return (m_plater != nullptr) &&
        !m_plater->get_view3D_canvas3D()->get_gizmos_manager().is_in_editing_mode(false) && !m_plater->using_exported_file() && !m_plater->only_gcode_mode();
}

void MainFrame::save_project()
{
    if (m_project_tabbar && m_project_tabbar->GetActive() >= 0) {
        const auto &tab = m_project_tabbar->TabAt(m_project_tabbar->GetActive());
        if (!tab.workspace_bundle_id.empty() && !tab.workspace_member_id.empty()) {
            save_active_workspace_member();
            return;
        }
    }
    save_project_as(m_plater->get_project_filename(".3mf"));
}

bool MainFrame::save_active_workspace_member()
{
    if (!m_plater || !m_project || !m_project_tabbar || m_project_tabbar->GetActive() < 0)
        return false;
    auto &tab = m_project_tabbar->TabAt(m_project_tabbar->GetActive());
    auto *workspace = m_project->workspace_panel();
    if (!workspace || tab.workspace_bundle_id.empty() || tab.workspace_member_id.empty() ||
        workspace->workspace().id != tab.workspace_bundle_id) {
        MessageDialog(this, _L("Open the matching workspace before saving this member."),
                      _L("Save workspace project"), wxOK | wxICON_WARNING).ShowModal();
        return false;
    }
    const std::filesystem::path candidate = std::filesystem::u8path(make_project_tab_snapshot_path());
    if (!m_plater->export_workspace_member_with_history(candidate)) {
        MessageDialog(this, _L("Could not prepare the project and its version history. The workspace was not changed."),
                      _L("Save workspace project"), wxOK | wxICON_WARNING).ShowModal();
        return false;
    }
    if (!workspace->save_member(tab.workspace_bundle_id, tab.workspace_member_id, candidate)) {
        MessageDialog(this, _L("The workspace could not be saved. The previous bundle was preserved and the completed project remains in private recovery staging."),
                      _L("Save workspace project"), wxOK | wxICON_WARNING).ShowModal();
        return false;
    }
    // The tab keeps its private history-owner path across saves. The candidate
    // is only the immutable input to atomic workspace bundle publication.
    const std::string previous_snapshot = tab.snapshot_path;
    tab.snapshot_path.clear();
    if (!previous_snapshot.empty()) {
        std::error_code ignored;
        std::filesystem::remove(std::filesystem::u8path(previous_snapshot), ignored);
    }
    m_plater->reset_project_dirty_after_save();
    m_project_tabbar->SetActiveDirty(false);
    m_project_tabbar->SaveToConfig();
    update_title();
    return true;
}

bool MainFrame::save_project_as(const wxString& filename)
{
    if (m_plater == nullptr)
        return false;
    if (filename.empty())
        return m_plater->save_project(true) == wxID_YES;

    const std::filesystem::path previous_history_identity = m_plater->project_history_identity();
    // Persisted verbatim as a project-history commit message; L() marks it for
    // extraction without translating it (see ProjectHistoryDialog::display_message()).
    m_plater->flush_project_history_pending(L("Project edit before save"), true, true);

    // export_3mf returns a negative value on failure and a non-negative value
    // on success. Converting it directly to bool inverted both common cases
    // (0 became false, -1 became true).
    const int  export_result = m_plater->export_3mf(into_path(filename));
    const bool saved         = export_result >= 0;
    if (saved) {
//        wxGetApp().update_saved_preset_from_current_preset();
        m_plater->reset_project_dirty_after_save();
        m_plater->capture_saved_project_history(filename, previous_history_identity);
    }
    return saved;
}

void MainFrame::show_project_history()
{
    if (m_plater == nullptr)
        return;

    // list_versions is submitted to the same serialized worker as commits.
    // Flush and wait here so the dialog's list job is ordered after the latest
    // completed UI edit instead of presenting a stale HEAD.
    if (!m_plater->flush_project_history_pending(L("Project edit before opening version history"), false, true)) {
        MessageDialog(this, _L("Version history is waiting for the current operation to finish. Try again when it completes."),
                      _L("Version history"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }

    ProjectHistoryDialog dialog(this, m_plater);
    if (dialog.ShowModal() != wxID_APPLY)
        return;

    const std::filesystem::path restored_snapshot = dialog.release_restored_snapshot();
    if (restored_snapshot.empty()) {
        MessageDialog(this, _L("The selected project version could not be prepared."),
                      _L("Version history"), wxOK | wxICON_WARNING).ShowModal();
        return;
    }

    const bool restored = m_plater->restore_project_history_snapshot(restored_snapshot);

    std::error_code cleanup_error;
    std::filesystem::remove(restored_snapshot, cleanup_error);
    cleanup_error.clear();
    std::filesystem::remove(restored_snapshot.parent_path(), cleanup_error);

    if (!restored) {
        MessageDialog(this, _L("The selected version was not restored."),
                      _L("Version history"), wxOK | wxICON_INFORMATION).ShowModal();
    }
}

bool MainFrame::can_upload() const
{
    return true;
}

bool MainFrame::can_export_model() const
{
    return (m_plater != nullptr) && !m_plater->model().objects.empty();
}

bool MainFrame::can_export_toolpaths() const
{
    return (m_plater != nullptr) && (m_plater->printer_technology() == ptFFF) && m_plater->is_preview_shown() && m_plater->is_preview_loaded() && m_plater->has_toolpaths_to_export();
}

bool MainFrame::can_export_supports() const
{
    if ((m_plater == nullptr) || (m_plater->printer_technology() != ptSLA) || m_plater->model().objects.empty())
        return false;

    bool can_export = false;
    const PrintObjects& objects = m_plater->sla_print().objects();
    for (const SLAPrintObject* object : objects)
    {
        if (object->has_mesh(slaposPad) || object->has_mesh(slaposSupportTree))
        {
            can_export = true;
            break;
        }
    }
    return can_export;
}

bool MainFrame::can_export_gcode() const
{
    if (m_plater == nullptr)
        return false;

    if (m_plater->model().objects.empty())
        return false;

    if (m_plater->is_export_gcode_scheduled())
        return false;

    // TODO:: add other filters
    PartPlateList &part_plate_list = m_plater->get_partplate_list();
    PartPlate *current_plate = part_plate_list.get_curr_plate();
    if (!current_plate->is_slice_result_ready_for_print())
        return false;

    return true;
}

bool MainFrame::can_export_all_gcode() const
{
    if (m_plater == nullptr)
        return false;

    if (m_plater->model().objects.empty())
        return false;

    if (m_plater->is_export_gcode_scheduled())
        return false;

    // TODO:: add other filters
    PartPlateList& part_plate_list = m_plater->get_partplate_list();
    return part_plate_list.is_all_slice_results_ready_for_print();
}

bool MainFrame::can_print_3mf() const
{
    if (m_plater && !m_plater->model().objects.empty()) {
        //
    }
    return true;
}

bool MainFrame::can_send_gcode() const
{
    if (m_plater && !m_plater->model().objects.empty())
    {
        auto cfg = wxGetApp().preset_bundle->printers.get_edited_preset().config;

        const auto *print_host_opt = cfg.option<ConfigOptionString>("print_host");
        if (! print_host_opt) return false;
        else return !print_host_opt->value.empty();
    }
    return true;
}

/*bool MainFrame::can_export_gcode_sd() const
{
    if (m_plater == nullptr)
        return false;

    if (m_plater->model().objects.empty())
        return false;

    if (m_plater->is_export_gcode_scheduled())
        return false;

    // TODO:: add other filters

    return wxGetApp().removable_drive_manager()->status().has_removable_drives;
}

bool MainFrame::can_eject() const
{
	return wxGetApp().removable_drive_manager()->status().has_eject;
}*/

bool MainFrame::can_slice() const
{
#ifdef SUPPORT_BACKGROUND_PROCESSING
    bool bg_proc = wxGetApp().app_config->get("background_processing") == "1";
    return (m_plater != nullptr) ? !m_plater->model().objects.empty() && !bg_proc : false;
#else
    return (m_plater != nullptr) ? !m_plater->model().objects.empty() : false;
#endif
}

bool MainFrame::can_change_view() const
{
    switch (m_layout)
    {
    default:                   { return false; }
    //BBS GUI refactor: remove unused layout new/dlg
    case ESettingsLayout::Old: {
        int page_id = m_tabpanel->GetSelection();
        return page_id != wxNOT_FOUND && dynamic_cast<const Slic3r::GUI::Plater*>(m_tabpanel->GetPage((size_t)page_id)) != nullptr;
    }
    case ESettingsLayout::GCodeViewer: { return true; }
    }
}

bool MainFrame::can_toggle_camera_fullscreen() const
{
    StatusPanel *status_panel = m_monitor ? m_monitor->get_status_panel() : nullptr;
    if (!status_panel) return false;
    if (status_panel->is_camera_fullscreen()) return true;
    return m_tabpanel && m_tabpanel->GetSelection() == TabPosition::tpMonitor && status_panel->can_show_camera_fullscreen();
}

void MainFrame::toggle_camera_fullscreen()
{
    StatusPanel *status_panel = m_monitor ? m_monitor->get_status_panel() : nullptr;
    if (!status_panel || !can_toggle_camera_fullscreen()) return;
    status_panel->toggle_camera_fullscreen();
}

bool MainFrame::can_clone() const {
    return can_select() && !m_plater->is_selection_empty();
}

bool MainFrame::can_select() const
{
    return (m_plater != nullptr) && (m_tabpanel->GetSelection() == TabPosition::tp3DEditor) && !m_plater->model().objects.empty();
}

bool MainFrame::can_deselect() const
{
    return (m_plater != nullptr) && (m_tabpanel->GetSelection() == TabPosition::tp3DEditor) && !m_plater->is_selection_empty();
}

bool MainFrame::can_delete() const
{
    return (m_plater != nullptr) && (m_tabpanel->GetSelection() == TabPosition::tp3DEditor) && !m_plater->is_selection_empty();
}

bool MainFrame::can_delete_all() const
{
    return (m_plater != nullptr) && (m_tabpanel->GetSelection() == TabPosition::tp3DEditor) && !m_plater->model().objects.empty();
}

bool MainFrame::can_reslice() const
{
    return (m_plater != nullptr) && !m_plater->model().objects.empty();
}

wxSizer* MainFrame::create_side_tools(wxWindow* parent)
{
    enable_multi_machine = wxGetApp().is_enable_multi_machine();
    int em = em_unit();
    // Two rows instead of a wrap sizer: a wrap sizer broke the bar at whatever
    // control no longer fit, leaving Slice on one row and Print on the next,
    // left-aligned under the plate chip. See place_side_actions().
    auto *sizer = new wxBoxSizer(wxVERTICAL);
    m_side_row_top    = new wxBoxSizer(wxHORIZONTAL);
    m_side_row_bottom = new wxBoxSizer(wxHORIZONTAL);
    m_side_actions    = new wxBoxSizer(wxHORIZONTAL);

    m_prepare_plate_button = new Button(parent, _L("Plate 1"), "", wxNO_BORDER);
    m_prepare_add_plate_button = new Button(parent, "+", "", wxNO_BORDER);
    m_prepare_add_plate_button->SetName(_L("Add plate"));
    // Two-tier print estimate (MD3 Prepare kit §67-70): a stacked time line
    // (Roboto Mono 15/500) over a weight/length line (11px OnSurfaceVariant).
    m_prepare_estimate_label = new Label(parent, _L("Not sliced"), wxALIGN_RIGHT);
    wxStaticText *m_prepare_estimate_detail = new Label(parent, wxEmptyString, wxALIGN_RIGHT);
    m_prepare_estimate_detail->SetName(PREPARE_ESTIMATE_DETAIL_NAME);

    const wxColour outline = StateColor::semantic(MD3::Role::Outline);
    // Active-plate chip: styled by style_plate_chip() here and again on every
    // style pass in update_prepare_action_bar_style().
    style_plate_chip(m_prepare_plate_button);
    // Leading grid_view glyph (MD3 Prepare kit §62-63), coloured by the chip's
    // OnSecondaryContainer text role. Button self-gates on MaterialIcon::available():
    // no glyph (label-only chip) when the Material Symbols face is unavailable.
    m_prepare_plate_button->SetGlyph(MaterialIcon::GridView, 20);

    // Add-plate (MD3 digest 3.2): dashed 1px Outline border, transparent
    // (bar-surface) fill, 12px radius, OnSurfaceVariant glyph.
    const StateColor add_background(
        std::pair{StateColor::semantic(MD3::Role::SurfaceContainerHigh), (int) StateColor::Hovered},
        std::pair{prepare_bar_surface(), (int) StateColor::Normal});
    m_prepare_add_plate_button->SetBackgroundColor(add_background);
    m_prepare_add_plate_button->SetBorderColor(StateColor(outline));
    m_prepare_add_plate_button->SetBorderWidth(FromDIP(1));
    m_prepare_add_plate_button->SetBorderStyle(wxPENSTYLE_SHORT_DASH);
    m_prepare_add_plate_button->SetTextColor(StateColor(StateColor::semantic(MD3::Role::OnSurfaceVariant)));
    m_prepare_add_plate_button->SetCornerRadius(FromDIP(12));
    m_prepare_add_plate_button->SetMinSize(FromDIP(wxSize(40, 40)));
    // Replace the literal '+' label with a 20px 'add' glyph (MD3 Prepare kit §64),
    // coloured by the button's OnSurfaceVariant text role. Capability-gated: the
    // '+' text stays as the fallback when the Material Symbols face is unavailable.
    if (MaterialIcon::available()) {
        m_prepare_add_plate_button->SetLabel(wxEmptyString);
        m_prepare_add_plate_button->SetGlyph(MaterialIcon::Add, 20);
    }

    style_prepare_estimate(m_prepare_estimate_label, m_prepare_estimate_detail);
    m_prepare_estimate_label->SetMinSize(FromDIP(wxSize(118, -1)));

    wxBoxSizer *estimate_col = new wxBoxSizer(wxVERTICAL);
    estimate_col->Add(m_prepare_estimate_label, 0, wxALIGN_RIGHT);
    estimate_col->Add(m_prepare_estimate_detail, 0, wxALIGN_RIGHT);

    m_prepare_plate_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
        if (!m_plater)
            return;
        auto &plates = m_plater->get_partplate_list();
        wxMenu menu;
        std::vector<int> ids;
        ids.reserve(plates.get_plate_count());
        for (int index = 0; index < plates.get_plate_count(); ++index) {
            const int id = wxWindow::NewControlId();
            ids.push_back(id);
            PartPlate *plate = plates.get_plate(index);
            wxString label = plate != nullptr && !plate->get_plate_name().empty()
                ? from_u8(plate->get_plate_name())
                : wxString::Format(_L("Plate %d"), index + 1);
            wxMenuItem *item = menu.AppendRadioItem(id, label);
            item->Check(index == plates.get_curr_plate_index());
        }
        const int selected = MD3::PopupMenuSelection(m_prepare_plate_button, menu,
                                                     m_prepare_plate_button->ClientToScreen(wxPoint(0, m_prepare_plate_button->GetSize().GetHeight())));
        const auto found = std::find(ids.begin(), ids.end(), selected);
        if (found != ids.end()) {
            m_plater->select_plate(static_cast<int>(std::distance(ids.begin(), found)));
            update_prepare_action_bar_content();
        }
    });
    m_prepare_add_plate_button->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
        if (m_plater && m_plater->canvas3D() && m_plater->canvas3D()->get_wxglcanvas()) {
            wxPostEvent(m_plater->canvas3D()->get_wxglcanvas(), SimpleEvent(EVT_GLTOOLBAR_ADD_PLATE));
        }
    });

    /*helio*/
    // MD3 divider: a 1px OutlineVariant vertical rule replaces the legacy raster
    // 'topbar_line' separator bitmap. It mirrors the action bar's own horizontal
    // divider (a thin panel filled with the OutlineVariant token), so it is
    // theme- and DPI-adaptive without any raster asset.
    m_prepare_split_line = new wxPanel(parent, wxID_ANY, wxDefaultPosition,
                                       wxSize(FromDIP(1), FromDIP(22)), wxBORDER_NONE);
    m_prepare_split_line->SetBackgroundColour(StateColor::semantic(MD3::Role::OutlineVariant));
    m_prepare_split_line->SetMinSize(wxSize(FromDIP(1), FromDIP(22)));

    // The Helio mark is a genuine brand asset (exempt): it stays a raster bitmap
    // and is never recoloured. The generic 'expand program' affordance, however,
    // is legacy raster chrome — when the Material Symbols face is available it
    // migrates to the borderless glyph IconButton below, and the raster
    // ExpandButton is retained only as the capability fallback.
    const bool action_icons_ok = MaterialIcon::available();
    expand_program_holder = new ExpandButtonHolder(parent);
    expand_program_holder->addExpandButton(expand_helio_id, "helio_icon_topbar");
    if (!action_icons_ok)
        expand_program_holder->addExpandButton(expand_program_id, "expand_program");
    expand_program_holder->Bind(wxEXPAND_LEFT_DOWN, [=](const wxCommandEvent& e) {

        if (e.GetInt() == expand_helio_id) {
            BOOST_LOG_TRIVIAL(info) << "Helio button clicked";
            Plater* plater = wxGetApp().plater();
            wxCommandEvent evt(EVT_HELIO_INPUT_DLG);
            evt.SetEventObject(plater);
            wxPostEvent(plater, evt);
        }

        if (e.GetInt() == expand_program_id) {
            ExpandCenterDialog dlg;
            dlg.ShowModal();
        }
        });

    if (wxGetApp().app_config->get("helio_enable") == "true") {
        expand_program_holder->ShowExpandButton(expand_helio_id, true);
    }
    else {
        expand_program_holder->ShowExpandButton(expand_helio_id, false);
    }

    // Set tooltip for Helio expand button
    expand_program_holder->SetExpandButtonRichTooltip(expand_helio_id, "monitor_speed", _L("Unlock faster, more reliable, warp-free prints with Helio Additive."));
    // Set tooltip for the raster program expand button (capability fallback only)
    if (!action_icons_ok)
        expand_program_holder->SetExpandButtonRichTooltip(expand_program_id, "monitor_speed", _L("Unlock faster, more reliable, warp-free prints with Helio Additive."));

    // Material Symbols expand affordance: a borderless ghost IconButton drawn with
    // an expand chevron (OnSurfaceVariant, hover SurfaceContainerHigh) that opens
    // the same ExpandCenterDialog. Replaces the raster 'expand_program' chrome.
    if (action_icons_ok) {
        m_prepare_expand_btn = new Button(parent, wxEmptyString);
        m_prepare_expand_btn->SetIconButton(Button::IconShape::Square, 34);
        m_prepare_expand_btn->SetGlyph(MaterialIcon::ExpandLess);
        m_prepare_expand_btn->SetToolTip(_L("Unlock faster, more reliable, warp-free prints with Helio Additive."));
        m_prepare_expand_btn->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
            ExpandCenterDialog dlg;
            dlg.ShowModal();
        });
    }

    /*slice*/
    m_slice_select = eSlicePlate;
    m_print_select = ePrintPlate;

    auto slice_panel = new wxPanel(parent,wxID_ANY,wxDefaultPosition,wxDefaultSize,wxTRANSPARENT_WINDOW);
    auto print_panel = new wxPanel(parent,wxID_ANY,wxDefaultPosition,wxDefaultSize,wxTRANSPARENT_WINDOW);

    m_slice_btn = new SideButton(slice_panel, _L("Slice plate"), "");
    m_slice_print_btn = new SideButton(parent, _L("Slice and Print"), "");
    m_slice_send_btn = new SideButton(parent, _L("Slice and Send"), "");
    m_slice_print_btn->SetName(_L("Slice and Print"));
    m_slice_send_btn->SetName(_L("Slice and Send"));
    m_slice_print_btn->SetToolTip(_L("Slice this plate, then choose a printer and confirm printing."));
    m_slice_send_btn->SetToolTip(_L("Slice this plate, then send it to a printer without starting a print."));
    // The option buttons draw the Material Symbols chevron. The text chevron is
    // only a fallback for a missing symbol face, because the UI text font has no
    // glyph for U+25BE and would draw a missing-glyph box. Accessible names
    // describe the action instead of the glyph.
    const bool symbol_chevron = MaterialIcon::available();
    const wxString option_label = symbol_chevron ? wxString() : wxString::FromUTF8("\xE2\x96\xBE");
    m_slice_option_btn = new SideButton(slice_panel, option_label, "");
    m_slice_option_btn->SetName(_L("Slice options"));
    m_print_btn = new SideButton(print_panel, _L("Print plate"), "");
    m_print_option_btn = new SideButton(print_panel, option_label, "");
    m_print_option_btn->SetName(_L("Print options"));
    if (symbol_chevron) {
        m_slice_option_btn->SetLeadingGlyph(MaterialIcon::ExpandMore);
        m_print_option_btn->SetLeadingGlyph(MaterialIcon::ExpandMore);
    }

    // Keyboard traversal matches main action, then its adjacent options.
    m_slice_option_btn->MoveAfterInTabOrder(m_slice_btn);
    m_print_option_btn->MoveAfterInTabOrder(m_print_btn);
    m_slice_print_btn->MoveAfterInTabOrder(slice_panel);
    m_slice_send_btn->MoveAfterInTabOrder(m_slice_print_btn);
    print_panel->MoveAfterInTabOrder(m_slice_send_btn);

    auto slice_sizer = new wxBoxSizer(wxHORIZONTAL);
    slice_sizer->Add(m_slice_btn, 0, wxALIGN_CENTER_VERTICAL);
    slice_sizer->Add(m_slice_option_btn, 0, wxALIGN_CENTER_VERTICAL); // halves meet; the seam line divides them
    slice_panel->SetSizer(slice_sizer);

    auto print_sizer = new wxBoxSizer(wxHORIZONTAL);
    print_sizer->Add(m_print_btn, 0, wxALIGN_CENTER_VERTICAL);
    print_sizer->Add(m_print_option_btn, 0, wxALIGN_CENTER_VERTICAL); // halves meet; the seam line divides them
    print_panel->SetSizer(print_sizer);

    update_side_button_style();
    // Leading Material Symbols glyphs (MD3 Prepare kit §71-72): Slice = deployed_code
    // (outlined action), Print = print. The vendored Material Symbols face is static
    // Outlined, so the Print 'filled' emphasis is carried by its Primary/OnPrimary
    // fill (set in update_side_button_style), not a FILL-axis swap. SideButton
    // self-gates on MaterialIcon::available(): the label alone shows when absent.
    m_slice_btn->SetLeadingGlyph(MaterialIcon::DeployedCode);
    m_print_btn->SetLeadingGlyph(MaterialIcon::Print);
    // Combined actions retain the same semantic colors and leading symbols.
    m_slice_print_btn->SetLeadingGlyph(MaterialIcon::Print);
    m_slice_send_btn->SetLeadingGlyph(MaterialIcon::Send);

    m_slice_option_btn->Enable();
    m_print_option_btn->Enable();
    m_side_row_top->Add(m_prepare_plate_button, 0, wxALIGN_CENTER_VERTICAL);
    m_side_row_top->Add(FromDIP(8), 0, 0, 0, 0);
    m_side_row_top->Add(m_prepare_add_plate_button, 0, wxALIGN_CENTER_VERTICAL);
    m_side_row_top->Add(0, 0, 1, wxEXPAND, 0);
    m_side_row_top->Add(estimate_col, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(12));
    m_side_row_top->Add(expand_program_holder, 0, wxALIGN_CENTER, 0);
    if (m_prepare_expand_btn)
        m_side_row_top->Add(m_prepare_expand_btn, 0, wxALIGN_CENTER_VERTICAL);

    // The action group: Slice (with its options) | Slice and Print | Slice and
    // Send | Print (with its options), with the divider in front of it.
    m_side_actions->Add(FromDIP(12), 0, 0, 0, 0);
    m_side_actions->Add(m_prepare_split_line, 0, wxALIGN_CENTER, 0);
    m_side_actions->Add(FromDIP(12), 0, 0, 0, 0);
    m_side_actions->Add(slice_panel, 0, wxALIGN_CENTER_VERTICAL);
    m_side_actions->Add(FromDIP(8), 0, 0, 0, 0);
    m_side_actions->Add(m_slice_print_btn, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(8));
    m_side_actions->Add(m_slice_send_btn, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, FromDIP(8));
    m_side_actions->Add(print_panel, 0, wxALIGN_CENTER_VERTICAL);

    m_side_row_top->Add(m_side_actions, 0, wxALIGN_CENTER_VERTICAL);
    m_side_actions_on_top = true;
    m_side_row_bottom->Add(0, 0, 1, wxEXPAND, 0);
    sizer->Add(m_side_row_top, 0, wxEXPAND);
    sizer->Add(m_side_row_bottom, 0, wxEXPAND | wxTOP, FromDIP(8));
    sizer->Show(m_side_row_bottom, false);

    sizer->Layout();

    m_filament_group_popup = new FilamentGroupPopup(m_slice_btn);

    auto try_hover_pop_up = [this]() {
#ifdef __APPLE__
        if (!IsActive()) {
            return;
        }
#endif
        auto curr_plate = this->m_plater->get_partplate_list().get_curr_plate();

        // This popup used to sit below the navigation row. The action bar is
        // now at the bottom of the window, so anchor the popup above the Slice
        // control and clamp it to the active display before and after it refits.
        auto position_popup = [this]() {
            const wxSize popup_size = m_filament_group_popup->GetSize();
            wxPoint pos = m_slice_btn->ClientToScreen(wxPoint(0, 0));
            pos.x -= m_slice_option_btn->GetSize().x + FromDIP(228);
            pos.y -= popup_size.y + FromDIP(8);

            const wxRect display_area = wxDisplay(m_slice_btn).GetClientArea();
            pos.x = std::max(display_area.x,
                             std::min(pos.x, display_area.GetRight() - popup_size.x + 1));
            pos.y = std::max(display_area.y,
                             std::min(pos.y, display_area.GetBottom() - popup_size.y + 1));
            m_filament_group_popup->SetPosition(pos);
        };

        position_popup();
        m_filament_group_popup->tryPopup(m_plater, curr_plate, m_slice_select == eSliceAll);
        if (m_filament_group_popup->IsShown())
            position_popup();
    };

#ifndef __linux__
// in linux plateform, the pop up will taker over the mouse event and make the slice button cannot handle click event
    // this pannel is used to trigger hover when button is disabled
    slice_panel->Bind(wxEVT_ENTER_WINDOW, [this,try_hover_pop_up](auto& event) {
        if(!m_slice_option_pop_up || !m_slice_option_pop_up->IsShown())
            try_hover_pop_up();
        });

    slice_panel->Bind(wxEVT_LEAVE_WINDOW, [this](auto& event) {
        m_filament_group_popup->tryClose();
        });

    m_slice_btn->Bind(wxEVT_ENTER_WINDOW, [this, try_hover_pop_up](auto& event) {
        if (!m_slice_option_pop_up || !m_slice_option_pop_up->IsShown())
            try_hover_pop_up();
        });

    m_slice_btn->Bind(wxEVT_LEAVE_WINDOW, [this](auto& event) {
        m_filament_group_popup->tryClose();
        });
#endif

    auto start_slice = [this](int output_action, bool dialog_reslice = false) {
            if (!m_plater || m_starting_slice || m_plater->is_background_process_slicing()) return;
            struct StartingSliceScope {
                bool& active;
                explicit StartingSliceScope(bool& value) : active(value) { active = true; }
                ~StartingSliceScope() { active = false; }
            } starting_slice(m_starting_slice);
            const bool print_after_slice = output_action != 0;
            m_plater->cancel_pending_print_after_slice();
            if (!wxGetApp().check_slice_version_policy()) return;

            if (m_plater->is_background_process_update_scheduled())
                m_plater->update(false, true, false);

            m_plater->reset_check_status();
            if (!m_plater->check_ams_status(!print_after_slice && m_slice_select == eSliceAll))
                return;
            m_plater->set_slice_from_slice_btn(true);

            //this->m_plater->select_view_3D("Preview");
            m_plater->exit_gizmo();
            // Complete validation without allowing an automatic slice to claim the worker first.
            m_plater->update(true, true, false);

            bool slice = true;

            auto curr_plate = m_plater->get_partplate_list().get_curr_plate();
            #ifdef __linux__
                slice = try_pop_up_before_slice(!print_after_slice && m_slice_select == eSliceAll, m_plater, curr_plate, true);
            #else
                slice = try_pop_up_before_slice(!print_after_slice && m_slice_select == eSliceAll, m_plater, curr_plate, false);
            #endif

            bool model_fits     = false;
            bool validate_error = false;
            m_plater->validate_current_plate(model_fits, validate_error);

            if (slice && model_fits && !validate_error) {
                std::string printer_model = wxGetApp().preset_bundle->printers.get_edited_preset().config.opt_string("printer_model");
                // Slicing starts directly; tutorials remain available through Help.
                if (printer_model == "Bambu Lab H2S" && curr_plate->check_brittle_filament(wxGetApp().preset_bundle->full_config())) {
                    // Material guidance is non-blocking and its link opens only on request.
                    m_plater->get_notification_manager()->show_brittle_filament_notification(
                        _u8L("PPS-CF/PPA-CF is brittle and could break in bended PTFE tube above Toolhead. Please refer to Wiki before use. "),
                        _u8L("Click Wiki for help."), [](wxEvtHandler *) {
                            wxLaunchDefaultBrowser("https://e.bambulab.com/t?c=UC64kdlpHxN3Mb15");
                            return false;
                        });
                }



                if (slice) {
                    const wxEventType action_type = output_action == 2 ? wxEventType(EVT_GLTOOLBAR_SLICE_AND_SEND_PLATE) :
                        print_after_slice ? wxEventType(EVT_GLTOOLBAR_SLICE_AND_PRINT_PLATE) :
                        m_slice_select == eSliceAll ? wxEventType(EVT_GLTOOLBAR_SLICE_ALL) : wxEventType(EVT_GLTOOLBAR_SLICE_PLATE);
                    SimpleEvent slice_event(action_type);
                    // Preview may auto-slice on entry. Establish this request first,
                    // otherwise its automatic run races the queued explicit action.
                    struct OriginScope {
                        explicit OriginScope(Plater &plater, bool reslice) {
                            if (reslice) SliceMotion::request_dialog(plater);
                        }
                        ~OriginScope() { SliceMotion::clear_request(); }
                    } origin(*m_plater, dialog_reslice);
                    m_plater->GetEventHandler()->ProcessEvent(slice_event);
                    // The action handler selects Preview with no_slice=true. Keep the
                    // navigation rail in step without firing a second preview-enter
                    // event (ChangeSelection, as Ctrl+R does): otherwise the rail still
                    // shows Prepare as selected, and a click on it does nothing.
                    if (m_plater->is_preview_shown() && m_tabpanel && m_tabpanel->GetSelection() != (int) tpPreview) {
                        m_tabpanel->ChangeSelection(tpPreview);
                        m_last_selected_tab = tpPreview;
                    }
                }
            }
        };
    m_slice_btn->Bind(wxEVT_BUTTON, [start_slice](wxCommandEvent &) { start_slice(0); });
    m_slice_print_btn->Bind(wxEVT_BUTTON, [start_slice](wxCommandEvent &event) { start_slice(1, event.GetInt() == 1); });
    m_slice_send_btn->Bind(wxEVT_BUTTON, [start_slice](wxCommandEvent &) { start_slice(2); });

    m_print_btn->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
        {
            //this->m_plater->select_view_3D("Preview");
            if (m_print_select == ePrintAll || m_print_select == ePrintPlate || m_print_select == ePrintMultiMachine)
            {
                if (!m_plater->only_gcode_mode())
                    m_plater->apply_background_progress();
                // check valid of print
                m_print_enable = get_enable_print_status();
                m_print_btn->Enable(m_print_enable);
                update_workflow_print_summary();
                if (m_print_enable) {
                    if (m_print_select == ePrintAll)
                        wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_PRINT_ALL));
                    if (m_print_select == ePrintPlate)
                        wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_PRINT_PLATE));
                    if(m_print_select == ePrintMultiMachine)
                         wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_PRINT_MULTI_MACHINE));
                }
            }
            else if (m_print_select == eExportGcode)
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_EXPORT_GCODE));
            else if (m_print_select == eSendGcode)
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_SEND_GCODE));
            else if (m_print_select == eUploadGcode)
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_UPLOAD_GCODE));
            else if (m_print_select == eExportSlicedFile)
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_EXPORT_SLICED_FILE));
            else if (m_print_select == eExportAllSlicedFile)
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_EXPORT_ALL_SLICED_FILE));
            else if (m_print_select == eSendToPrinter)
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_SEND_TO_PRINTER));
            else if (m_print_select == eSendToPrinterAll)
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_SEND_TO_PRINTER_ALL));
            else if (m_print_select == eSendMultiApp)
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_SEND_MULTI_APP));
            else if (m_print_select == eSendMultiAppAll)
                wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_SEND_MULTI_APP_ALL));
            /* else if (m_print_select == ePrintMultiMachine)
                 wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_PRINT_MULTI_MACHINE));*/
        });

    m_slice_option_btn->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
        {
            if(m_slice_option_pop_up)
                delete m_slice_option_pop_up;
            m_slice_option_pop_up = new SidePopup(this);
            SideButton* slice_all_btn = new SideButton(m_slice_option_pop_up, _L("Slice all"), "");
            slice_all_btn->SetCornerRadius(0);
            SideButton* slice_plate_btn = new SideButton(m_slice_option_pop_up, _L("Slice plate"), "");
            slice_plate_btn->SetCornerRadius(0);

            slice_all_btn->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
                plater()->get_notification_manager()->close_notification_of_type(NotificationType::HelioSlicingError);
                m_slice_btn->SetLabel(_L("Slice all"));
                m_slice_select = eSliceAll;
                m_slice_enable = get_enable_slice_status();
                m_slice_btn->Enable(m_slice_enable);
                update_helio_button_state();

                this->Layout();
                if(m_slice_option_pop_up)
                    m_slice_option_pop_up->Dismiss();
                });

            slice_plate_btn->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
                plater()->get_notification_manager()->close_notification_of_type(NotificationType::HelioSlicingError);
                m_slice_btn->SetLabel(_L("Slice plate"));
                m_slice_select = eSlicePlate;
                m_slice_enable = get_enable_slice_status();
                m_slice_btn->Enable(m_slice_enable);
                update_helio_button_state();

                this->Layout();
                if(m_slice_option_pop_up)
                    m_slice_option_pop_up->Dismiss();
                });

            m_slice_option_pop_up->append_button(slice_all_btn);
            m_slice_option_pop_up->append_button(slice_plate_btn);
            hold_option_menu(m_slice_option_btn, m_slice_option_pop_up);
            m_slice_option_pop_up->Popup(m_slice_option_btn);
        }
    );

    m_print_option_btn->Bind(wxEVT_BUTTON, [this](wxCommandEvent& event)
        {
            SidePopup* p = new SidePopup(this);

            if (wxGetApp().preset_bundle
                && !wxGetApp().preset_bundle->printers.get_edited_preset().is_bbl_vendor_preset(wxGetApp().preset_bundle)) {
                // ThirdParty Buttons
                SideButton* export_gcode_btn = new SideButton(p, _L("Export G-code file"), "");
                export_gcode_btn->SetCornerRadius(0);
                export_gcode_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent&) {
                    m_print_btn->SetLabel(_L("Export G-code file"));
                    m_print_select = eExportGcode;
                    m_print_enable = get_enable_print_status();
                    m_print_btn->Enable(m_print_enable);
                    update_workflow_print_summary();
                    this->Layout();
                    p->Dismiss();
                    });

                // upload and print
                SideButton* send_gcode_btn = new SideButton(p, _L("Print"), "");
                send_gcode_btn->SetCornerRadius(0);
                send_gcode_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent&) {
                    m_print_btn->SetLabel(_L("Print"));
                    m_print_select = eSendGcode;
                    m_print_enable = get_enable_print_status();
                    m_print_btn->Enable(m_print_enable);
                    update_workflow_print_summary();
                    this->Layout();
                    p->Dismiss();
                    });

                // upload only
                /*SideButton* upload_gcode_btn = new SideButton(p, _L("Send"), "");
                upload_gcode_btn->SetCornerRadius(0);
                upload_gcode_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent&) {
                    m_print_btn->SetLabel(_L("Send"));
                    m_print_select = eUploadGcode;
                    m_print_enable = get_enable_print_status();
                    m_print_btn->Enable(m_print_enable);
                    update_workflow_print_summary();
                    this->Layout();
                    p->Dismiss();
                    });*/

                p->append_button(send_gcode_btn);
                //p->append_button(upload_gcode_btn);
                p->append_button(export_gcode_btn);
            }
            else {
                //Bambu Studio Buttons
                SideButton* print_plate_btn = new SideButton(p, _L("Print plate"), "");
                print_plate_btn->SetCornerRadius(0);

                SideButton* send_to_printer_btn = new SideButton(p, _L("Send"), "");
                send_to_printer_btn->SetCornerRadius(0);

                SideButton* export_sliced_file_btn = new SideButton(p, _L("Export plate sliced file"), "");
                export_sliced_file_btn->SetCornerRadius(0);

                SideButton* export_all_sliced_file_btn = new SideButton(p, _L("Export all sliced file"), "");
                export_all_sliced_file_btn->SetCornerRadius(0);

                print_plate_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent&) {
                    m_print_btn->SetLabel(_L("Print plate"));
                    m_print_select = ePrintPlate;
                    m_print_enable = get_enable_print_status();
                    m_print_btn->Enable(m_print_enable);
                    update_workflow_print_summary();
                    this->Layout();
                    p->Dismiss();
                    });

                SideButton* print_all_btn = new SideButton(p, _L("Print all"), "");
                print_all_btn->SetCornerRadius(0);
                print_all_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent&) {
                    m_print_btn->SetLabel(_L("Print all"));
                    m_print_select = ePrintAll;
                    m_print_enable = get_enable_print_status();
                    m_print_btn->Enable(m_print_enable);
                    update_workflow_print_summary();
                    this->Layout();
                    p->Dismiss();
                    });

                send_to_printer_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent&) {
                    m_print_btn->SetLabel(_L("Send"));
                    m_print_select = eSendToPrinter;
                    m_print_enable = get_enable_print_status();
                    m_print_btn->Enable(m_print_enable);
                    update_workflow_print_summary();
                    this->Layout();
                    p->Dismiss();
                    });

                SideButton* send_to_printer_all_btn = new SideButton(p, _L("Send all"), "");
                send_to_printer_all_btn->SetCornerRadius(0);
                send_to_printer_all_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent&) {
                    m_print_btn->SetLabel(_L("Send all"));
                    m_print_select = eSendToPrinterAll;
                    m_print_enable = get_enable_print_status();
                    m_print_btn->Enable(m_print_enable);
                    update_workflow_print_summary();
                    this->Layout();
                    p->Dismiss();
                    });

                export_sliced_file_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent&) {
                    m_print_btn->SetLabel(_L("Export plate sliced file"));
                    m_print_select = eExportSlicedFile;
                    m_print_enable = get_enable_print_status();
                    m_print_btn->Enable(m_print_enable);
                    update_workflow_print_summary();
                    this->Layout();
                    p->Dismiss();
                    });

                export_all_sliced_file_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent&) {
                    m_print_btn->SetLabel(_L("Export all sliced file"));
                    m_print_select = eExportAllSlicedFile;
                    m_print_enable = get_enable_print_status();
                    m_print_btn->Enable(m_print_enable);
                    update_workflow_print_summary();
                    this->Layout();
                    p->Dismiss();
                    });

                p->append_button(print_plate_btn);
                p->append_button(print_all_btn);
                p->append_button(send_to_printer_btn);
                p->append_button(send_to_printer_all_btn);
                p->append_button(export_sliced_file_btn);
                p->append_button(export_all_sliced_file_btn);


                if (check_bbl_farm_client_installed()) {
                    SideButton *send_to_multi_app_btn = new SideButton(p, _L("Send to Bambu Farm Manager Client"), "");
                    send_to_multi_app_btn->SetCornerRadius(0);
                    p->append_button(send_to_multi_app_btn);

                    send_to_multi_app_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent &) {
                        m_print_btn->SetLabel(_L("Send to BFMC"));
                        m_print_select = eSendMultiApp;
                        m_print_enable = get_enable_print_status();
                        m_print_btn->Enable(m_print_enable);
                        update_workflow_print_summary();
                        this->Layout();
                        p->Dismiss();
                    });

                    if (check_bbl_farm_client_support_send_all()) {
                        SideButton *send_all_to_multi_app_btn = new SideButton(p, _L("Send all to Bambu Farm Manager Client"), "");
                        send_all_to_multi_app_btn->SetCornerRadius(0);
                        p->append_button(send_all_to_multi_app_btn);

                        send_all_to_multi_app_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent &) {
                            m_print_btn->SetLabel(_L("Send all to BFMC"));
                            m_print_select = eSendMultiAppAll;
                            m_print_enable = get_enable_print_status();
                            m_print_btn->Enable(m_print_enable);
                            this->Layout();
                            p->Dismiss();
                        });
                    }
                }


                if (enable_multi_machine) {
                    SideButton* print_multi_machine_btn = new SideButton(p, _L("Send to Multi-device"), "");
                    print_multi_machine_btn->SetCornerRadius(0);
                    print_multi_machine_btn->Bind(wxEVT_BUTTON, [this, p](wxCommandEvent&) {
                        m_print_btn->SetLabel(_L("Send to Multi-device"));
                        m_print_select = ePrintMultiMachine;
                        m_print_enable = get_enable_print_status();
                        m_print_btn->Enable(m_print_enable);
                        update_workflow_print_summary();
                        this->Layout();
                        p->Dismiss();
                        });
                    p->append_button(print_multi_machine_btn);
                }
            }

            auto* anchor = dynamic_cast<wxWindow*>(event.GetEventObject());
            hold_option_menu(m_print_option_btn, p);
            p->Popup(anchor ? anchor : m_print_option_btn);
        }
    );

    /*
    Button * aux_btn = new Button(this, _L("Auxiliary"));
    aux_btn->SetBackgroundColour("#3B4446");
    aux_btn->Bind(wxEVT_BUTTON, [](auto e) {
        wxGetApp().sidebar().show_auxiliary_dialog();
    });
    sizer->Add(aux_btn, 0, wxLEFT | wxALIGN_CENTER_VERTICAL, 1 * em / 10);
    */
    // sizer->Add(FromDIP(19), 0, 0, 0, 0);

    return sizer;
}

bool MainFrame::get_enable_slice_status()
{
    bool enable = true;

    bool on_slicing = m_plater->is_background_process_slicing();
    if (on_slicing) {
        BOOST_LOG_TRIVIAL(info) << boost::format("on slicing, return false directly!");
        return false;
    }
    else if  (m_plater->only_gcode_mode() || m_plater->using_exported_file()) {
        BOOST_LOG_TRIVIAL(info) << boost::format("in gcode/exported 3mf mode, return false directly!");
        return false;
    }

    PartPlateList &part_plate_list = m_plater->get_partplate_list();
    PartPlate *current_plate = part_plate_list.get_curr_plate();

    if (m_slice_select == eSliceAll)
    {
        /*if (part_plate_list.is_all_slice_results_valid())
        {
            enable = false;
        }
        else if (!part_plate_list.is_all_plates_ready_for_slice())
        {
            enable = false;
        }*/
        //always enable slice_all button
        enable = true;
    }
    else if (m_slice_select == eSlicePlate)
    {
        if (current_plate->is_slice_result_valid())
        {
            enable = false;
        }
        else if (!current_plate->can_slice())
        {
            enable = false;
        }
        // Not applied to eSliceAll: that run walks the plates in order and stops once it reaches a
        // plate it cannot slice, so the plates before the offending one still get sliced.
        else if (m_plater->sidebar().has_incompatible_filament(current_plate))
        {
            enable = false;
        }
    }

    if (enable && m_plater->sidebar().has_broken_mixed_filament())
        enable = false;

    BOOST_LOG_TRIVIAL(info) << boost::format("m_slice_select %1%, enable= %2% ")%m_slice_select %enable;
    return enable;
}

bool MainFrame::get_enable_print_status()
{
    wxString reason;
    return get_enable_print_status(reason);
}

bool MainFrame::get_enable_print_status(wxString &reason)
{
    bool enable = true;
    reason.clear();

    // Shared disabled-with-reason strings. Set only on the FIRST disabling
    // condition so the tooltip explains the primary blocker.
    auto disable = [&enable, &reason](const wxString &why) {
        if (enable)
            reason = why;
        enable = false;
    };
    const wxString reason_slice_plate  = _L("Please slice the plate first.");
    const wxString reason_slice_all    = _L("Please slice all plates first.");
    const wxString reason_single_plate = _L("Please select a single plate.");
    const wxString reason_print_host   = _L("Please configure the printer host first.");

    PartPlateList &part_plate_list = m_plater->get_partplate_list();
    PartPlate *current_plate = part_plate_list.get_curr_plate();
    bool is_all_plates = wxGetApp().plater()->get_preview_canvas3D()->is_all_plates_selected();
    if (m_print_select == ePrintAll)
    {
        if (m_plater->only_gcode_mode())
            return true;
        if (!part_plate_list.is_all_slice_results_ready_for_print())
        {
            disable(reason_slice_all);
        }
    }
    else if (m_print_select == ePrintPlate)
    {
        if (m_plater->only_gcode_mode())
            return true;
        if (!current_plate->is_slice_result_ready_for_print())
        {
            disable(reason_slice_plate);
        }
        if (is_all_plates)
            disable(reason_single_plate);
    }
    else if (m_print_select == eExportGcode)
    {
        if (!current_plate->is_slice_result_valid())
        {
            disable(reason_slice_plate);
        }
        if (is_all_plates)
            disable(reason_single_plate);
    }
    else if (m_print_select == eSendGcode)
    {
        if (!current_plate->is_slice_result_valid())
            disable(reason_slice_plate);
        if (!can_send_gcode())
            disable(reason_print_host);
        if (is_all_plates)
            disable(reason_single_plate);
    }
    else if (m_print_select == eUploadGcode)
    {
        if (!current_plate->is_slice_result_valid())
            disable(reason_slice_plate);
        if (!can_send_gcode())
            disable(reason_print_host);
        if (is_all_plates)
            disable(reason_single_plate);
    }
    else if (m_print_select == eExportSlicedFile)
    {
        if (!current_plate->is_slice_result_ready_for_export())
        {
            disable(reason_slice_plate);
        }
        if (is_all_plates)
            disable(reason_single_plate);
	}
	else if (m_print_select == eSendToPrinter)
	{
        if (m_plater->only_gcode_mode() || m_plater->using_exported_file())
            return true;
		if (!current_plate->is_slice_result_ready_for_print())
		{
			disable(reason_slice_plate);
		}
        if (is_all_plates)
            disable(reason_single_plate);
	}
    else if (m_print_select == eSendToPrinterAll)
    {
        if (m_plater->only_gcode_mode() || m_plater->using_exported_file())
            return true;
        if (!part_plate_list.is_all_slice_results_ready_for_print())
        {
            disable(reason_slice_all);
        }
    }
    else if (m_print_select == eExportAllSlicedFile)
    {
        if (!part_plate_list.is_all_slice_result_ready_for_export())
        {
            disable(reason_slice_all);
        }
    }
    else if (m_print_select == ePrintMultiMachine)
    {
        if (!current_plate->is_slice_result_ready_for_print())
        {
            disable(reason_slice_plate);
        }
        if (is_all_plates)
            disable(reason_single_plate);
    }else if (m_print_select == eSendMultiApp) {
        if (!current_plate->is_slice_result_ready_for_print()) {
            disable(reason_slice_plate);
        }
        if (is_all_plates)
            disable(reason_single_plate);
    }
    else if (m_print_select == eSendMultiAppAll) {
        if (!part_plate_list.is_all_slice_results_ready_for_print()) {
            enable = false;
        }
    }

    BOOST_LOG_TRIVIAL(info) << boost::format("m_print_select %1%, enable= %2% ")%m_print_select %enable;

    return enable;
}

void MainFrame::update_side_button_style()
{
    using R = MD3::Role;

    // Board action buttons (surface restyle handoff, section 5): 40 px tall
    // with the board soft radius, re-derived on every DPI and theme pass.
    const int      btn_height = FromDIP(MD3::Metrics::action_height);
    const double   radius     = MD3::Metrics::soft_radius(btn_height);
    const wxColour bar_bg     = prepare_bar_surface(); // the action bar's own ground behind the corners

    // Disabled, for every control in the group: no fill (the bar shows), a
    // SurfaceContainerHighest border, an Outline label. A disabled Print looks
    // exactly like a disabled Slice; Outline on the bar ground is 4.49:1 light
    // and 5.19:1 dark.
    const wxColour disabled_line = StateColor::semantic(R::SurfaceContainerHighest);
    const wxColour disabled_txt  = StateColor::semantic(R::Outline);

    // One helper styles every action button, so the bar ground behind the
    // rounded corners is set in exactly one place.
    auto style_action = [&](SideButton *btn, const StateColor &fill, const StateColor &border, const StateColor &label) {
        btn->SetBackgroundColor(fill);
        btn->SetBorderColor(border);
        btn->SetForegroundColor(label);
        btn->SetBottomColour(bar_bg);
        btn->SetEnglishOnly(true);
        btn->SetGlyphGap(8);
        btn->SetFocusInset(2);
    };

    // Tonal and Filled split buttons: hover and pressed are 8 % and 12 % state
    // layers of the label colour, through the same function Button uses.
    auto container_fill = [&](const wxColour &rest, const wxColour &on) {
        return StateColor(std::make_pair(bar_bg, (int) StateColor::Disabled),
                          std::make_pair(MD3::stateLayer(rest, on, 0.12), (int) StateColor::Pressed),
                          std::make_pair(MD3::stateLayer(rest, on, 0.08), (int) StateColor::Hovered),
                          std::make_pair(rest, (int) StateColor::Normal));
    };
    auto container_border = [&](const wxColour &rest, const wxColour &on) {
        return StateColor(std::make_pair(disabled_line, (int) StateColor::Disabled),
                          std::make_pair(MD3::stateLayer(rest, on, 0.12), (int) StateColor::Pressed),
                          std::make_pair(MD3::stateLayer(rest, on, 0.08), (int) StateColor::Hovered),
                          std::make_pair(rest, (int) StateColor::Normal));
    };
    auto label_colour = [&](const wxColour &on) {
        return StateColor(std::make_pair(disabled_txt, (int) StateColor::Disabled),
                          std::make_pair(on, (int) StateColor::Normal));
    };
    auto mix = [](const wxColour &over, const wxColour &under, double t) {
        auto ch = [t](int o, int u) { return (unsigned char) std::clamp((int) std::lround(o * t + u * (1.0 - t)), 0, 255); };
        return wxColour(ch(over.Red(), under.Red()), ch(over.Green(), under.Green()), ch(over.Blue(), under.Blue()));
    };

    const wxColour tonal    = StateColor::semantic(R::SecondaryContainer);
    const wxColour on_tonal = StateColor::semantic(R::OnSecondaryContainer);
    const wxColour filled    = StateColor::semantic(R::Primary);
    const wxColour on_filled = StateColor::semantic(R::OnPrimary);

    // Slice plate: Tonal, the next step before a print but never the commit.
    for (SideButton *btn : {m_slice_btn, m_slice_option_btn})
        style_action(btn, container_fill(tonal, on_tonal), container_border(tonal, on_tonal), label_colour(on_tonal));
    m_slice_btn->SetSplitSeam(StateColor(std::make_pair(disabled_line, (int) StateColor::Disabled),
                                         std::make_pair(mix(on_tonal, tonal, 0.20), (int) StateColor::Normal)),
                              MD3::Metrics::seam_inset);

    // Print plate: Filled, the one committing action, last in the row.
    for (SideButton *btn : {m_print_btn, m_print_option_btn})
        style_action(btn, container_fill(filled, on_filled), container_border(filled, on_filled), label_colour(on_filled));
    m_print_btn->SetSplitSeam(StateColor(std::make_pair(disabled_line, (int) StateColor::Disabled),
                                         std::make_pair(mix(on_filled, filled, 0.28), (int) StateColor::Normal)),
                              MD3::Metrics::seam_inset);

    // Slice and Print, Slice and Send: Outlined shortcuts on the bar ground.
    for (SideButton *btn : {m_slice_print_btn, m_slice_send_btn})
        style_action(btn,
                     StateColor(std::make_pair(bar_bg, (int) StateColor::Disabled),
                                std::make_pair(StateColor::semantic(R::SurfaceContainerHighest), (int) StateColor::Pressed),
                                std::make_pair(StateColor::semantic(R::SurfaceContainerHigh), (int) StateColor::Hovered),
                                std::make_pair(bar_bg, (int) StateColor::Normal)),
                     StateColor(std::make_pair(disabled_line, (int) StateColor::Disabled),
                                std::make_pair(StateColor::semantic(R::Outline), (int) StateColor::Pressed),
                                std::make_pair(StateColor::semantic(R::Outline), (int) StateColor::Hovered),
                                std::make_pair(StateColor::semantic(R::OutlineVariant), (int) StateColor::Normal)),
                     label_colour(StateColor::semantic(R::OnSurface)));

    // Labels: 13 px; Filled 700, Tonal 500, Outlined 400 (board .btn).
    auto label_font = [](int weight) {
        wxFont font = ::Label::Body_13;
        font.SetNumericWeight(weight);
        return font;
    };
    m_print_btn->SetFont(label_font(700));
    m_slice_btn->SetFont(label_font(500));
    m_slice_print_btn->SetFont(label_font(400));
    m_slice_send_btn->SetFont(label_font(400));

    // Geometry: 16 before the glyph, 20 px glyph, 8 gap, label, 16 after.
    auto layout_main = [&](SideButton *btn, int style) {
        btn->SetLayoutStyle(style);
        btn->SetTextLayout(SideButton::EHorizontalOrientation::HO_Left, FromDIP(16));
        btn->SetCornerRadius(radius);
        btn->SetExtraSize(wxSize(FromDIP(32), 0));
        btn->SetMinSize(wxSize(-1, btn_height));
    };
    // The options half of a split button: 36 wide, the chevron centred.
    auto layout_option = [&](SideButton *btn) {
        btn->SetLayoutStyle(3);
        btn->SetTextLayout(SideButton::EHorizontalOrientation::HO_Center);
        btn->SetCornerRadius(radius);
        btn->SetExtraSize(wxSize(0, 0));
        btn->SetMinSize(wxSize(FromDIP(36), btn_height));
    };

    layout_main(m_slice_btn, 2);
    layout_option(m_slice_option_btn);
    layout_main(m_slice_print_btn, 1);
    layout_main(m_slice_send_btn, 1);
    layout_main(m_print_btn, 2);
    layout_option(m_print_option_btn);
}

void MainFrame::hold_option_menu(SideButton *option, SidePopup *popup)
{
    if (!option || !popup)
        return;
    // The options half holds its pressed fill and shows ExpandLess while its
    // menu is open; the popup reports its close, which releases both.
    option->SetHeldPressed(true);
    if (MaterialIcon::available())
        option->SetLeadingGlyph(MaterialIcon::ExpandLess);
    wxWeakRef<SideButton> weak(option);
    popup->SetOnDismiss([weak]() {
        if (!weak)
            return;
        weak->SetHeldPressed(false);
        if (MaterialIcon::available())
            weak->SetLeadingGlyph(MaterialIcon::ExpandMore);
    });
}

void MainFrame::update_slice_print_status(SlicePrintEventType event, bool can_slice, bool can_print)
{
    // Status refreshes are observations, never cancellation requests.
    bool enable_print = true, enable_slice = true;

    if (!can_slice)
    {
        if (m_slice_select == eSlicePlate)
            enable_slice = false;
    }
    if (!can_print)
        enable_print = false;


    //process print logic
    wxString print_disabled_reason;
    if (enable_print)
    {
        enable_print = get_enable_print_status(print_disabled_reason);
    }

    //process slice logic
    if (enable_slice)
    {
        enable_slice = get_enable_slice_status();
    }

    bool old_slice_status = m_slice_btn->IsEnabled();

    BOOST_LOG_TRIVIAL(info) << boost::format("m_slice_select %1%: can_slice= %2%, can_print %3%, enable_slice %4%, enable_print %5% ")%m_slice_select % can_slice %can_print %enable_slice %enable_print;
    m_print_btn->Enable(enable_print);
    // A split button is one control: its options half takes the main half's state.
    if (m_print_option_btn) m_print_option_btn->Enable(enable_print);
    // Disabled-with-reason: a disabled Print button explains itself via its
    // tooltip; the tooltip is cleared as soon as printing becomes possible.
    m_print_btn->SetToolTip(enable_print ? wxString() : print_disabled_reason);
    m_slice_btn->Enable(enable_slice);
    if (m_slice_option_btn) m_slice_option_btn->Enable(enable_slice);
    const auto* output_plate = m_plater->get_partplate_list().get_curr_plate();
    const bool enable_output = !m_plater->is_background_process_slicing() && output_plate &&
        !m_plater->only_gcode_mode() && !m_plater->using_exported_file() &&
        !m_plater->sidebar().has_broken_mixed_filament() &&
        (output_plate->can_slice() || output_plate->is_slice_result_ready_for_print());
    m_slice_print_btn->Enable(enable_output);
    m_slice_send_btn->Enable(enable_output);
    m_slice_enable = enable_slice;
    m_print_enable = enable_print;

    update_helio_button_state();

    if (!old_slice_status && enable_slice) {
        m_plater->stop_helio_process();
        m_plater->reset_check_status();
    }

    update_prepare_action_bar_content();
}

void MainFrame::update_helio_button_state()
{
    if (!expand_program_holder)
        return;

    const PartPlate* current_plate = m_plater != nullptr ? m_plater->get_partplate_list().get_curr_plate() : nullptr;
    const bool helio_enabled = m_plater != nullptr && !m_plater->only_gcode_mode() &&
                               !m_plater->using_exported_file() && current_plate != nullptr &&
                               current_plate->is_slice_result_valid() && current_plate->can_slice() &&
                               !m_plater->sidebar().has_broken_mixed_filament() &&
                               !m_plater->is_background_process_slicing();
    expand_program_holder->updateExpandButtonBitmap(expand_helio_id, helio_enabled ? "helio_icon_topbar" : "helio_icon_topbar_disable");
    expand_program_holder->EnableExpandButton(expand_helio_id, helio_enabled);
}




void MainFrame::on_dpi_changed(const wxRect& suggested_rect)
{
    wxGetApp().update_fonts(this);
    this->SetFont(this->normal_font());

#ifdef _MSW_DARK_MODE
    // update common mode sizer
    if (!wxGetApp().tabs_as_menu())
        dynamic_cast<Notebook*>(m_tabpanel)->Rescale();
#endif

#ifndef __APPLE__
    // BBS
    m_topbar->Rescale();
#endif

    // BBS: session file-tabs — re-fetch fonts + re-layout for the new DPI.
    if (m_project_tabbar) {
        m_project_tabbar->Rescale();
        place_project_tabbar();
    }

    m_tabpanel->Rescale();

    update_side_button_style();
    m_slice_btn->Rescale();
    m_slice_print_btn->Rescale();
    m_slice_send_btn->Rescale();
    m_print_btn->Rescale();
    m_slice_option_btn->Rescale();
    m_print_option_btn->Rescale();
    expand_program_holder->msw_rescale();
    if (m_prepare_expand_btn)
        m_prepare_expand_btn->Rescale();
    update_prepare_action_bar_style();

    // update Plater
    wxGetApp().plater()->msw_rescale();

    // update Tabs
    //BBS GUI refactor: remove unused layout new/dlg
    //if (m_layout != ESettingsLayout::Dlg) // Do not update tabs if the Settings are in the separated dialog
    m_param_panel->msw_rescale();
    m_project->msw_rescale();
    m_monitor->msw_rescale();
    if (m_workflow_print) m_workflow_print->Rescale();
    if (m_multi_machine)
        m_multi_machine->msw_rescale();
    m_calibration->msw_rescale();
    if (m_web_device)
        m_web_device->msw_rescale();

    // BBS
#if 0
    for (size_t id = 0; id < m_menubar->GetMenuCount(); id++)
        msw_rescale_menu(m_menubar->GetMenu(id));
#endif

    // Workarounds for correct Window rendering after rescale

    /* Even if Window is maximized during moving,
     * first of all we should imitate Window resizing. So:
     * 1. cancel maximization, if it was set
     * 2. imitate resizing
     * 3. set maximization, if it was set
     */
    const bool is_maximized = this->IsMaximized();
    if (is_maximized)
        this->Maximize(false);

    /* To correct window rendering (especially redraw of a status bar)
     * we should imitate window resizing.
     */
    const wxSize& sz = this->GetSize();
    this->SetSize(sz.x + 1, sz.y + 1);
    this->SetSize(sz);

    this->Maximize(is_maximized);
}

void MainFrame::on_sys_color_changed()
{
    wxBusyCursor wait;

    // update label colors in respect to the system mode
    wxGetApp().init_label_colours();

#ifndef __WINDOWS__
    wxGetApp().force_colors_update();
    wxGetApp().update_ui_from_settings();
#endif //__APPLE__

#ifdef __WXMSW__
    wxGetApp().UpdateDarkUI(m_tabpanel);
    if (m_prepare_action_bar)
        wxGetApp().UpdateDarkUI(m_prepare_action_bar);
 //   m_statusbar->update_dark_ui();
#ifdef _MSW_DARK_MODE
    // update common mode sizer
    if (!wxGetApp().tabs_as_menu())
        dynamic_cast<Notebook*>(m_tabpanel)->Rescale();
#endif
#endif

    // Keep the frame's own client fill on the caption surface for the new
    // theme (see the ctor note: uncovered client regions must never fall back
    // to the light APPWORKSPACE grey).
    SetBackgroundColour(StateColor::semantic(MD3::Role::SurfaceContainerLow));

    // BBS
    if (m_topbar)
        m_topbar->Rescale();
    m_tabpanel->Rescale();
    if (m_project_tabbar) m_project_tabbar->Rescale();
    update_prepare_action_bar_style();
    // Re-resolve the Slice/Print MD3 tokens for the new light/dark scheme; they
    // are captured by value, so without this they would keep the old-theme
    // colours until the next DPI change.
    if (m_slice_btn)
        update_side_button_style();
    m_param_panel->msw_rescale();

    // update Plater
    wxGetApp().plater()->sys_color_changed();
    m_monitor->on_sys_color_changed();
    m_calibration->on_sys_color_changed();
    if (m_web_device) m_web_device->on_sys_color_changed();
    // update Tabs
    for (auto tab : wxGetApp().tabs_list)
        tab->sys_color_changed();
    for (auto tab : wxGetApp().model_tabs_list)
        tab->sys_color_changed();
    wxGetApp().plate_tab->sys_color_changed();

    if (m_workflow_print) m_workflow_print->ApplyTheme();
    MenuFactory::sys_color_changed(m_menubar);

    // Skip if DiffPresetDialog was never opened (lazy creation).
    if (m_diff_dialog)
        m_diff_dialog->on_sys_color_changed();

    WebView::RecreateAll();

    this->Refresh();
}

#ifdef _MSC_VER
    // \xA0 is a non-breaking space. It is entered here to spoil the automatic accelerators,
    // as the simple numeric accelerators spoil all numeric data entry.
static const wxString sep = "\t\xA0";
static const wxString sep_space = "\xA0";
#else
static const wxString sep = " - ";
static const wxString sep_space = "";
#endif

// Every feature page: register the handler a menu item runs under a stable id,
// so opening a feature from the page does exactly what its menu item does.
// Menus are rebuilt on language changes; registering again replaces the entry.
static std::function<void(wxCommandEvent&)> feature_command(const char* id, std::function<void()> run)
{
    FeatureFinder::Commands::instance().add(id, run);
    return [run](wxCommandEvent&) { run(); };
}

static wxMenu* generate_help_menu()
{
    wxMenu* helpMenu = new wxMenu();
    append_menu_item(helpMenu, wxID_ANY, _L("Every feature") + dots,
        _L("Every feature in this app, where it lives, and one click to open it"), [](wxCommandEvent&) {
            if (auto* frame = wxGetApp().mainframe) frame->open_every_feature();
        });
    // Groups in the Help menu: a separator and a heading that is not a command.
    const auto add_group = [helpMenu](const wxString& name) {
        helpMenu->AppendSeparator();
        helpMenu->Append(wxID_ANY, name)->Enable(false);
    };
    add_group(_L("Learn"));
    append_menu_item(helpMenu, wxID_ANY, _L("Documentation") + sep + PaletteIndex::docs_shortcut_label(),
        _L("Browse every feature article offline, inside the app"),
        [](wxCommandEvent &) { DocsBrowserDialog::ShowArticle(wxGetApp().mainframe); });
    append_menu_item(helpMenu, wxID_ANY, _L("Offline documentation") + dots,
        _L("Read bundled feature guides without opening a browser"), feature_command("offline-docs", []() {
            Documentation::ShowOfflineDocumentation(wxGetApp().mainframe);
        }));
#ifdef __WINDOWS__
    // shortcut key
    auto alt = GUI::shortkey_alt_prefix();
    append_menu_item(helpMenu, wxID_ANY, _L("Keyboard Shortcuts") + sep + "& Shift+" + alt +"?", _L("Show the list of the keyboard shortcuts"),
        feature_command("keyboard-shortcuts", []() { wxGetApp().keyboard_shortcuts(); }));
#else
    append_menu_item(helpMenu, wxID_ANY, _L("Keyboard Shortcuts") + sep + "& Shift+?", _L("Show the list of the keyboard shortcuts"),
                     feature_command("keyboard-shortcuts", []() { wxGetApp().keyboard_shortcuts(); }));
#endif
    append_menu_item(helpMenu, wxID_ANY, _L("Show Tip of the Day"), _L("Show Tip of the Day"), [](wxCommandEvent&) {
        wxGetApp().plater()->get_dailytips()->open();
        wxGetApp().plater()->get_current_canvas3D()->set_as_dirty();
        });
    // In-app changelog: every published release with dated, categorized,
    // commit-linked entries (resources/changelog/changelog.json).
    append_menu_item(helpMenu, wxID_ANY, _L("What's new / Changelog") + dots,
            _L("Browse every released version with its dated, commit-linked changes"),
            feature_command("changelog", []() {
                ChangelogDialog dialog(wxGetApp().mainframe);
                dialog.ShowModal();
            }));
    append_menu_item(helpMenu, wxID_ANY, _L("Dual-extruder slicing tutorial"), _L("Open the slicing tutorial video"),
        [](wxCommandEvent&) { play_dual_extruder_slice_video(); });
    append_menu_item(helpMenu, wxID_ANY, _L("Dual-extruder TPU tutorial"), _L("Open the TPU printing tutorial video"),
        [](wxCommandEvent&) { play_dual_extruder_print_tpu_video(); });
    add_group(_L("Set up"));
    // Practical setup: language, look, printers, inks, backups; saves as it goes.
    append_menu_item(helpMenu, wxID_ANY, _L("Set up Bambu Studio") + dots,
        _L("Language, look, printers, inks and backups in one guided pass that saves as it goes"),
        feature_command("practical-setup", []() {
            if (auto* frame = wxGetApp().mainframe) SetupWizardDialog::open(frame);
        }));
    // Show Beginner's Tutorial
    append_menu_item(helpMenu, wxID_ANY, _L("Setup Wizard"), _L("Setup Wizard"), feature_command("setup-wizard", []() { wxGetApp().ShowUserGuide(); }));
    // Open Config Folder
    append_menu_item(helpMenu, wxID_ANY, _L("Show Configuration Folder"), _L("Show Configuration Folder"),
        [](wxCommandEvent&) { Slic3r::GUI::desktop_open_datadir_folder(); });
    add_group(_L("Get help"));
    append_menu_item(helpMenu, wxID_ANY, _L("Report issue"), _L("Report issue"), [](wxCommandEvent &) {
        std::string url = "https://github.com/bambulab/BambuStudio/issues/new/choose";
        wxLaunchDefaultBrowser(url);
    });
    // Report a bug
    //append_menu_item(helpMenu, wxID_ANY, _L("Report Bug(TODO)"), _L("Report a bug of BambuStudio"),
    //    [](wxCommandEvent&) {
    //        //TODO
    //    });
    append_menu_item(helpMenu, wxID_ANY, _L("Open Network Test"), _L("Open Network Test"), [](wxCommandEvent&) {
            NetworkTestDialog dlg(wxGetApp().mainframe);
            dlg.ShowModal();
        });
    append_menu_item(helpMenu, wxID_ANY, _L("Status Hub") + dots,
        _L("Inspect status delivery and enrollment state"), feature_command("status-hub", []() {
            if (auto* frame = wxGetApp().mainframe)
                frame->open_service("status-hub", _L("Status Hub"), [](wxWindow* parent) { return new StatusHubPanel(parent); });
        }));
    add_group(_L("Updates and about"));
    append_menu_item(helpMenu, wxID_ANY, _L("Upcoming update progress"), _L("View the current release build and its stages"),
        [](wxCommandEvent&) { if (auto *frame = wxGetApp().mainframe) frame->show_update_build_progress(); });
    // Check New Version
    append_menu_item(helpMenu, wxID_ANY, _L("Check for Update"), _L("Check for Update"),
        [](wxCommandEvent&) {
            wxGetApp().check_new_version(true, 1);
        }, "", nullptr, []() {
            return true;
        });
    append_menu_item(helpMenu, wxID_ANY, _L("Check for Presets Update"), _L("Check for Presets Update"), [](wxCommandEvent &) {
        wxGetApp().check_config_updates_from_menu();
    });
    // About
#ifndef __APPLE__
    wxString about_title = wxString::Format(_L("&About %s"), wxGetApp().app_display_name());
    append_menu_item(helpMenu, wxID_ANY, about_title, about_title,
            [](wxCommandEvent&) { Slic3r::GUI::about(); });
#endif

    return helpMenu;
}


static void add_common_publish_menu_items(wxMenu* publish_menu, MainFrame* mainFrame)
{
#ifndef __WINDOWS__
    append_menu_item(publish_menu, wxID_ANY, _L("Upload Models"), _L("Upload Models"),
        [](wxCommandEvent&) {
            if (!wxGetApp().getAgent()) {
                BOOST_LOG_TRIVIAL(info) << "publish: no agent";
                return;
            }

            json j;
            NetworkAgent* agent = GUI::wxGetApp().getAgent();
            if (agent)
                agent->track_event("enter_model_mall", j.dump());

            //if (GUI::wxGetApp().plater()->model().objects.empty()) return;
            wxGetApp().open_publish_page_dialog();
        });

    append_menu_item(publish_menu, wxID_ANY, _L("Download Models"), _L("Download Models"),
        [](wxCommandEvent&) {
            if (!wxGetApp().getAgent()) {
                BOOST_LOG_TRIVIAL(info) << "publish: no agent";
                return;
}

            //if (GUI::wxGetApp().plater()->model().objects.empty()) return;
            wxGetApp().open_mall_page_dialog();
        });
#endif
}

static void add_common_view_menu_items(wxMenu* view_menu, MainFrame* mainFrame, std::function<bool(void)> can_change_view)
{
    // The camera control accelerators are captured by GLCanvas3D::on_char().
    append_menu_item(view_menu, wxID_ANY, _L("Default View") + "\t" + ctrl + "0", _L("Default View"), [mainFrame](wxCommandEvent&) {
        mainFrame->select_view("plate");
        mainFrame->plater()->get_current_canvas3D()->zoom_to_bed();
        },
        "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
    //view_menu->AppendSeparator();
    //TRN To be shown in the main menu View->Top
    append_menu_item(view_menu, wxID_ANY, _L("Top") + "\t" + ctrl + "1", _L("Top View"), [mainFrame](wxCommandEvent&) { mainFrame->select_view("top"); },
        "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
    //TRN To be shown in the main menu View->Bottom
    append_menu_item(view_menu, wxID_ANY, _L("Bottom") + "\t" + ctrl + "2", _L("Bottom View"), [mainFrame](wxCommandEvent&) { mainFrame->select_view("bottom"); },
        "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
    append_menu_item(view_menu, wxID_ANY, _L("Front") + "\t" + ctrl + "3", _L("Front View"), [mainFrame](wxCommandEvent&) { mainFrame->select_view("front"); },
        "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
    append_menu_item(view_menu, wxID_ANY, _L("Rear") + "\t" + ctrl + "4", _L("Rear View"), [mainFrame](wxCommandEvent&) { mainFrame->select_view("rear"); },
        "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
    append_menu_item(view_menu, wxID_ANY, _CTX(L_CONTEXT("Left", "Camera"), "Camera") + "\t" + ctrl + "5", _L("Left View"),[mainFrame](wxCommandEvent &) {mainFrame->select_view("left"); },
        "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
    append_menu_item(view_menu, wxID_ANY, _CTX(L_CONTEXT("Right", "Camera"), "Camera") + "\t" + ctrl + "6", _L("Right View"),[mainFrame](wxCommandEvent &) { mainFrame->select_view("right"); },
        "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
    append_menu_item(view_menu, wxID_ANY, _CTX(L_CONTEXT("Isometric", "Camera"), "Camera") + "\t" + ctrl + "7", _L("Isometric View"), [mainFrame](wxCommandEvent &) { mainFrame->select_view("iso"); }, "",
        nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
#if !BBL_RELEASE_TO_PUBLIC
    append_menu_item(view_menu, wxID_ANY, _CTX(L_CONTEXT("Isometric", "Camera"), "Camera") + " 1", _L("Isometric View") + " 1",
        [mainFrame](wxCommandEvent &) { mainFrame->select_view("iso_1"); }, "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
    append_menu_item(view_menu, wxID_ANY, _CTX(L_CONTEXT("Isometric", "Camera"), "Camera") + " 2", _L("Isometric View") + " 2",
        [mainFrame](wxCommandEvent &) { mainFrame->select_view("iso_2"); },"", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
    append_menu_item(view_menu, wxID_ANY, _CTX(L_CONTEXT("Isometric", "Camera"), "Camera") + " 3", _L("Isometric View") + " 3",
        [mainFrame](wxCommandEvent &) { mainFrame->select_view("iso_3"); }, "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
#endif
#ifdef __APPLE__//In the macOS menu, single-key shortcuts are not supported, so this option is hidden temporarily. The actual functionality still works normally.
    append_menu_item(view_menu, wxID_ANY, _L("Fit Camera"), _L("Fit camera to scene or selected object."),
        [mainFrame](wxCommandEvent &) { mainFrame->view_zoom_to_fit(); }, "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
#else
    append_menu_item(view_menu, wxID_ANY, _L("Fit Camera") + "\t" "Z", _L("Fit camera to scene or selected object."),
        [mainFrame](wxCommandEvent &) { mainFrame->view_zoom_to_fit(); }, "", nullptr, [can_change_view]() { return can_change_view(); }, mainFrame);
#endif
}

void MainFrame::init_menubar_as_editor()
{
#ifdef __APPLE__
    m_menubar = new wxMenuBar();
#endif

    // File menu
    wxMenu* fileMenu = new wxMenu;
    // The local tools live in their own Tools menu, not at the bottom of File.
    wxMenu* toolsMenu = new wxMenu;
    {
#ifdef __APPLE__
        // New Window
        append_menu_item(fileMenu, wxID_ANY, _L("New Window"), _L("Start a new window"),
                         [](wxCommandEvent&) { start_new_slicer(); }, "", nullptr,
            [this] { return m_plater != nullptr && wxGetApp().app_config->get("app", "single_instance") == "false"; }, this);
#endif
        // New Project
        // BBS: session file-tabs — open in a NEW tab instead of replacing in place.
        append_menu_item(fileMenu, wxID_ANY, _L("New Project") + "\t" + ctrl + "N", _L("Start a new project"),
            [this](wxCommandEvent&) { new_project_tab(); }, "", nullptr,
            [this](){return can_start_new_project(); }, this);
        // Open Project

#ifndef __APPLE__
        append_menu_item(fileMenu, wxID_ANY, _L("Open Project") + dots + "\t" + ctrl + "O", _L("Open a project file"),
            [this](wxCommandEvent&) { open_project_tab(); }, "menu_open", nullptr,
            [this](){return can_open_project(); }, this);
#else
        append_menu_item(fileMenu, wxID_ANY, _L("Open Project") + dots + "\t" + ctrl + "O", _L("Open a project file"),
            [this](wxCommandEvent&) { open_project_tab(); }, "", nullptr,
            [this](){return can_open_project(); }, this);
#endif

        // Recent Project
        wxMenu* recent_projects_menu = new wxMenu();
        wxMenuItem* recent_projects_submenu = append_submenu(fileMenu, recent_projects_menu, wxID_ANY, _L("Recent projects"), "");
        m_recent_projects.UseMenu(recent_projects_menu);
        Bind(wxEVT_MENU, [this](wxCommandEvent& evt) {
            size_t file_id = evt.GetId() - wxID_FILE1;
            wxString filename = m_recent_projects.GetHistoryFile(file_id);
                open_recent_project(file_id, filename);
            }, wxID_FILE1, wxID_FILE1 + 49); // [5050, 5100)

        std::vector<std::string> recent_projects = wxGetApp().app_config->get_recent_projects();
        std::reverse(recent_projects.begin(), recent_projects.end());
        for (const std::string& project : recent_projects)
        {
            m_recent_projects.AddFileToHistory(from_u8(project));
        }
        m_recent_projects.LoadThumbnailsAsync();

        Bind(wxEVT_UPDATE_UI, [this](wxUpdateUIEvent& evt) { evt.Enable(can_open_project() && (m_recent_projects.GetCount() > 0)); }, recent_projects_submenu->GetId());

        // BBS: close save project
#ifndef __APPLE__
        append_menu_item(fileMenu, wxID_ANY, _L("Save Project") + "\t" + ctrl + "S", _L("Save current project to file"),
            [this](wxCommandEvent&) { if (m_plater) save_project(); }, "menu_save", nullptr,
            [this](){return m_plater != nullptr && can_save(); }, this);
#else
        append_menu_item(fileMenu, wxID_ANY, _L("Save Project") + "\t" + ctrl + "S", _L("Save current project to file"),
            [this](wxCommandEvent&) { if (m_plater) save_project(); }, "", nullptr,
            [this](){return m_plater != nullptr && can_save(); }, this);
#endif


#ifndef __APPLE__
        append_menu_item(fileMenu, wxID_ANY, _L("Save Project as") + dots + "\t" + ctrl + "Shift+" + "S", _L("Save current project as"),
            [this](wxCommandEvent&) { if (m_plater) m_plater->save_project(true); }, "menu_save", nullptr,
            [this](){return m_plater != nullptr && can_save_as(); }, this);
#else
        append_menu_item(fileMenu, wxID_ANY, _L("Save Project as") + dots + "\t" + ctrl + "Shift+" + "S", _L("Save current project as"),
            [this](wxCommandEvent&) { if (m_plater) m_plater->save_project(true); }, "", nullptr,
            [this](){return m_plater != nullptr && can_save_as(); }, this);
#endif

        append_menu_item(fileMenu, wxID_ANY, _L("Show Project in Folder"), _L("Show current project in folder"),
            [this](wxCommandEvent&) {
                if (m_plater) {
                    const wxString filename = m_plater->get_project_filename(".3mf");
                    if (!filename.IsEmpty() && wxFileExists(filename))
                        Slic3r::GUI::desktop_open_any_folder(into_u8(filename));
                }
            }, "", nullptr,
            [this]() {
                if (m_plater == nullptr)
                    return false;
                const wxString filename = m_plater->get_project_filename(".3mf");
                return !filename.IsEmpty() && wxFileExists(filename);
            }, this);


        append_menu_item(fileMenu, wxID_ANY, _L("Version history") + dots,
            _L("Browse and restore local Git-backed project versions"),
            feature_command("version-history", [this]() { show_project_history(); }), "", nullptr,
            [this](){return m_plater != nullptr; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Every feature") + dots,
            _L("Every feature of the application in one searchable list, with filters and what is not ready yet"),
            [this](wxCommandEvent &) { open_every_feature(); }, "", nullptr,
            []() { return true; }, this);
        toolsMenu->AppendSeparator();

        append_menu_item(toolsMenu, wxID_ANY, _L("Local tools") + dots,
            _L("Every local tool on one page: what each holds now, pins, search and what they finished"),
            feature_command("local-tools", []() { LocalToolsHubPanel::open(); }), "", nullptr,
            []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Quicktype Studio") + dots,
            _L("Edit JSON and generate types locally"), [this](wxCommandEvent &) {
                wxDialog dialog(this, wxID_ANY, _L("Quicktype Studio"), wxDefaultPosition,
                                FromDIP(wxSize(960, 700)), wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER);
                const wxFileName page(from_u8(resources_dir()) + "/web/quicktype/index.html");
                if (!page.FileExists()) {
                    MessageDialog(this, _L("Quicktype Studio resources are missing."), _L("Quicktype Studio"), wxOK | wxICON_ERROR).ShowModal();
                    return;
                }
#ifdef __WXMSW__
                const auto backend = wxWebViewBackendEdge;
#else
                const auto backend = wxWebViewBackendDefault;
#endif
                auto *browser = wxWebView::New(&dialog, wxID_ANY, wxFileSystem::FileNameToURL(page),
                                              wxDefaultPosition, wxDefaultSize, backend);
                if (!browser) {
                    MessageDialog(this, _L("The embedded browser is unavailable."), _L("Quicktype Studio"), wxOK | wxICON_ERROR).ShowModal();
                    return;
                }
                auto *layout = new wxBoxSizer(wxVERTICAL);
                browser->EnableContextMenu(false);
                layout->Add(browser, 1, wxEXPAND);
                dialog.SetSizer(layout);
                dialog.CentreOnParent();
                dialog.ShowModal();
            }, "", nullptr, []() { return true; }, this);

        // Groups in the Local tools menu: a separator and a heading that is not a command.
        const auto add_tools_group = [toolsMenu](const wxString& name) {
            toolsMenu->AppendSeparator();
            toolsMenu->Append(wxID_ANY, name)->Enable(false);
        };

        add_tools_group(_L("Printer"));

        append_menu_item(toolsMenu, wxID_ANY, _L("AI filament scanner") + dots,
            _L("Snap a spool photo on your phone; a local model identifies it and loads an AMS slot"),
            feature_command("filament-scanner", [this]() { MD3Dialog::OpenTool<FilamentScanDialog>(this); }), "", nullptr,
            []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Smart home") + dots,
            _L("Home Assistant speakers, media controls, TTS narrator and alert lights"),
            feature_command("smart-home", [this]() { MD3Dialog::OpenTool<SmartHomeDialog>(this); }), "", nullptr,
            []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Melody creator") + dots,
            _L("Compose a tune the printer plays, preview it, send it to the printer or add it to the start or end G-code"),
            feature_command("melody", [this]() { MD3Dialog::OpenTool<MelodyCreatorDialog>(this); }), "", nullptr,
            []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Live charts") + dots,
            _L("Temperatures, AMS humidity and the part cooling fan of the selected printer over time"),
            feature_command("live-charts", []() { LiveCharts::LiveChartsPanel::open(); }), "", nullptr, []() { return true; }, this);
        // Every feature and the palette open the charts straight on one series.
        FeatureFinder::Commands::instance().add("live-charts-humidity", []() { LiveCharts::LiveChartsPanel::open(int(LiveCharts::Kind::Humidity)); });
        FeatureFinder::Commands::instance().add("live-charts-fan", []() { LiveCharts::LiveChartsPanel::open(int(LiveCharts::Kind::Fan)); });

        append_menu_item(toolsMenu, wxID_ANY, _L("Cold pull all rack hotends") + dots,
            _L("A guide started by hand, never part of a print: each H2C rack hotend in turn, through the touchscreen cold pull"),
            feature_command("rack-cold-pull", [this]() {
                auto* devices = wxGetApp().getDeviceManager();
                MachineObject* machine = devices ? devices->get_selected_machine() : nullptr;
                const auto rack = machine ? machine->GetNozzleRack() : nullptr;
                if (SupportsRackColdPull(rack))
                    ShowRackColdPullDialog(this, rack);
                else // A dialog, not a canvas toast: the menu opens on every page, not only Prepare.
                    MessageDialog(this, _L("Select a connected H2C with its hotend rack first. Nothing was sent to the printer."),
                                  _L("Cold pull all rack hotends"), wxOK | wxICON_INFORMATION).ShowModal();
            }), "", nullptr, []() { return true; }, this);

        add_tools_group(_L("Files and models"));

        // LAN model drop (docs/features/application-integration/lan-model-drop.md): the settings
        // section, and the invite someone opens to send a model to this computer.
        append_menu_item(toolsMenu, wxID_ANY, _L("LAN model drop") + dots,
            _L("Receive 3D models that people on your local network send through the drop site"),
            feature_command("lan-drop", []() { LanModelDrop::open_preferences_section(); }), "", nullptr,
            []() { return true; }, this);
        append_menu_item(toolsMenu, wxID_ANY, _L("Invite someone to send a model") + dots,
            _L("Show the link and QR code of the LAN drop site"),
            [this](wxCommandEvent&) { LanModelDrop::open_invite_dialog(this); }, "", nullptr,
            []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Local file converter") + dots,
            _L("Convert local files with verified bundled adapters"),
            feature_command("converter", [this]() {
                open_service("converter", _L("Local file converter"), [](wxWindow* parent) {
                    const auto root = std::filesystem::path(wxStandardPaths::Get().GetExecutablePath().ToStdWstring()).parent_path();
                    return new LocalConverterPanel(parent, LocalConverter::PackageProof{
                        root, root / "BambuStudio_converter_worker.exe", FeatureServices::converter_worker_hash(root)},
                        std::filesystem::u8path(data_dir()) / "local-converter");
                });
            }), "", nullptr, []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Base64 toolkit") + dots,
            _L("Encode and decode text, files beside the originals and data: URLs on this computer"),
            feature_command("base64", [this]() {
                open_service("base64", _L("Base64 toolkit"), [](wxWindow* parent) { return new Base64ToolkitPanel(parent); });
            }), "", nullptr, []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Drawing board") + dots,
            _L("Draw on a capture of the plate with seven pens, versions and export, saved on this computer"),
            feature_command("drawing", []() { Drawing::DrawingPanel::open(); }), "", nullptr, []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Local model suite") + dots,
            _L("Inspect local Ollama models, catalog availability and guided tools"),
            feature_command("model-suite", [this]() { show_ollama_suite(this, std::filesystem::u8path(data_dir())); }), "", nullptr,
            []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Extensions") + dots,
            _L("Steps after slicing, comment lines in exported G-code and commands of your own, each asking first"),
            feature_command("extensions", []() { Extensions::Runtime::open_manager(); }), "", nullptr, []() { return true; }, this);

        add_tools_group(_L("Windows and games"));

        append_menu_item(toolsMenu, wxID_ANY, _L("Virtual disks") + dots,
            _L("Every VHD, VHDX and ISO you add: attach, create, grow, compact, chains, merge and Quick pack"),
            feature_command("virtual-disks", []() { VirtualDisks::VirtualDisksPanel::open(); }), "", nullptr, []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Virtual machines") + dots,
            _L("Hyper-V guests: create with checks, start, checkpoints, restore, export, import and remove"),
            feature_command("virtual-machines", []() { VirtualMachines::VirtualMachinesPanel::open(); }), "", nullptr, []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Installer builder") + dots,
            _L("Build Inno Setup, MSI, NSIS and portable zip installers from one project, then test install each one"),
            feature_command("installer-builder", []() { InstallerBuilder::InstallerBuilderPanel::open(); }), "", nullptr, []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Web app builder") + dots,
            _L("Make a website from pages and blocks, preview it, then deploy it in a Docker or Podman container with a check that the right page answers"),
            feature_command("web-app-builder", []() { WebAppBuilder::WebAppBuilderPanel::open(); }), "", nullptr, []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Remote Quick pack") + dots,
            _L("Pack a folder into a VHDX on a GitHub-hosted Windows runner, sent there and back encrypted in checked parts, with the temporary repository deleted after"),
            feature_command("remote-quick-pack", []() { RemoteQuickPack::RemoteQuickPackPanel::open(); }), "", nullptr, []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Minecraft servers") + dots,
            _L("Create, adopt and run Java servers: console, every setting, players, versions, backups, schedules and a world generator"),
            feature_command("minecraft-servers", []() { GameServers::ServersPanel::open(); }), "", nullptr, []() { return true; }, this);

        add_tools_group(_L("Safety and settings"));

        append_menu_item(toolsMenu, wxID_ANY, _L("Element locks") + dots,
            _L("Every element you locked, with Unlock beside each"),
            feature_command("element-locks", [this]() { ElementLocks::open_manager(this); }), "", nullptr, []() { return true; }, this);

        const auto open_security = [this](const std::string& destination, const wxString& title) {
            try {
                auto& services = wxGetApp().local_security();
                open_service(destination, title, [&services, destination](wxWindow* parent) {
                    if (destination == "authenticator") return services.authenticator(parent);
                    if (destination == "identity-history") return services.history(parent);
                    return services.support(parent);
                });
            } catch (...) {
                if (auto* plate = wxGetApp().plater())
                    plate->get_notification_manager()->push_notification(into_u8(_L("Local security is unavailable. No protected action was performed.")));
            }
        };
        append_menu_item(toolsMenu, wxID_ANY, _L("Authenticator") + dots,
            _L("Manage local time-based authentication codes"),
            feature_command("authenticator", [open_security]() { open_security("authenticator", _L("Authenticator")); }),
            "", nullptr, [] { return true; }, this);
        append_menu_item(toolsMenu, wxID_ANY, _L("Identity history") + dots,
            _L("Enroll an independent history password and inspect encrypted identity changes"),
            feature_command("identity-history", [open_security]() { open_security("identity-history", _L("Identity history")); }),
            "", nullptr, [] { return true; }, this);
        append_menu_item(toolsMenu, wxID_ANY, _L("Local support tickets") + dots,
            _L("Manage local-only support records; nothing is sent anywhere"),
            feature_command("local-support", [open_security]() { open_security("local-support", _L("Local support tickets")); }),
            "", nullptr, [] { return true; }, this);

        // "&" marks a mnemonic in a menu label, so it is doubled to show the ampersand itself.
        wxString config_profiles_label = _L("Config profiles & backup");
        config_profiles_label.Replace("&", "&&");
        append_menu_item(toolsMenu, wxID_ANY, config_profiles_label + dots,
            _L("Export or import the complete data folder (secrets included, slide-to-confirm) and manage unlimited profiles with local Git snapshot history"),
            feature_command("config-profiles", [this]() { ConfigProfilesDialog(this).ShowModal(); }), "", nullptr,
            []() { return true; }, this);

        append_menu_item(toolsMenu, wxID_ANY, _L("Scheduled settings") + dots,
            _L("Schedule presentation without replacing stored preferences"),
            feature_command("scheduled-settings", [this]() {
                auto* service = wxGetApp().scheduled_preferences();
                if (service) open_service("scheduled-settings", _L("Scheduled settings"),
                    [service](wxWindow* parent) { return service->create_panel(parent); });
            }), "", nullptr, []() { return wxGetApp().scheduled_preferences() != nullptr; }, this);

        // Open the current project's folder in the configured external editor
        // (Preferences > General > External editor). "custom" routes to the
        // user-picked executable; any other value resolves through the
        // detected-editor table with a sensible default fallback.
        append_menu_item(fileMenu, wxID_ANY, _L("Open in External Editor"),
            _L("Open the current project's folder in the configured external editor"),
            feature_command("external-editor", [this]() {
                if (!m_plater) return;
                wxString proj = m_plater->get_project_filename(".3mf");
                if (proj.IsEmpty()) {
                    if (m_plater->get_notification_manager())
                        m_plater->get_notification_manager()->push_notification(
                            _u8L("Open or save a project first. The external editor opens the project's folder."));
                    return;
                }
                boost::filesystem::path folder = boost::filesystem::path(into_u8(proj)).parent_path();
                AppConfig *cfg = wxGetApp().app_config;
                wxString editor_exe;
                if (cfg->get("external_editor") == "custom") {
                    // An explicit Custom choice must never silently fall back to
                    // an auto-detected editor: honor the picked path or warn.
                    editor_exe = from_u8(cfg->get("external_editor_path"));
                } else {
                    FoundEditor editor = find_editor_or_default(cfg->get("external_editor"));
                    editor_exe = from_u8(editor.exe_path);
                }
                if (editor_exe.IsEmpty() || !wxFileName::FileExists(editor_exe)) {
                    wxDialog setup(this, wxID_ANY, _L("External editor"));
                    auto* layout = new wxBoxSizer(wxVERTICAL);
                    layout->Add(new Label(&setup, _L("Choose the external editor executable")),
                                wxSizerFlags().Border(wxALL, setup.FromDIP(8)));
                    auto* picker = new wxFilePickerCtrl(&setup, wxID_ANY, wxEmptyString,
                        _L("Choose the external editor executable"),
#ifdef __WXMSW__
                        _L("Executable files") + " (*.exe)|*.exe",
#else
                        wxFileSelectorDefaultWildcardStr,
#endif
                        wxDefaultPosition, setup.FromDIP(wxSize(360, 44)),
                        wxFLP_USE_TEXTCTRL | wxFLP_OPEN | wxFLP_FILE_MUST_EXIST);
                    picker->SetName(_L("External editor path"));
                    layout->Add(picker, wxSizerFlags().Expand().Border(wxALL, setup.FromDIP(8)));
                    auto* result = new Label(&setup, wxEmptyString);
                    layout->Add(result, wxSizerFlags().Border(wxLEFT | wxRIGHT, setup.FromDIP(8)));
                    auto* buttons = new wxBoxSizer(wxHORIZONTAL);
                    buttons->AddStretchSpacer();
                    auto* cancel = new Button(&setup, _L("Cancel"));
                    cancel->SetVariant(Button::Variant::Outlined);
                    cancel->SetMinSize(setup.FromDIP(wxSize(-1, 44)));
                    cancel->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) { setup.EndModal(wxID_CANCEL); });
                    buttons->Add(cancel, wxSizerFlags().Border(wxRIGHT, setup.FromDIP(8)));
                    auto* save = new Button(&setup, _L("Save"));
                    buttons->Add(save);
                    save->SetMinSize(setup.FromDIP(wxSize(-1, 44)));
                    layout->Add(buttons, wxSizerFlags().Expand().Border(wxALL, setup.FromDIP(8)));
                    save->Bind(wxEVT_BUTTON, [&](wxCommandEvent&) {
                        wxFileName selected(picker->GetPath());
                        if (!selected.IsAbsolute() || !selected.FileExists() || !selected.IsFileExecutable()
#ifdef __WXMSW__
                            || selected.GetExt().CmpNoCase("exe") != 0
#endif
                        ) {
                            result->SetLabel(_L("Choose a valid executable file."));
                            setup.Fit();
                            picker->SetFocus();
                            return;
                        }
                        editor_exe = selected.GetFullPath();
                        cfg->set("external_editor_path", into_u8(editor_exe));
                        cfg->set("external_editor", "custom");
                        cfg->save();
                        setup.EndModal(wxID_OK);
                    });
                    setup.SetSizerAndFit(layout);
                    picker->SetFocus();
                    if (setup.ShowModal() != wxID_OK) return;
                    if (auto* notifications = m_plater->get_notification_manager())
                        notifications->push_notification(_u8L("External editor saved."));
                }
                open_in_external_editor(editor_exe, from_u8(folder.string()));
            }), "", nullptr,
            [this](){return m_plater != nullptr && !m_plater->get_project_filename(".3mf").IsEmpty(); }, this);


        fileMenu->AppendSeparator();

        // BBS
        wxMenu *import_menu = new wxMenu();
        append_menu_item(import_menu, wxID_ANY, _L("Import 3MF/STL/STEP/SVG/OBJ/AMF") + dots + "\t" + ctrl + "I", _L("Load a model"),
            [this](wxCommandEvent&) { if (m_plater) {
            m_plater->add_file();
        } }, "menu_import", nullptr,
            [this](){return can_add_models(); }, this);
        append_menu_item(import_menu, wxID_ANY, _L("Import Configs") + dots /*+ "\tCtrl+I"*/, _L("Load configs"),
            [this](wxCommandEvent&) { load_config_file(); }, "menu_import", nullptr,
            [this](){return true; }, this);
        append_menu_item(import_menu, wxID_ANY, _L("Model Creator") + dots,
            _L("Describe, preview, and explicitly add a model to the plate"),
            [this](wxCommandEvent&) {
                if (!m_plater) return;
                ModelCreator::ModelCreatorDialog dialog(this, [this](const std::filesystem::path &mesh) {
                    if (m_plater) m_plater->load_files(std::vector<std::string>{mesh.u8string()}, LoadStrategy::LoadModel);
                });
                dialog.ShowModal();
            }, "menu_import", nullptr, [this](){return can_add_models(); }, this);

        append_menu_item(import_menu, wxID_ANY, _L("Import SVG as color regions") + dots,
            _L("Build a part for every area enclosed by the SVG's colored outlines"),
            [this](wxCommandEvent&) {
                if (m_plater == nullptr)
                    return;
                wxFileDialog dialog(this, _L("Choose an SVG file:"), from_u8(wxGetApp().app_config->get_last_dir()),
                                    wxEmptyString, "SVG files (*.svg)|*.svg;*.SVG", wxFD_OPEN | wxFD_FILE_MUST_EXIST);
                if (dialog.ShowModal() != wxID_OK)
                    return;
                wxGetApp().obj_list()->load_svg_color_regions(into_u8(dialog.GetPath()));
            }, "menu_import", nullptr,
            [this](){return can_add_models(); }, this);

        append_submenu(fileMenu, import_menu, wxID_ANY, _L("Import"), "");


        wxMenu* export_menu = new wxMenu();
        // BBS export as STL
        append_menu_item(export_menu, wxID_ANY, _L("Export all objects as one STL") + dots, _L("Export all objects as one STL"),
            [this](wxCommandEvent&) { if (m_plater) m_plater->export_stl(); }, "menu_export_stl", nullptr,
            [this](){return can_export_model(); }, this);
        append_menu_item(export_menu, wxID_ANY, _L("Export all objects as STLs") + dots, _L("Export all objects as STLs"),
            [this](wxCommandEvent&) { if (m_plater) m_plater->export_stl(false, false, true); }, "menu_export_stl", nullptr,
            [this](){return can_export_model(); }, this);
        append_menu_item(export_menu, wxID_ANY, _L("Export current version only as 3MF") + dots/* + "\tCtrl+G"*/, _L("Export the current project without its version history"),
            [this](wxCommandEvent&) { if (m_plater) m_plater->export_core_3mf(); }, "menu_export_sliced_file", nullptr,
            [this](){return can_export_model(); }, this);
        // BBS export .gcode.3mf
        append_menu_item(export_menu, wxID_ANY, _L("Export plate sliced file") + dots + "\t" + ctrl + "G", _L("Export current sliced file"),
            [this](wxCommandEvent&) { if (m_plater) wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_EXPORT_SLICED_FILE)); }, "menu_export_sliced_file", nullptr,
            [this](){return can_export_gcode(); }, this);

        // One sliced file per chosen ink, for the printer's USB drive.
        append_menu_item(export_menu, wxID_ANY, _L("Multi-slice") + dots, _L("Slice the plate once for each chosen ink and save one sliced file per ink"),
            feature_command("multi-slice", [this]() { if (m_plater) MultiSliceDialog(this).ShowModal(); }), "menu_export_sliced_file", nullptr,
            [this]() { return can_export_model(); }, this);

        append_menu_item(export_menu, wxID_ANY, _L("Export all plate sliced file") + dots/* + "\tCtrl+G"*/, _L("Export all plate sliced file"),
            [this](wxCommandEvent&) { if (m_plater) wxPostEvent(m_plater, SimpleEvent(EVT_GLTOOLBAR_EXPORT_ALL_SLICED_FILE)); }, "menu_export_sliced_file", nullptr,
            [this]() {return can_export_all_gcode(); }, this);

        append_menu_item(export_menu, wxID_ANY, _L("Export G-code") + dots/* + "\tCtrl+G"*/, _L("Export current plate as G-code"),
            [this](wxCommandEvent&) { if (m_plater) m_plater->export_gcode(false); }, "menu_export_gcode", nullptr,
            [this]() {return can_export_gcode(); }, this);

        append_menu_item(export_menu, wxID_ANY, _L("Export toolpaths as OBJ") + dots, _L("Export toolpaths as OBJ"),
            [this](wxCommandEvent&) { if (m_plater != nullptr) m_plater->export_toolpaths_to_obj(); }, "menu_export_toolpaths", nullptr,
            [this]() {return can_export_toolpaths(); }, this);

        append_menu_item(
            export_menu, wxID_ANY, _L("Export Preset Bundle") + dots /* + "\tCtrl+E"*/, _L("Export current configuration to files"),
            [this](wxCommandEvent &) { export_config(); },
            "menu_export_config", nullptr,
            []() { return true; }, this);

        export_menu->AppendSeparator();
        // "Export everything": every record the app owns, in every format.
        append_menu_item(export_menu, wxID_ANY, _L("Export object list") + dots, _L("Export every object's name, parts, instances and size as JSON, CSV, YAML, TOML, XML, Markdown, HTML or an archive"),
            [this](wxCommandEvent&) { if (m_plater) ExportDialog::run(this, Export::object_list_dataset(m_plater->model())); }, "", nullptr,
            [this]() { return can_export_model(); }, this);
        append_menu_item(export_menu, wxID_ANY, _L("Export print statistics") + dots, _L("Export the current plate's estimated times, filament use and flush volumes as JSON, YAML, TOML, XML, CSV, Markdown, HTML or an archive"),
            [this](wxCommandEvent&) {
                if (m_plater == nullptr) return;
                PartPlate *plate = m_plater->get_partplate_list().get_curr_plate();
                if (plate == nullptr || plate->get_slice_result() == nullptr) return;
                ExportDialog::run(this, Export::print_statistics_dataset(*plate->get_slice_result(), plate->get_index(), plate->get_plate_name()));
            }, "", nullptr,
            [this]() { return can_export_gcode(); }, this);
        append_menu_item(export_menu, wxID_ANY, _L("Export preferences") + dots, _L("Export every preference section as JSON, YAML, TOML, XML, CSV, Markdown, HTML or an archive"),
            [this](wxCommandEvent&) { if (wxGetApp().app_config != nullptr) ExportDialog::run(this, Export::app_config_dataset(*wxGetApp().app_config)); }, "", nullptr,
            []() { return true; }, this);

        append_submenu(fileMenu, export_menu, wxID_ANY, _L("Export"), "");

        // Publish to MakerWorld
        append_menu_item(
            fileMenu, wxID_ANY, _L("Publish to MakerWorld"), _L("Publish to MakerWorld"),
            [this](wxCommandEvent &) {
                CallAfter([this] {
                    wxGetApp().open_publish_page_dialog();

                    if (!wxGetApp().getAgent()) {
                        BOOST_LOG_TRIVIAL(info) << "publish: no agent";
                        return;
                    }

                    // record
                    json          j;
                    NetworkAgent *agent = GUI::wxGetApp().getAgent();
                    if (agent) agent->track_event("enter_model_mall", j.dump());
                });
            },
            "", nullptr,
            [this](){ return wxGetApp().has_model_mall(); }, this);

        append_menu_item(
            fileMenu, wxID_ANY, _L("Batch Preset Management"), wxString::Format(_L("Batch Preset Management")),
            [this](wxCommandEvent &) {
                UserPresetsDialog dlg(this);
                dlg.ShowModal();
            },
            "", nullptr);

        fileMenu->AppendSeparator();

#ifndef __APPLE__
        append_menu_item(fileMenu, wxID_EXIT, _L("Quit"), wxString::Format(_L("Quit")),
            [this](wxCommandEvent&) { Close(false); }, "menu_exit", nullptr);
#else
        append_menu_item(fileMenu, wxID_EXIT, _L("Quit"), wxString::Format(_L("Quit")),
            [this](wxCommandEvent&) { Close(false); }, "", nullptr);
#endif
    }

    // Edit menu
    wxMenu* editMenu = nullptr;
    if (m_plater != nullptr)
    {
        editMenu = new wxMenu();
    #ifdef __APPLE__
        // Backspace sign
        wxString hotkey_delete = "\u232b";
    #else
        wxString hotkey_delete = "Del";
    #endif

    auto handle_key_event = [](wxKeyEvent& evt) {
        if (wxGetApp().imgui()->update_key_data(evt)) {
            wxGetApp().plater()->get_current_canvas3D()->render();
            return true;
        }
        return false;
    };
#ifndef __APPLE__
        // BBS undo
        append_menu_item(editMenu, wxID_ANY, _L("Undo") + "\t" + ctrl + "Z",
            _L("Undo"), [this](wxCommandEvent&) { m_plater->undo(); },
            "menu_undo", nullptr, [this](){return m_plater->can_undo(); }, this);
        // BBS redo
        append_menu_item(editMenu, wxID_ANY, _L("Redo") + "\t" + ctrl + "Y",
            _L("Redo"), [this](wxCommandEvent&) { m_plater->redo(); },
            "menu_redo", nullptr, [this](){return m_plater->can_redo(); }, this);
        editMenu->AppendSeparator();
        // BBS Cut TODO
        append_menu_item(editMenu, wxID_ANY, _L("Cut") + "\t" + ctrl + "X",
            _L("Cut selection to clipboard"), [this](wxCommandEvent&) {m_plater->cut_selection_to_clipboard(); },
            "menu_cut", nullptr, [this]() {return m_plater->can_copy_to_clipboard(); }, this);
        // BBS Copy
        append_menu_item(editMenu, wxID_ANY, _L("Copy") + "\t" + ctrl + "C",
            _L("Copy selection to clipboard"), [this](wxCommandEvent&) { m_plater->copy_selection_to_clipboard(); },
            "menu_copy", nullptr, [this](){return m_plater->can_copy_to_clipboard(); }, this);
        // BBS Paste
        append_menu_item(editMenu, wxID_ANY, _L("Paste") + "\t" + ctrl + "V",
            _L("Paste clipboard"), [this](wxCommandEvent&) { m_plater->paste_from_clipboard(); },
            "menu_paste", nullptr, [this](){return m_plater->can_paste_from_clipboard(); }, this);
        // BBS Delete selected
        append_menu_item(editMenu, wxID_ANY, _L("Delete selected") + "\tDelete",
            _L("Deletes the current selection"),[this](wxCommandEvent&) { m_plater->remove_selected(); },
            "menu_remove", nullptr, [this](){return can_delete(); }, this);
        //BBS: delete all
        append_menu_item(editMenu, wxID_ANY, _L("Delete all") + "\t" + ctrl + "Shift+" + "D",
            _L("Deletes all objects"),[this](wxCommandEvent&) { m_plater->delete_all_objects_from_model(); },
            "menu_remove", nullptr, [this](){return can_delete_all(); }, this);
        editMenu->AppendSeparator();
        // BBS Clone Selected
        append_menu_item(editMenu, wxID_ANY, _L("Clone selected") /*+ "\tCtrl+M"*/,
            _L("Clone copies of selections"),[this](wxCommandEvent&) {
                m_plater->clone_selection();
            },
            "menu_remove", nullptr, [this](){return can_clone(); }, this);
        editMenu->AppendSeparator();
#else
        // BBS undo
        append_menu_item(editMenu, wxID_ANY, _L("Undo") + "\t" + ctrl + "Z",
            _L("Undo"), [this, handle_key_event](wxCommandEvent&) {
                wxKeyEvent e;
                e.SetEventType(wxEVT_KEY_DOWN);
                e.SetControlDown(true);
                e.m_keyCode = 'Z';
                if (handle_key_event(e)) {
                    return;
                }
                m_plater->undo(); },
            "", nullptr, [this](){return m_plater->can_undo(); }, this);
        // BBS redo
        append_menu_item(editMenu, wxID_ANY, _L("Redo") + "\t" + ctrl + "Y",
            _L("Redo"), [this, handle_key_event](wxCommandEvent&) {
                wxKeyEvent e;
                e.SetEventType(wxEVT_KEY_DOWN);
                e.SetControlDown(true);
                e.m_keyCode = 'Y';
                if (handle_key_event(e)) {
                    return;
                }
                m_plater->redo(); },
            "", nullptr, [this](){return m_plater->can_redo(); }, this);
        editMenu->AppendSeparator();
        // BBS Cut TODO
        append_menu_item(editMenu, wxID_ANY, _L("Cut") + "\t" + ctrl + "X",
            _L("Cut selection to clipboard"), [this, handle_key_event](wxCommandEvent&) {
                wxKeyEvent e;
                e.SetEventType(wxEVT_KEY_DOWN);
                e.SetControlDown(true);
                e.m_keyCode = 'X';
                if (handle_key_event(e)) {
                    return;
                }
                m_plater->cut_selection_to_clipboard(); },
            "", nullptr, [this]() {return m_plater->can_copy_to_clipboard(); }, this);
        // BBS Copy
        append_menu_item(editMenu, wxID_ANY, _L("Copy") + "\t" + ctrl + "C",
            _L("Copy selection to clipboard"), [this, handle_key_event](wxCommandEvent&) {
                wxKeyEvent e;
                e.SetEventType(wxEVT_KEY_DOWN);
                e.SetControlDown(true);
                e.m_keyCode = 'C';
                if (handle_key_event(e)) {
                    return;
                }
                m_plater->copy_selection_to_clipboard(); },
            "", nullptr, [this](){return m_plater->can_copy_to_clipboard(); }, this);
        // BBS Paste
        append_menu_item(editMenu, wxID_ANY, _L("Paste") + "\t" + ctrl + "V",
            _L("Paste clipboard"), [this, handle_key_event](wxCommandEvent&) {
                wxKeyEvent e;
                e.SetEventType(wxEVT_KEY_DOWN);
                e.SetControlDown(true);
                e.m_keyCode = 'V';
                if (handle_key_event(e)) {
                    return;
                }
                m_plater->paste_from_clipboard(); },
            "", nullptr, [this](){return m_plater->can_paste_from_clipboard(); }, this);
#if 0
        // BBS Delete selected
        append_menu_item(editMenu, wxID_ANY, _L("Delete selected") + "\tBackSpace",
            _L("Deletes the current selection"),[this](wxCommandEvent&) {
                m_plater->remove_selected();
            },
            "", nullptr, [this](){return can_delete(); }, this);
#endif
        //BBS: delete all
        append_menu_item(editMenu, wxID_ANY, _L("Delete all") + "\t" + ctrl + "Shift+" + "D",
            _L("Deletes all objects"),[this, handle_key_event](wxCommandEvent&) {
                wxKeyEvent e;
                e.SetEventType(wxEVT_KEY_DOWN);
                e.SetShiftDown(true);
                e.SetControlDown(true);
                e.m_keyCode = 'D';
                if (handle_key_event(e)) {
                    return;
                }
                m_plater->delete_all_objects_from_model(); },
            "", nullptr, [this](){return can_delete_all(); }, this);
        editMenu->AppendSeparator();
        // BBS Clone Selected
        append_menu_item(editMenu, wxID_ANY, _L("Clone selected") + "\t" + ctrl + "K",
            _L("Clone copies of selections"),[this, handle_key_event](wxCommandEvent&) {
                wxKeyEvent e;
                e.SetEventType(wxEVT_KEY_DOWN);
                e.SetControlDown(true);
                e.m_keyCode = 'M';
                if (handle_key_event(e)) {
                    return;
                }
                m_plater->clone_selection();
            },
            "", nullptr, [this](){return can_clone(); }, this);
        editMenu->AppendSeparator();
#endif

        // BBS Select All
        append_menu_item(editMenu, wxID_ANY, _L("Select all") + "\t" + ctrl + "A",
            _L("Selects all objects"), [this, handle_key_event](wxCommandEvent&) {
                wxKeyEvent e;
                e.SetEventType(wxEVT_KEY_DOWN);
                e.SetControlDown(true);
                e.m_keyCode = 'A';
                if (handle_key_event(e)) {
                    return;
                }
                m_plater->select_all(); },
            "", nullptr, [this](){return can_select(); }, this);
        // BBS Deslect All
        wxMenuItem *deselect_item = append_menu_item(editMenu, wxID_ANY, _L("Deselect all") + "\tEsc",
            _L("Deselects all objects"), [this, handle_key_event](wxCommandEvent&) {
                wxKeyEvent e;
                e.SetEventType(wxEVT_KEY_DOWN);
                e.m_keyCode = WXK_ESCAPE;
                if (handle_key_event(e)) {
                    return;
                }
                m_plater->deselect_all(); },
            "", nullptr, [this](){return can_deselect(); }, this);
#ifdef __WXOSX__
        // "\tEsc" is a Cocoa key equivalent and runs before the GL view, so it
        // deselects every object instead of letting Measure cancel one feature.
        this->Bind(wxEVT_UPDATE_UI, [this, deselect_item](wxUpdateUIEvent &evt) {
            const bool on_editor = m_tabpanel && m_tabpanel->GetSelection() == TabPosition::tp3DEditor;
            GLCanvas3D *canvas = m_plater ? m_plater->get_view3D_canvas3D() : nullptr;
            const GLGizmosManager::EType type = canvas ? canvas->get_gizmos_manager().get_current_type()
                                                       : GLGizmosManager::Undefined;
            const bool measuring = on_editor && (type == GLGizmosManager::Measure || type == GLGizmosManager::Assembly);
            const wxString label = measuring ? _L("Deselect all") : _L("Deselect all") + "\tEsc";
            if (deselect_item->GetItemLabel() != label)
                deselect_item->SetItemLabel(label);
            evt.Skip();
        }, deselect_item->GetId());
#endif
        //editMenu->AppendSeparator();
        //append_menu_check_item(editMenu, wxID_ANY, _L("Show Model Mesh(TODO)"),
        //    _L("Display triangles of models"), [this](wxCommandEvent& evt) {
        //        wxGetApp().app_config->set_bool("show_model_mesh", evt.GetInt() == 1);
        //    }, nullptr, [this]() {return can_select(); }, [this]() { return wxGetApp().app_config->get("show_model_mesh").compare("true") == 0; }, this);
        //append_menu_check_item(editMenu, wxID_ANY, _L("Show Model Shadow(TODO)"), _L("Display shadow of objects"),
        //    [this](wxCommandEvent& evt) {
        //        wxGetApp().app_config->set_bool("show_model_shadow", evt.GetInt() == 1);
        //    }, nullptr, [this]() {return can_select(); }, [this]() { return wxGetApp().app_config->get("show_model_shadow").compare("true") == 0; }, this);
        //editMenu->AppendSeparator();
        //append_menu_check_item(editMenu, wxID_ANY, _L("Show Printable Box(TODO)"), _L("Display printable box"),
        //    [this](wxCommandEvent& evt) {
        //        wxGetApp().app_config->set_bool("show_printable_box", evt.GetInt() == 1);
        //    }, nullptr, [this]() {return can_select(); }, [this]() { return wxGetApp().app_config->get("show_printable_box").compare("true") == 0; }, this);
    }

    // BBS

    // Object-specific commands are also surfaced as their own top-level menu in
    // the Material title bar.  Keep the established Plater actions and update-UI
    // predicates so keyboard shortcuts and selection state behave exactly as in
    // the existing Edit menu.
    wxMenu* objectsMenu = nullptr;
    if (m_plater != nullptr) {
        objectsMenu = new wxMenu();
        append_menu_item(objectsMenu, wxID_ANY, _L("Add model") + dots, _L("Load a model"),
            [this](wxCommandEvent&) { m_plater->add_file(); }, "menu_import", nullptr,
            [this]() { return can_add_models(); }, this);
        objectsMenu->AppendSeparator();
        append_menu_item(objectsMenu, wxID_ANY, _L("Clone selected"), _L("Clone copies of selections"),
            [this](wxCommandEvent&) { m_plater->clone_selection(); }, "menu_copy", nullptr,
            [this]() { return can_clone(); }, this);
        append_menu_item(objectsMenu, wxID_ANY, _L("Delete selected"), _L("Deletes the current selection"),
            [this](wxCommandEvent&) { m_plater->remove_selected(); }, "menu_remove", nullptr,
            [this]() { return can_delete(); }, this);
        append_menu_item(objectsMenu, wxID_ANY, _L("Delete all"), _L("Deletes all objects"),
            [this](wxCommandEvent&) { m_plater->delete_all_objects_from_model(); }, "menu_remove", nullptr,
            [this]() { return can_delete_all(); }, this);
        objectsMenu->AppendSeparator();
        append_menu_item(objectsMenu, wxID_ANY, _L("Select all"), _L("Selects all objects"),
            [this](wxCommandEvent&) { m_plater->select_all(); }, "", nullptr,
            [this]() { return can_select(); }, this);
        append_menu_item(objectsMenu, wxID_ANY, _L("Deselect all"), _L("Deselects all objects"),
            [this](wxCommandEvent&) { m_plater->deselect_all(); }, "", nullptr,
            [this]() { return can_deselect(); }, this);
    }

    //publish menu

    /*if (m_plater) {
        publishMenu = new wxMenu();
        add_common_publish_menu_items(publishMenu, this);
        publishMenu->AppendSeparator();
    }*/

    // View menu
    wxMenu* viewMenu = nullptr;
    if (m_plater) {
        viewMenu = new wxMenu();
        add_common_view_menu_items(viewMenu, this, std::bind(&MainFrame::can_change_view, this));
        viewMenu->AppendSeparator();

        wxMenuItem *camera_fullscreen_item = append_menu_item(
            viewMenu, wxID_ANY, _L("Enter Camera Full Screen"), _L("Show the Device camera in full screen"),
            [this](wxCommandEvent &) { toggle_camera_fullscreen(); }, "", nullptr);
        Bind(wxEVT_UPDATE_UI, [this, camera_fullscreen_item](wxUpdateUIEvent &evt) {
            StatusPanel *status_panel = m_monitor ? m_monitor->get_status_panel() : nullptr;
            const bool active = status_panel && status_panel->is_camera_fullscreen();
            camera_fullscreen_item->SetItemLabel(active ? _L("Exit Camera Full Screen") : _L("Enter Camera Full Screen"));
            evt.Enable(can_toggle_camera_fullscreen());
        }, camera_fullscreen_item->GetId());
        viewMenu->AppendSeparator();

        //BBS perspective view
        wxWindowID camera_id_base = wxWindow::NewControlId(int(wxID_CAMERA_COUNT));
        auto perspective_item = append_menu_radio_item(viewMenu, wxID_CAMERA_PERSPECTIVE + camera_id_base, _L("Use Perspective View"), _L("Use Perspective View"),
            [this](wxCommandEvent&) {
                wxGetApp().app_config->set_bool("use_perspective_camera", true);
                wxGetApp().update_ui_from_settings();
            }, nullptr);
        //BBS orthogonal view
        auto orthogonal_item = append_menu_radio_item(viewMenu, wxID_CAMERA_ORTHOGONAL + camera_id_base, _L("Use Orthogonal View"), _L("Use Orthogonal View"),
            [this](wxCommandEvent&) {
                wxGetApp().app_config->set_bool("use_perspective_camera", false);
                wxGetApp().update_ui_from_settings();
            }, nullptr);
        if (wxGetApp().app_config->get("use_perspective_camera").compare("true") == 0)
            viewMenu->Check(wxID_CAMERA_PERSPECTIVE + camera_id_base, true);
        else
            viewMenu->Check(wxID_CAMERA_ORTHOGONAL + camera_id_base, true);
        viewMenu->AppendSeparator();
        append_menu_check_item(
            viewMenu, wxID_ANY, _L("Show 3D Navigator"), _L("Show 3D navigator in Prepare and Preview scene"),
            [this](wxCommandEvent &) {
                wxGetApp().toggle_show_3d_navigator();
                m_plater->get_current_canvas3D()->post_event(SimpleEvent(wxEVT_PAINT));
            },
            this, [this]() { return m_tabpanel->GetSelection() == TabPosition::tp3DEditor || m_tabpanel->GetSelection() == TabPosition::tpPreview; },
            [this]() { return wxGetApp().show_3d_navigator(); }, this);
        append_menu_item(
            viewMenu, wxID_ANY, _L("Reset Window Layout") + "\t" + ctrl + "W", _L("Reset to default window layout"),
            [this](wxCommandEvent &) { m_plater->reset_window_layout(); }, "", this,
            [this]() { return (m_tabpanel->GetSelection() == TabPosition::tp3DEditor || m_tabpanel->GetSelection() == TabPosition::tpPreview) && m_plater->is_sidebar_enabled(); },
            this);
        viewMenu->AppendSeparator();
        auto curr_plate_is_by_object = [this]() {
            PartPlate *plate = m_plater->get_partplate_list().get_curr_plate();
            return plate && plate->get_real_print_seq() == PrintSequence::ByObject;
        };
        wxMenuItem *labels_item = append_menu_check_item(viewMenu, wxID_ANY, _L("Show Labels by Layer") + "\t" + ctrl + "E", _L("Show Labels of printing by layer in 3D scene"),
            [this, curr_plate_is_by_object](wxCommandEvent &) {
                if (curr_plate_is_by_object())
                    m_plater->show_view3D_object_labels(!m_plater->are_view3D_object_labels_shown());
                else
                    m_plater->show_view3D_layer_labels(!m_plater->are_view3D_layer_labels_shown());
                m_plater->get_current_canvas3D()->post_event(SimpleEvent(wxEVT_PAINT));
            },
            this, [this]() { return m_plater->is_view3D_shown(); },
            [this, curr_plate_is_by_object]() {
                return curr_plate_is_by_object() ? m_plater->are_view3D_object_labels_shown() : m_plater->are_view3D_layer_labels_shown();
            },
            this);
        this->Bind(wxEVT_UPDATE_UI, [this, labels_item, curr_plate_is_by_object](wxUpdateUIEvent &evt) {
            if (curr_plate_is_by_object())
                labels_item->SetItemLabel(_L("Show Labels by Object") + "\t" + "Shift+" + "E");
            else
                labels_item->SetItemLabel(_L("Show Labels by Layer") + "\t" + ctrl + "E");
            evt.Enable(m_plater->is_view3D_shown());
            evt.Check(curr_plate_is_by_object() ? m_plater->are_view3D_object_labels_shown() : m_plater->are_view3D_layer_labels_shown());
        }, labels_item->GetId());

        append_menu_check_item(viewMenu, wxID_ANY, _L("Show &Overhang") + "\t" + ctrl + "L", _L("Show object overhang highlight in 3D scene"),
            [this](wxCommandEvent &) {
                m_plater->show_view3D_overhang(!m_plater->is_view3D_overhang_shown());
                m_plater->get_current_canvas3D()->post_event(SimpleEvent(wxEVT_PAINT));
            },
            this, [this]() { return m_plater->is_view3D_shown(); }, [this]() { return m_plater->is_view3D_overhang_shown(); }, this);
        // Snap to grid: dragged objects land with their centre on the grid (step on an object's menu).
        append_menu_check_item(viewMenu, wxID_ANY, _L("Snap to grid"),
            _L("Dragging an object puts its centre on the grid. Hold Alt while dragging to move freely"),
            [](wxCommandEvent &) {
                const bool on = SnapGrid::on_from(wxGetApp().app_config->get(SnapGrid::kOnKey));
                wxGetApp().app_config->set(SnapGrid::kOnKey, on ? "0" : "1");
            },
            this, [this]() { return m_plater->is_view3D_shown(); },
            []() { return SnapGrid::on_from(wxGetApp().app_config->get(SnapGrid::kOnKey)); }, this);
        viewMenu->AppendSeparator();
        append_menu_item(
            viewMenu, wxID_ANY, _L("Set 3DConnexion"), _L("Set 3DConnexion mouse"),
            [this](wxCommandEvent &) {
#ifdef _WIN32
                if (wxGetApp().app_config->get("use_legacy_3DConnexion") == "true") {
#endif //_WIN32
                    Mouse3DController &controller = wxGetApp().plater()->get_mouse3d_controller();
                    controller.show_settings_dialog(!controller.is_settings_dialog_shown());
#ifdef _WIN32
                }
#endif //_WIN32
            },  "", nullptr, [this]() {
                Mouse3DController &controller = wxGetApp().plater()->get_mouse3d_controller();
                auto               tab_index  = (MainFrame::TabPosition) dynamic_cast<Notebook *>(wxGetApp().tab_panel())->GetSelection();
                auto is_3d_view = tab_index == MainFrame::TabPosition::tp3DEditor || tab_index == MainFrame::TabPosition::tpPreview;
                return is_3d_view && controller.connected();
            },
            this);
        /*viewMenu->AppendSeparator();
        append_menu_check_item(viewMenu, wxID_ANY, _L("Show &Wireframe") + "\tCtrl+Shift+Enter", _L("Show wireframes in 3D scene"),
            [this](wxCommandEvent&) { m_plater->toggle_show_wireframe(); m_plater->get_current_canvas3D()->post_event(SimpleEvent(wxEVT_PAINT)); }, this,
            [this]() { return m_plater->is_wireframe_enabled(); }, [this]() { return m_plater->is_show_wireframe(); }, this);*/

        //viewMenu->AppendSeparator();
        ////BBS orthogonal view
        //append_menu_check_item(viewMenu, wxID_ANY, _L("Show Edges(TODO)"), _L("Show Edges"),
        //    [this](wxCommandEvent& evt) {
        //        wxGetApp().app_config->set("show_build_edges", evt.GetInt() == 1 ? "true" : "false");
        //    }, nullptr, [this]() {return can_select(); }, [this]() {
        //        std::string show_build_edges = wxGetApp().app_config->get("show_build_edges");
        //        return show_build_edges.compare("true") == 0;
        //    }, this);
    }

    //TODO remove
    //auto config_wizard_name = _(ConfigWizard::name(true) + "(Debug)");
    //const auto config_wizard_tooltip = from_u8((boost::format(_utf8(L("Run %s"))) % config_wizard_name).str());
    //auto config_item = new wxMenuItem(m_topbar->GetTopMenu(), ConfigMenuWizard + config_id_base, config_wizard_name, config_wizard_tooltip);
#ifdef __APPLE__
    wxWindowID bambu_studio_id_base = wxWindow::NewControlId(int(2));
    wxMenu* parent_menu = m_menubar->OSXGetAppleMenu();
    //auto preference_item = new wxMenuItem(parent_menu, BambuStudioMenuPreferences + bambu_studio_id_base, _L("Preferences") + "\tCtrl+,", "");

        // The apple menu is built by wxWidgets (wxMenuBar::CreateAppleMenu), 
        // so each msgid here must match wx's own literal string. wx looks up 
        // "Hide %s" and formats the app name into it at runtime, so the rendered 
        // "Hide BambuStudio" would never be looked up.
        std::string app_items[] = {
            L("Services"),
            L("Hide %s"),
            L("Hide Others"),
            L("Show All"),
            L("Quit BambuStudio")
        };
#endif
    //auto printer_item = new wxMenuItem(parent_menu, ConfigMenuPrinter + config_id_base, _L("Printer"), "");
    //auto language_item = new wxMenuItem(parent_menu, ConfigMenuLanguage + config_id_base, _L("Switch Language"), "");
//    parent_menu->Bind(wxEVT_MENU, [this, config_id_base](wxEvent& event) {
//        switch (event.GetId() - config_id_base) {
//        //case ConfigMenuLanguage:
//        //{
//        //    /* Before change application language, let's check unsaved changes on 3D-Scene
//        //     * and draw user's attention to the application restarting after a language change
//        //     */
//        //    {
//        //        // the dialog needs to be destroyed before the call to switch_language()
//        //        // or sometimes the application crashes into wxDialogBase() destructor
//        //        // so we put it into an inner scope
//        //        wxString title = _L("Language selection");
//        //        wxMessageDialog dialog(nullptr,
//        //            _L("Switching the language requires application restart.\n") + "\n\n" +
//        //            _L("Do you want to continue?"),
//        //            title,
//        //            wxICON_QUESTION | wxOK | wxCANCEL);
//        //        if (dialog.ShowModal() == wxID_CANCEL)
//        //            return;
//        //    }
//
//        //    wxGetApp().switch_language();
//        //    break;
//        //}
//        //case ConfigMenuWizard:
//        //{
//        //    wxGetApp().run_wizard(ConfigWizard::RR_USER);
//        //    break;
//        //}
//        case ConfigMenuPrinter:
//        {
//            wxGetApp().params_dialog()->Popup();
//            wxGetApp().get_tab(Preset::TYPE_PRINTER)->restore_last_select_item();
//            break;
//        }
//        case ConfigMenuPreferences:
//        {
//            CallAfter([this] {
//                PreferencesDialog dlg(this);
//                dlg.ShowModal();
//#if ENABLE_GCODE_LINES_ID_IN_H_SLIDER
//                if (dlg.seq_top_layer_only_changed() || dlg.seq_seq_top_gcode_indices_changed())
//#else
//                if (dlg.seq_top_layer_only_changed())
//#endif // ENABLE_GCODE_LINES_ID_IN_H_SLIDER
//                    plater()->refresh_print();
//#if ENABLE_CUSTOMIZABLE_FILES_ASSOCIATION_ON_WIN
//#ifdef _WIN32
//                /*
//                if (wxGetApp().app_config()->get("associate_3mf") == "true")
//                    wxGetApp().associate_3mf_files();
//                if (wxGetApp().app_config()->get("associate_stl") == "true")
//                    wxGetApp().associate_stl_files();
//                /*if (wxGetApp().app_config()->get("associate_step") == "true")
//                    wxGetApp().associate_step_files();*/
//#endif // _WIN32
//#endif
//            });
//            break;
//        }
//        default:
//            break;
//        }
//    });

#ifdef __APPLE__
    wxString about_title = wxString::Format(_L("&About %s"), wxGetApp().app_display_name());
    //auto about_item = new wxMenuItem(parent_menu, BambuStudioMenuAbout + bambu_studio_id_base, about_title, "");
        //parent_menu->Bind(wxEVT_MENU, [this, bambu_studio_id_base](wxEvent& event) {
        //    switch (event.GetId() - bambu_studio_id_base) {
        //        case BambuStudioMenuAbout:
        //            Slic3r::GUI::about();
        //            break;
        //        case BambuStudioMenuPreferences:
        //            CallAfter([this] {
        //                PreferencesDialog dlg(this);
        //                dlg.ShowModal();
        //#if ENABLE_GCODE_LINES_ID_IN_H_SLIDER
        //                if (dlg.seq_top_layer_only_changed() || dlg.seq_seq_top_gcode_indices_changed())
        //#else
        //                if (dlg.seq_top_layer_only_changed())
        //#endif // ENABLE_GCODE_LINES_ID_IN_H_SLIDER
        //                    plater()->refresh_print();
        //            });
        //            break;
        //        default:
        //            break;
        //    }
        //});
    //parent_menu->Insert(0, about_item);
    append_menu_item(
        parent_menu, wxID_ANY, _L(about_title), "",
        [this](wxCommandEvent &) { Slic3r::GUI::about();},
        "", nullptr, []() { return true; }, this, 0);
    append_menu_item(
        parent_menu, wxID_ANY, _L("Preferences") + "\t" + ctrl + ",", "",
        [this](wxCommandEvent &) {
            PreferencesDialog dlg(this);
            dlg.ShowModal();
#if ENABLE_GCODE_LINES_ID_IN_H_SLIDER
            if (dlg.seq_top_layer_only_changed() || dlg.seq_seq_top_gcode_indices_changed())
#else
            if (dlg.seq_top_layer_only_changed())
#endif
                plater()->refresh_print();

            // Refresh recent list if time format changed
            if (dlg.use_12h_time_format_changed() && m_webview) {
                wxGetApp().CallAfter([this]() {
                    if (m_webview) {
                        m_webview->SendRecentList(-1);
                    }
                });
            }
        },
        "", nullptr, []() { return true; }, this, 1);
    //parent_menu->Insert(1, preference_item);
#endif
    // Help menu
    auto helpMenu = generate_help_menu();

#ifndef __APPLE__
    // Preferences remains an ordinary menu item; only the menu presentation
    // moved from the legacy catch-all dropdown to the top-level Edit control.
    if (editMenu) {
        editMenu->AppendSeparator();
        append_menu_item(
            editMenu, wxID_ANY, _L("Preferences") + "\t" + ctrl + "P", "",
            [this](wxCommandEvent &) {
                PreferencesDialog dlg(this);
                dlg.ShowModal();
#if ENABLE_GCODE_LINES_ID_IN_H_SLIDER
                if (dlg.seq_top_layer_only_changed() || dlg.seq_seq_top_gcode_indices_changed())
#else
                if (dlg.seq_top_layer_only_changed())
#endif
                    plater()->refresh_print();

                // Refresh recent list if time format changed.
                if (dlg.use_12h_time_format_changed() && m_webview) {
                    wxGetApp().CallAfter([this]() {
                        if (m_webview)
                            m_webview->SendRecentList(-1);
                    });
                }
            },
            "", nullptr, []() { return true; }, this);
    }

    m_topbar->SetTopMenus(fileMenu, editMenu, viewMenu, objectsMenu, helpMenu);
    m_topbar->SetToolsMenu(toolsMenu);

     // OrcaSlicer calibrations
    {
        append_menu_item(m_topbar->GetCalibMenu(), wxID_ANY, _L("Temperature"), _L("Temperature Calibration"),
            [this](wxCommandEvent&) {
                if (!m_temp_calib_dlg)
                    m_temp_calib_dlg = new Temp_Calibration_Dlg((wxWindow*)this, wxID_ANY, m_plater);
                m_temp_calib_dlg->ShowModal();
            }, "", nullptr,
            [this]() {return m_plater->is_view3D_shown();; }, this);
        auto flowrate_menu = new wxMenu();
        append_menu_item(
            flowrate_menu, wxID_ANY, _L("Coarse"), _L("Flow rate test - Coarse"),
            [this](wxCommandEvent&) { if (m_plater) m_plater->calib_flowrate(1); }, "", nullptr,
            [this]() {return m_plater->is_view3D_shown();; }, this);
        append_menu_item(flowrate_menu, wxID_ANY, _L("Fine"), _L("Flow rate test - Fine"),
            [this](wxCommandEvent&) { if (m_plater) m_plater->calib_flowrate(2); }, "", nullptr,
            [this]() {return m_plater->is_view3D_shown();; }, this);
        m_topbar->GetCalibMenu()->AppendSubMenu(flowrate_menu, _L("Flow rate"));
        append_menu_item(m_topbar->GetCalibMenu(), wxID_ANY, _L("Pressure advance"), _L("Pressure advance"),
            [this](wxCommandEvent&) {
                //if (!m_pa_calib_dlg)
                m_pa_calib_dlg = new PA_Calibration_Dlg((wxWindow*)this, wxID_ANY, m_plater);
                m_pa_calib_dlg->ShowModal();
            }, "", nullptr,
            [this]() {return m_plater->is_view3D_shown();; }, this);
        append_menu_item(m_topbar->GetCalibMenu(), wxID_ANY, _L("Retraction test"), _L("Retraction test"),
            [this](wxCommandEvent&) {
                if (!m_retraction_calib_dlg)
                    m_retraction_calib_dlg = new Retraction_Test_Dlg((wxWindow*)this, wxID_ANY, m_plater);
                m_retraction_calib_dlg->ShowModal();
            }, "", nullptr,
            [this]() {return m_plater->is_view3D_shown();; }, this);

        // Advance calibrations
        auto advance_menu = new wxMenu(); // sub menu
        {
            append_menu_item(
                advance_menu, wxID_ANY, _L("Max flowrate"), _L("Max flowrate"),
                [this](wxCommandEvent &) {
                    if (!m_vol_test_dlg) m_vol_test_dlg = new MaxVolumetricSpeed_Test_Dlg((wxWindow *) this, wxID_ANY, m_plater);
                    m_vol_test_dlg->ShowModal();
                },
                "", nullptr,
                [this]() {
                    return m_plater->is_view3D_shown();
                    ;
                },
                this);

            append_menu_item(
                advance_menu, wxID_ANY, _L("VFA"), _L("VFA"),
                [this](wxCommandEvent &) {
                    if (!m_vfa_test_dlg) m_vfa_test_dlg = new VFA_Test_Dlg((wxWindow *) this, wxID_ANY, m_plater);
                    m_vfa_test_dlg->ShowModal();
                },
                "", nullptr,
                [this]() {
                    return m_plater->is_view3D_shown();
                    ;
                },
                this);
            m_topbar->GetCalibMenu()->AppendSubMenu(advance_menu, _L("More..."));
        }

        // help
        append_menu_item(m_topbar->GetCalibMenu(), wxID_ANY, _L("Tutorial"), _L("Calibration help"),
            [this](wxCommandEvent&) {
                try {
                    json js;
                    js["cali_type"] = "third_cali_tutorial";
                    NetworkAgent *agent   = GUI::wxGetApp().getAgent();
                    if (agent) agent->track_event("third_cali", js.dump());
                } catch (...) {
                    BOOST_LOG_TRIVIAL(warning) << current_exception_message();
                }
                wxLaunchDefaultBrowser("https://wiki.bambulab.com/en/bambu-studio/Calibration", wxBROWSER_NEW_WINDOW);
            }, "", nullptr,
            [this]() {return m_plater->is_view3D_shown();; }, this);

    }
#else
    m_menubar->Append(fileMenu, wxString::Format("&%s", _L("File")));
    if (editMenu)
        m_menubar->Append(editMenu, wxString::Format("&%s", _L("Edit")));
    if (viewMenu)
        m_menubar->Append(viewMenu, wxString::Format("&%s", _L("View")));
    if (objectsMenu)
        m_menubar->Append(objectsMenu, wxString::Format("&%s", _L("Objects")));
    //if (publishMenu)
    //    m_menubar->Append(publishMenu, wxString::Format("&%s", _L("3D Models")));

        // SoftFever calibrations
    m_calib_menu = new wxMenu();

    // Temp
    append_menu_item(
        m_calib_menu, wxID_ANY, _L("Temperature"), _L("Temperature"),
        [this](wxCommandEvent &) {
            if (!m_temp_calib_dlg)
                m_temp_calib_dlg = new Temp_Calibration_Dlg((wxWindow *) this, wxID_ANY, m_plater);
            m_temp_calib_dlg->ShowModal();
        },
        "", nullptr,
        [this]() {
            return m_plater->is_view3D_shown();
            ;
        },
        this);

    // Flowrate
    auto flowrate_menu = new wxMenu();
    append_menu_item(
        flowrate_menu, wxID_ANY, _L("Coarse"), _L("Flow rate test - Coarse"),
        [this](wxCommandEvent &) {
            if (m_plater) m_plater->calib_flowrate(1);
        },
        "", nullptr,
        [this]() {
            return m_plater->is_view3D_shown();
            ;
        },
        this);
    append_menu_item(
        flowrate_menu, wxID_ANY, _L("Fine"), _L("Flow rate test - Fine"),
        [this](wxCommandEvent &) {
            if (m_plater) m_plater->calib_flowrate(2);
        },
        "", nullptr,
        [this]() {
            return m_plater->is_view3D_shown();
            ;
        },
        this);
    append_submenu(m_calib_menu, flowrate_menu, wxID_ANY, _L("Flow rate"), _L("Flow rate"), "", [this]() {
        return m_plater->is_view3D_shown();
        ;
    });

    // PA
    append_menu_item(
        m_calib_menu, wxID_ANY, _L("Pressure advance"), _L("Pressure advance"),
        [this](wxCommandEvent &) {
            m_pa_calib_dlg = new PA_Calibration_Dlg((wxWindow *) this, wxID_ANY, m_plater);
            m_pa_calib_dlg->ShowModal();
        },
        "", nullptr,
        [this]() {
            return m_plater->is_view3D_shown();
            ;
        },
        this);

    // Retraction
    append_menu_item(
        m_calib_menu, wxID_ANY, _L("Retraction test"), _L("Retraction test"),
        [this](wxCommandEvent &) {
            if (!m_retraction_calib_dlg) m_retraction_calib_dlg = new Retraction_Test_Dlg((wxWindow *) this, wxID_ANY, m_plater);
            m_retraction_calib_dlg->ShowModal();
        },
        "", nullptr,
        [this]() {
            return m_plater->is_view3D_shown();
            ;
        },
        this);

    // Advance calibrations
    auto advance_menu = new wxMenu();
    append_menu_item(
        advance_menu, wxID_ANY, _L("Max flowrate"), _L("Max flowrate"),
        [this](wxCommandEvent &) {
            if (!m_vol_test_dlg) m_vol_test_dlg = new MaxVolumetricSpeed_Test_Dlg((wxWindow *) this, wxID_ANY, m_plater);
            m_vol_test_dlg->ShowModal();
        },
        "", nullptr,
        [this]() {
            return m_plater->is_view3D_shown();
            ;
        },
        this);
    append_menu_item(
        advance_menu, wxID_ANY, _L("VFA"), _L("VFA"),
        [this](wxCommandEvent &) {
            if (!m_vfa_test_dlg) m_vfa_test_dlg = new VFA_Test_Dlg((wxWindow *) this, wxID_ANY, m_plater);
            m_vfa_test_dlg->ShowModal();
        },
        "", nullptr,
        [this]() {
            return m_plater->is_view3D_shown();
            ;
        },
        this);

    append_submenu(m_calib_menu, advance_menu, wxID_ANY, _L("More..."), _L("More calibrations"), "", [this]() {
        return m_plater->is_view3D_shown();
        ;
    });
    // help
    append_menu_item(
        m_calib_menu, wxID_ANY, _L("Tutorial"), _L("Calibration help"),
        [this](wxCommandEvent &) {
            try {
                json js;
                js["cali_type"] = "third_cali_tutorial";
                NetworkAgent *agent = GUI::wxGetApp().getAgent();
                if (agent) agent->track_event("third_cali", js.dump());
            } catch (...) {
                BOOST_LOG_TRIVIAL(warning) << current_exception_message();
            }
            wxLaunchDefaultBrowser("https://wiki.bambulab.com/en/bambu-studio/Calibration", wxBROWSER_NEW_WINDOW);
        }, "", nullptr,
        [this]() {
            return m_plater->is_view3D_shown();
            ;
        },
        this);

    m_menubar->Append(new wxMenu(), L("Window"));
    std::string window_items[] = {
        L("Minimize"),
        L("Zoom"),
        L("Tile Window to Left of Screen"),
        L("Tile Window to Right of Screen"),
        L("Replace Tiled Window"),
        L("Remove Window from Set"),
        L("Bring All to Front")
    };

    if (helpMenu)
        m_menubar->Append(helpMenu, wxString::Format("&%s", _L("Help")));
    SetMenuBar(m_menubar);

#endif

#ifdef _MSW_DARK_MODE
    if (wxGetApp().tabs_as_menu())
        m_menubar->EnableTop(6, false);
#endif

#ifdef __APPLE__
    // This fixes a bug on Mac OS where the quit command doesn't emit window close events
    // wx bug: https://trac.wxwidgets.org/ticket/18328
    wxMenu* apple_menu = m_menubar->OSXGetAppleMenu();
    if (apple_menu != nullptr) {
        apple_menu->Bind(wxEVT_MENU, [this](wxCommandEvent &) {
            Close();
        }, wxID_EXIT);
    }
#endif // __APPLE__
}

void MainFrame::set_max_recent_count(int max)
{
    max = max < 0 ? 0 : max > 999 ? 999 : max;
    size_t count = m_recent_projects.GetCount();
    m_recent_projects.SetMaxFiles(max);
    if (count != m_recent_projects.GetCount()) {
        count = m_recent_projects.GetCount();
        std::vector<std::string> recent_projects;
        for (size_t i = 0; i < count; ++i) {
            recent_projects.push_back(into_u8(m_recent_projects.GetHistoryFile(i)));
        }
        wxGetApp().app_config->set_recent_projects(recent_projects);
        wxGetApp().app_config->save();
        m_webview->SendRecentList(-1);
    }
}

void MainFrame::open_menubar_item(const wxString& menu_name,const wxString& item_name)
{
    if (m_menubar == nullptr)
        return;
    // Get menu object from menubar
    int     menu_index = m_menubar->FindMenu(menu_name);
    wxMenu* menu       = m_menubar->GetMenu(menu_index);
    if (menu == nullptr) {
        BOOST_LOG_TRIVIAL(error) << "Mainframe open_menubar_item function couldn't find menu: " << menu_name;
        return;
    }
    // Get item id from menu
    int     item_id   = menu->FindItem(item_name);
    if (item_id == wxNOT_FOUND)
    {
        // try adding three dots char
        item_id = menu->FindItem(item_name + dots);
    }
    if (item_id == wxNOT_FOUND)
    {
        BOOST_LOG_TRIVIAL(error) << "Mainframe open_menubar_item function couldn't find item: " << item_name;
        return;
    }
    // wxEVT_MENU will trigger item
    wxPostEvent((wxEvtHandler*)menu, wxCommandEvent(wxEVT_MENU, item_id));
}

void MainFrame::init_menubar_as_gcodeviewer()
{
    //BBS do not show gcode viewer mebu
#if 0
    wxMenu* fileMenu = new wxMenu;
    {
        append_menu_item(fileMenu, wxID_ANY, _L("&Open G-code") + dots + "\tCtrl+O", _L("Open a G-code file"),
            [this](wxCommandEvent&) { if (m_plater != nullptr) m_plater->load_gcode(); }, "open", nullptr,
            [this]() {return m_plater != nullptr; }, this);
#ifdef __APPLE__
        append_menu_item(fileMenu, wxID_ANY, _L("Re&load from Disk") + dots + "\tCtrl+Shift+R",
            _L("Reload the plater from disk"), [this](wxCommandEvent&) { m_plater->reload_gcode_from_disk(); },
            "", nullptr, [this]() { return !m_plater->get_last_loaded_gcode().empty(); }, this);
#else
        append_menu_item(fileMenu, wxID_ANY, _L("Re&load from Disk") + sep + "F5",
            _L("Reload the plater from disk"), [this](wxCommandEvent&) { m_plater->reload_gcode_from_disk(); },
            "", nullptr, [this]() { return !m_plater->get_last_loaded_gcode().empty(); }, this);
#endif // __APPLE__
        fileMenu->AppendSeparator();
        append_menu_item(fileMenu, wxID_ANY, _L("Export &Toolpaths as OBJ") + dots, _L("Export toolpaths as OBJ"),
            [this](wxCommandEvent&) { if (m_plater != nullptr) m_plater->export_toolpaths_to_obj(); }, "export_plater", nullptr,
            [this]() {return can_export_toolpaths(); }, this);
        append_menu_item(fileMenu, wxID_ANY, _L("Open &Studio") + dots, _L("Open Studio"),
            [](wxCommandEvent&) { start_new_slicer(); }, "", nullptr,
            []() {return true; }, this);
        fileMenu->AppendSeparator();
        append_menu_item(fileMenu, wxID_EXIT, _L("&Quit"), wxString::Format(_L("Quit %s"), wxGetApp().app_display_name()),
            [this](wxCommandEvent&) { Close(false); });
    }

    // View menu
    wxMenu* viewMenu = nullptr;
    if (m_plater != nullptr) {
        viewMenu = new wxMenu();
        add_common_view_menu_items(viewMenu, this, std::bind(&MainFrame::can_change_view, this));
    }

    // helpmenu
    auto helpMenu = generate_help_menu();

    m_menubar = new wxMenuBar();
    m_menubar->Append(fileMenu, _L("&File"));
    if (viewMenu != nullptr) m_menubar->Append(viewMenu, _L("&View"));
    // Add additional menus from C++
    wxGetApp().add_config_menu(m_menubar);
    m_menubar->Append(helpMenu, _L("&Help"));
    SetMenuBar(m_menubar);

#ifdef __APPLE__
    // This fixes a bug on Mac OS where the quit command doesn't emit window close events
    // wx bug: https://trac.wxwidgets.org/ticket/18328
    wxMenu* apple_menu = m_menubar->OSXGetAppleMenu();
    if (apple_menu != nullptr) {
        apple_menu->Bind(wxEVT_MENU, [this](wxCommandEvent&) {
            Close();
            }, wxID_EXIT);
    }
#endif // __APPLE__
#endif
}

void MainFrame::update_menubar()
{
    if (wxGetApp().is_gcode_viewer())
        return;

    const bool is_fff = plater()->printer_technology() == ptFFF;
}

void MainFrame::update_calibration_button_status()
{
    Preset &printer_preset = wxGetApp().preset_bundle->printers.get_edited_preset();
    bool isBBL = printer_preset.is_bbl_vendor_preset(wxGetApp().preset_bundle);
    bool is_multi_extruder = wxGetApp().preset_bundle->get_printer_extruder_count() > 1;
    // Show calibration Menu for BBL printers if Develop Mode is on.
    bool show_calibration = (!isBBL || wxGetApp().app_config->get("developer_mode") == "true");
    wxGetApp().mainframe->show_calibration_button(show_calibration, isBBL);
}

void MainFrame::reslice_now()
{
    if (m_plater)
        m_plater->reslice();
}

struct ConfigsOverwriteConfirmDialog : MessageDialog
{
    ConfigsOverwriteConfirmDialog(wxWindow *parent, wxString name, bool exported)
        : MessageDialog(parent,
                        wxString::Format(exported ? _L("A file exists with the same name: %s, do you want to override it.") :
                                                  _L("A config exists with the same name: %s, do you want to override it."),
                                         name),
                        (exported ? _L("Overwrite file") : _L("Overwrite config")),
                        wxYES_NO | wxNO_DEFAULT)
    {
        add_button(wxID_YESTOALL, false, _L("Yes to All"));
        add_button(wxID_NOTOALL, false, _L("No to All"));
    }
};

void MainFrame::export_config()
{
    ExportConfigsDialog export_configs_dlg(nullptr);
    export_configs_dlg.ShowModal();
    return;

    // Generate a cummulative configuration for the selected print, filaments and printer.
    wxDirDialog dlg(this, _L("Choose a directory"),
        from_u8(!m_last_config.IsEmpty() ? get_dir_name(m_last_config) : wxGetApp().app_config->get_last_dir()), wxDD_DEFAULT_STYLE | wxDD_DIR_MUST_EXIST);
    wxString path;
    if (dlg.ShowModal() == wxID_OK)
        path = dlg.GetPath();
    if (!path.IsEmpty()) {
        // Export the config bundle.
        wxGetApp().app_config->update_config_dir(into_u8(path));
        try {
            auto files = wxGetApp().preset_bundle->export_current_configs(into_u8(path), [this](std::string const & name) {
                    ConfigsOverwriteConfirmDialog dlg(this, from_u8(name), true);
                    int res = dlg.ShowModal();
                    int ids[]{wxID_NO, wxID_YES, wxID_NOTOALL, wxID_YESTOALL};
                    return std::find(ids, ids + 4, res) - ids;
            }, false);
            if (!files.empty())
                m_last_config = from_u8(files.back());
            MessageDialog dlg(this, wxString::Format(_L_PLURAL("There is %d config exported. (Only non-system configs)",
                "There are %d configs exported. (Only non-system configs)", files.size()), files.size()),
                              _L("Export result"), wxOK);
            dlg.ShowModal();
        } catch (const std::exception &ex) {
            show_error(this, ex.what());
        }
    }
}

// Load a config file containing a Print, Filament & Printer preset.
void MainFrame::load_config_file()
{
    //BBS do not load config file
 //   if (!wxGetApp().check_and_save_current_preset_changes(_L("Loading profile file"), "", false))
 //       return;
    wxFileDialog dlg(this, _L("Select profile to load:"),
        !m_last_config.IsEmpty() ? get_dir_name(m_last_config) : wxGetApp().app_config->get_last_dir(),
        "config.json", "Config files (*.json;*.zip;*.bbscfg;*.bbsflmt)|*.json;*.zip;*.bbscfg;*.bbsflmt", wxFD_OPEN | wxFD_MULTIPLE | wxFD_FILE_MUST_EXIST);
     wxArrayString files;
    if (dlg.ShowModal() != wxID_OK)
        return;
    dlg.GetPaths(files);
    std::vector<std::string> cfiles;
    for (auto file : files) {
        cfiles.push_back(into_u8(file));
        m_last_config = file;
    }
    bool update = false;
    wxGetApp().preset_bundle->import_presets(cfiles, [this](std::string const & name) {
            ConfigsOverwriteConfirmDialog dlg(this, from_u8(name), false);
            int           res = dlg.ShowModal();
            int           ids[]{wxID_NO, wxID_YES, wxID_NOTOALL, wxID_YESTOALL};
            return std::find(ids, ids + 4, res) - ids;
        },
        ForwardCompatibilitySubstitutionRule::Enable);
    if (!cfiles.empty()) {
        wxGetApp().app_config->update_config_dir(get_dir_name(cfiles.back()));
        wxGetApp().load_current_presets();
        BOOST_LOG_TRIVIAL(info) << "presets has been import,and size is" << cfiles.size();
        NetworkAgent* agent = wxGetApp().getAgent();
        if (agent) {
#if !BBL_RELEASE_TO_PUBLIC
            BOOST_LOG_TRIVIAL(info) << "user is: " << agent->get_user_id();
#endif
        }
    }
    wxGetApp().preset_bundle->update_compatible(PresetSelectCompatibleType::Always);
    update_side_preset_ui();
    MessageDialog dlg2(this, wxString::Format(_L_PLURAL("There is %d config imported. (Only non-system and compatible configs)",
        "There are %d configs imported. (Only non-system and compatible configs)", cfiles.size()), cfiles.size()),
                        _L("Import result"), wxOK);
    dlg2.ShowModal();
}

// Load a config file containing a Print, Filament & Printer preset from command line.
bool MainFrame::load_config_file(const std::string &path)
{
    try {
        ConfigSubstitutions config_substitutions = wxGetApp().preset_bundle->load_config_file(path, ForwardCompatibilitySubstitutionRule::Enable);
        if (!config_substitutions.empty())
            show_substitutions_info(config_substitutions, path);
    } catch (const std::exception &ex) {
        show_error(this, ex.what());
        return false;
    }
    wxGetApp().load_current_presets();
    return true;
}

//BBS: export current config bundle as BBL default reference
//void MainFrame::export_current_configbundle()
//{
    // BBS do not export profile
   // if (!wxGetApp().check_and_save_current_preset_changes(_L("Exporting current profile bundle"),
   //     _L("Some presets are modified and the unsaved changes will not be exported into profile bundle."), false, true))
   //     return;

   // // validate current configuration in case it's dirty
   // auto err = wxGetApp().preset_bundle->full_config().validate();
   // if (! err.empty()) {
   //     show_error(this, err);
   //     return;
   // }
   // // Ask user for a file name.
   // wxFileDialog dlg(this, _L("Save BBL Default bundle as:"),
   //     !m_last_config.IsEmpty() ? get_dir_name(m_last_config) : wxGetApp().app_config->get_last_dir(),
   //     "BBL_config_bundle.ini",
   //     file_wildcards(FT_INI), wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
   // wxString file;
   // if (dlg.ShowModal() == wxID_OK)
   //     file = dlg.GetPath();
   // if (!file.IsEmpty()) {
   //     // Export the config bundle.
   //     wxGetApp().app_config->update_config_dir(get_dir_name(file));
   //     try {
   //         wxGetApp().preset_bundle->export_current_configbundle(file.ToUTF8().data());
   //     } catch (const std::exception &ex) {
			//show_error(this, ex.what());
   //     }
   // }
//}

//BBS: export all the system preset configs to seperate files
/*void MainFrame::export_system_configs()
{
    // Ask user for a file name.
    wxDirDialog dlg(this, _L("choose a directory"),
        !m_last_config.IsEmpty() ? get_dir_name(m_last_config) : wxGetApp().app_config->get_last_dir(), wxDD_DEFAULT_STYLE | wxDD_DIR_MUST_EXIST);
    wxString path;
    if (dlg.ShowModal() == wxID_OK)
        path = dlg.GetPath();
    if (!path.IsEmpty()) {
        // Export the config bundle.
        wxGetApp().app_config->update_config_dir(path.ToStdString());
        try {
            wxGetApp().preset_bundle->export_system_configs(path.ToUTF8().data());
        } catch (const std::exception &ex) {
            show_error(this, ex.what());
        }
    }
}*/

//void MainFrame::export_configbundle(bool export_physical_printers /*= false*/)
//{
////    ; //BBS do not export config bundle
//}

// Loading a config bundle with an external file name used to be used
// to auto - install a config bundle on a fresh user account,
// but that behavior was not documented and likely buggy.
//void MainFrame::load_configbundle(wxString file/* = wxEmptyString, const bool reset_user_profile*/)
//{
//    ; //BBS do not import config bundle
//}

// Load a provied DynamicConfig into the Print / Filament / Printer tabs, thus modifying the active preset.
// Also update the plater with the new presets.
void MainFrame::load_config(const DynamicPrintConfig& config)
{
	PrinterTechnology printer_technology = wxGetApp().preset_bundle->printers.get_edited_preset().printer_technology();
	const auto       *opt_printer_technology = config.option<ConfigOptionEnum<PrinterTechnology>>("printer_technology");
	if (opt_printer_technology != nullptr && opt_printer_technology->value != printer_technology) {
		printer_technology = opt_printer_technology->value;
		this->plater()->set_printer_technology(printer_technology);
	}
#if 0
	for (auto tab : wxGetApp().tabs_list)
		if (tab->supports_printer_technology(printer_technology)) {
			if (tab->type() == Slic3r::Preset::TYPE_PRINTER)
				static_cast<TabPrinter*>(tab)->update_pages();
			tab->load_config(config);
		}
    if (m_plater)
        m_plater->on_config_change(config);
#else
	// Load the currently selected preset into the GUI, update the preset selection box.
    //FIXME this is not quite safe for multi-extruder printers,
    // as the number of extruders is not adjusted for the vector values.
    // (see PresetBundle::update_multi_material_filament_presets())
    // Better to call PresetBundle::load_config() instead?
    for (auto tab : wxGetApp().tabs_list)
        if (tab->supports_printer_technology(printer_technology)) {
            // Only apply keys, which are present in the tab's config. Ignore the other keys.
			for (const std::string &opt_key : tab->get_config()->diff(config))
				// Ignore print_settings_id, printer_settings_id, filament_settings_id etc.
				if (! boost::algorithm::ends_with(opt_key, "_settings_id"))
					tab->get_config()->option(opt_key)->set(config.option(opt_key));
        }

    wxGetApp().load_current_presets();
#endif
}

//BBS: GUI refactor
void MainFrame::select_tab(wxPanel* panel)
{
    if (!panel)
        return;
    if (panel == m_param_panel) {
        panel = m_plater;
    } else if (dynamic_cast<ParamsPanel*>(panel)) {
        wxGetApp().params_dialog()->Popup();
        return;
    }
    int page_idx = m_tabpanel->FindPage(panel);
    if (page_idx == tp3DEditor && m_tabpanel->GetSelection() == tpPreview)
        return;
    //BBS GUI refactor: remove unused layout new/dlg
    /*if (page_idx != wxNOT_FOUND && m_layout == ESettingsLayout::Dlg)
        page_idx++;*/
    select_tab(size_t(page_idx));
}

wxPanel* MainFrame::open_service(const std::string& id, const wxString& title,
    const std::function<wxPanel*(wxWindow*)>& create)
{
    if (!m_tabpanel) return nullptr;
    if (!m_service_workspace) {
        m_service_workspace = new FeatureServices::ServiceWorkspace(m_tabpanel);
        m_tabpanel->AddPage(m_service_workspace, _L("Local tools"), "", "", false);
        // The Local tools page is the tab's first page, whichever tool opened the tab.
        if (id != "local-tools") {
            if (auto* hub = m_service_workspace->open("local-tools", _L("All tools"), [](wxWindow* parent) { return new LocalToolsHubPanel(parent); }))
                FeatureServices::SurfaceRegistry::instance().register_surface(hub, "services/local-tools");
        }
    }
    FeatureServices::SurfaceRegistry::instance().register_surface(m_service_workspace, "service-workspace");
    auto* result = m_service_workspace->open(id, title, create);
    if (result) {
        FeatureServices::SurfaceRegistry::instance().register_surface(result, "services/" + id);
        select_tab(m_service_workspace);
        StatusHubService::instance().checkpoint();
    }
    return result;
}

void MainFrame::open_every_feature()
{
    open_service("every-feature", _L("Every feature"), [](wxWindow* parent) { return new FeatureFinderPanel(parent); });
}

//BBS
void MainFrame::show_printer_selector(wxWindow *anchor)
{
    wxMenu menu;
    auto *manager = wxGetApp().getDeviceManager();
    if (manager && manager->get_agent() && m_monitor) {
        const auto *selected = manager->get_selected_machine();
        for (const auto &[id, machine] : manager->get_my_machine_list()) {
            if (!machine) continue;
            wxString name = from_u8(machine->get_dev_name());
            name += " (" + from_u8(id) + ")";
            name.Replace("&", "&&");
            auto *item = menu.AppendCheckItem(wxID_ANY, name);
            item->Check(selected && selected->get_dev_id() == id);
            item->Enable(machine->is_online() || machine->is_connected());
            menu.Bind(wxEVT_MENU, [this, device_id = id](wxCommandEvent &) {
                // The menu runs a nested event loop. Resolve ownership and connectivity again.
                auto *manager = wxGetApp().getDeviceManager();
                auto *device = manager && manager->get_agent() ? manager->get_my_machine(device_id) : nullptr;
                if (!device || (!device->is_online() && !device->is_connected())) {
                    MessageDialog dialog(this, from_u8(device_id) + ": " + _L("Unavailable"), _L("Select Printer"), wxOK);
                    dialog.ShowModal();
                    return;
                }
                if (m_monitor) m_monitor->select_machine(device_id);
            }, item->GetId());
        }
    }
    if (menu.GetMenuItemCount() == 0)
        menu.Append(wxID_ANY, _L("No printers found"))->Enable(false);
    MD3::PopupMenuBelow(anchor, &menu, true);
}

void MainFrame::jump_to_monitor(std::string dev_id)
{
    if (!dev_id.empty()) {
        ((MonitorPanel*)m_monitor)->select_machine(dev_id);
    }
    m_tabpanel->SetSelection(tpMonitor);
}

void MainFrame::select_device(std::string dev_id)
{
    // Same path the Device page uses, but run now so the sidebar, Device page and
    // title bar chip all show the new printer when the pick returns.
    if (!dev_id.empty() && m_monitor)
        ((MonitorPanel*)m_monitor)->select_machine_now(dev_id);
}

void MainFrame::jump_to_multipage()
{
    m_tabpanel->SetSelection(tpMultiDevice);
    ((MultiMachinePage*)m_multi_machine)->jump_to_send_page();
}

// Readable name for a tab index, for perf tracing.
static const char *perf_tab_name(size_t tab)
{
    switch (tab) {
    case MainFrame::tpHome: return "Home";
    case MainFrame::tp3DEditor: return "3D Editor";
    case MainFrame::tpPreview: return "Preview";
    case MainFrame::tpMonitor: return "Device";
    case MainFrame::tpMultiDevice: return "Multi-device";
    case MainFrame::tpProject: return "Project";
    case MainFrame::tpCalibration: return "Calibration";
    case MainFrame::tpAuxiliary: return "Auxiliary";
    case MainFrame::toDebugTool: return "Debug Tool";
    case MainFrame::tpFilamentManager: return "Filament Manager";
    case MainFrame::tpWebDevice: return "Web Device";
    case size_t(-1): return "last selected";
    default: return "unknown";
    }
}

//BBS GUI refactor: remove unused layout new/dlg
void MainFrame::select_tab(size_t tab/* = size_t(-1)*/)
{
    //bool tabpanel_was_hidden = false;

    // Controls on page are created on active page of active tab now.
    // We should select/activate tab before its showing to avoid an UI-flickering
    auto select = [this, tab](bool was_hidden) {
        // when tab == -1, it means we should show the last selected tab
        //BBS GUI refactor: remove unused layout new/dlg
        //size_t new_selection = tab == (size_t)(-1) ? m_last_selected_tab : (m_layout == ESettingsLayout::Dlg && tab != 0) ? tab - 1 : tab;
        size_t new_selection = tab == (size_t)(-1) ? m_last_selected_tab : tab;

        if (m_tabpanel->GetSelection() != (int)new_selection) {
            m_tabpanel->SetSelection(new_selection);
#ifdef _WIN32
            // Callers often start blocking work right after switching (e.g. importing a
            // project behind a progress dialog that does not yield on Windows). Paint the
            // new page and tab bar now, otherwise the previous page's pixels stay on screen.
            ::RedrawWindow(GetHWND(), nullptr, nullptr, RDW_UPDATENOW | RDW_ALLCHILDREN);
#endif
        }
#ifdef _MSW_DARK_MODE
        /*if (wxGetApp().tabs_as_menu()) {
            if (Tab* cur_tab = dynamic_cast<Tab*>(m_tabpanel->GetPage(new_selection)))
                update_marker_for_tabs_menu((m_layout == ESettingsLayout::Old ? m_menubar : m_settings_dialog.menubar()), cur_tab->title(), m_layout == ESettingsLayout::Old);
            else if (tab == 0 && m_layout == ESettingsLayout::Old)
                m_plater->get_current_canvas3D()->render();
        }*/
#endif
        if (tab == MainFrame::tp3DEditor && m_layout == ESettingsLayout::Old)
            m_plater->canvas3D()->render();
        else if (was_hidden) {
            Tab* cur_tab = dynamic_cast<Tab*>(m_tabpanel->GetPage(new_selection));
            if (cur_tab)
                cur_tab->OnActivate();
        }
    };

    PERF_TRACE(std::string("Switching to ") + perf_tab_name(tab) + " tab");
    select(false);
}

void MainFrame::request_select_tab(TabPosition pos)
{
    wxCommandEvent* evt = new wxCommandEvent(EVT_SELECT_TAB);
    evt->SetInt(pos);
    wxQueueEvent(this, evt);
}

int MainFrame::get_calibration_curr_tab() {
    if (!m_calibration)
        return -1;
    // May run on the PrintJob worker. get_tabpanel() does not create widgets;
    // before the first Show there is no tabbook to query.
    auto* tabpanel = m_calibration->get_tabpanel();
    if (!tabpanel)
        return -1;
    return tabpanel->GetSelection();
}

// Set a camera direction, zoom to all objects.
void MainFrame::select_view(const std::string& direction)
{
     if (m_plater)
         m_plater->select_view(direction);
}

void MainFrame::view_zoom_to_fit() const
{
    if (GLCanvas3D *canvas = m_plater ? m_plater->canvas3D() : nullptr)
        canvas->zoom_to_fit();
}

// #ys_FIXME_to_delete
void MainFrame::on_presets_changed(SimpleEvent &event)
{
    auto *tab = dynamic_cast<Tab*>(event.GetEventObject());
    wxASSERT(tab != nullptr);
    if (tab == nullptr) {
        return;
    }

    // Update preset combo boxes(Print settings, Filament, Material, Printer) from their respective tabs.
    auto presets = tab->get_presets();
    if (m_plater != nullptr && presets != nullptr) {

        // FIXME: The preset type really should be a property of Tab instead
        Slic3r::Preset::Type preset_type = tab->type();
        if (preset_type == Slic3r::Preset::TYPE_INVALID) {
            wxASSERT(false);
            return;
        }

        m_plater->on_config_change(*tab->get_config());

        m_plater->sidebar().update_presets(preset_type);
    }
}

// #ys_FIXME_to_delete
void MainFrame::on_value_changed(wxCommandEvent& event)
{
    auto *tab = dynamic_cast<Tab*>(event.GetEventObject());
    wxASSERT(tab != nullptr);
    if (tab == nullptr)
        return;

    auto opt_key = event.GetString();
    if (m_plater) {
        m_plater->on_config_change(*tab->get_config()); // propagate config change events to the plater
        if (opt_key == "extruders_count") {
            auto value = event.GetInt();
            m_plater->on_filament_count_change(value);
        }
    }
}

void MainFrame::on_config_changed(DynamicPrintConfig* config) const
{
    if (m_plater)
        m_plater->on_config_change(*config); // propagate config change events to the plater
}

void MainFrame::set_print_button_to_default(PrintSelectType select_type)
{
    if (select_type == PrintSelectType::ePrintPlate) {
        m_print_btn->SetLabel(_L("Print plate"));
        m_print_select = ePrintPlate;
        if (m_print_enable)
            m_print_enable = get_enable_print_status();
        m_print_btn->Enable(m_print_enable);
        update_workflow_print_summary();
        this->Layout();
    } else if (select_type == PrintSelectType::eSendGcode) {
        m_print_btn->SetLabel(_L("Print"));
        m_print_select = eSendGcode;
        if (m_print_enable)
            m_print_enable = get_enable_print_status() && can_send_gcode();
        m_print_btn->Enable(m_print_enable);
        update_workflow_print_summary();
        this->Layout();
    } else {
        //unsupport
        return;
    }
}

void MainFrame::add_to_recent_projects(const wxString& filename)
{
    // Never record a path that would break out of its attribute when the home page renders the
    // recent-file list. Plater::load_project() rejects these too; this keeps any other caller safe.
    // The whole path is checked, not just the file name: the home page renders the full path.
    if (Plater::has_html_unsafe_path_characters(filename)) {
        BOOST_LOG_TRIVIAL(warning) << "skipped project with unsafe characters in its path";
        return;
    }

    if (wxFileExists(filename))
    {
        m_recent_projects.AddFileToHistory(filename);
        std::vector<std::string> recent_projects;
        size_t count = m_recent_projects.GetCount();
        for (size_t i = 0; i < count; ++i)
        {
            recent_projects.push_back(into_u8(m_recent_projects.GetHistoryFile(i)));
        }
        wxGetApp().app_config->set_recent_projects(recent_projects);
        wxGetApp().app_config->save();
        m_webview->SendRecentList(0);
    }
}

std::wstring MainFrame::FileHistory::GetThumbnailUrl(int index) const
{
    if (m_thumbnails[index].empty()) return L"";
    std::wstringstream wss;
    wss << L"data:image/png;base64,";
    wss << wxBase64Encode(m_thumbnails[index].data(), m_thumbnails[index].size());
    return wss.str();
}

void MainFrame::FileHistory::AddFileToHistory(const wxString &file)
{
    if (this->m_fileMaxFiles == 0)
        return;
    wxFileHistory::AddFileToHistory(file);
    if (m_load_called) {
        // The async scan has already run, so this entry has to be read here on the main thread.
        std::string thumbnail = bbs_3mf_get_thumbnail(into_u8(file).c_str());
        if (thumbnail.empty())
            BOOST_LOG_TRIVIAL(warning) << "no thumbnail in recent project " << PathSanitizer::sanitize(into_u8(file));
        m_thumbnails.push_front(std::move(thumbnail));
    } else {
        m_thumbnails.push_front("");
    }
}

void MainFrame::FileHistory::RemoveFileFromHistory(size_t i)
{
    if (i >= m_thumbnails.size()) // FIX zero max
        return;
    wxFileHistory::RemoveFileFromHistory(i);
    m_thumbnails.erase(m_thumbnails.begin() + i);
}

size_t MainFrame::FileHistory::FindFileInHistory(const wxString & file)
{
    return m_fileHistory.Index(file);
}

void MainFrame::FileHistory::LoadThumbnailsAsync()
{
    // Snapshot on the main thread. GetCount() / GetHistoryFile() read wxFileHistory's own array,
    // which AddFileToHistory / RemoveFileFromHistory may reshape at any time, so a worker holding
    // indices into it would read out of bounds.
    std::vector<wxString> files;
    files.reserve(GetCount());
    for (size_t i = 0; i < GetCount(); ++i)
        files.push_back(GetHistoryFile(i));

    // Set this up front: entries added while the scan is still running then take the synchronous
    // path in AddFileToHistory, instead of getting an empty thumbnail that nothing ever fills in.
    m_load_called = true;

    if (files.empty()) {
        BOOST_LOG_TRIVIAL(info) << "no recent project to load thumbnails for";
        return;
    }

    BOOST_LOG_TRIVIAL(info) << KV(log_key::file_count, files.size()) << "load recent project thumbnails start";

    auto state = m_state;
    std::thread([this, state, files = std::move(files)]() mutable {
        set_current_thread_name("recent_thumb");

        // Nothing may escape into a detached thread: an exception reaching this frame would be an
        // immediate std::terminate with no context. bbs_3mf_get_thumbnail() swallows its own
        // parse and allocation failures, but the conversions and allocations around it do not.
        try {
            // Touches nothing but its own stack, so there is no race against the main thread
            // reading m_thumbnails through GetThumbnailUrl() while this runs.
            auto                     start = std::chrono::steady_clock::now();
            std::vector<std::string> data(files.size());
            tbb::parallel_for(tbb::blocked_range<size_t>(0, files.size()), [&files, &data, &state](const tbb::blocked_range<size_t> &range) {
                for (size_t i = range.begin(); i < range.end(); ++i) {
                    // A single file can block for a long time when it lives in iCloud Drive and
                    // its contents have been evicted, so stop fetching the rest once the frame
                    // is on its way out.
                    if (state->cancelled) return;
                    std::string path = into_u8(files[i]);
                    data[i]          = bbs_3mf_get_thumbnail(path.c_str());
                    // bbs_3mf_get_thumbnail() logs why the parse failed, but not which file it was
                    // reading: it runs on several worker threads at once, so the two cannot be
                    // matched up by thread id afterwards. Name the file here instead.
                    if (data[i].empty())
                        BOOST_LOG_TRIVIAL(warning) << "no thumbnail in recent project " << PathSanitizer::sanitize(path);
                }
            });

            auto   ms     = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
            size_t loaded = std::count_if(data.begin(), data.end(), [](const std::string &one) { return !one.empty(); });
            if (state->cancelled)
                BOOST_LOG_TRIVIAL(info) << KV(log_key::file_count, files.size()) << KV(log_key::thumbnail_count, loaded)
                                        << "load recent project thumbnails cancelled after " << ms << " ms";
            else
                BOOST_LOG_TRIVIAL(info) << KV(log_key::file_count, files.size()) << KV(log_key::thumbnail_count, loaded)
                                        << "load recent project thumbnails finished in " << ms << " ms";

            // wxGetApp() dereferences wxApp::GetInstance(), which wxEntryCleanup() clears on the
            // way out, so the check and the post have to be atomic with respect to cancel(). The
            // lock is held only for the CallAfter, which just queues an event. ~FileHistory runs
            // from DeleteAllTLWs(), before the instance is cleared, so cancelled covers that on
            // its own; the second test only guards a teardown that skips the frame destructor.
            std::lock_guard<std::mutex> lock(state->mutex);
            if (state->cancelled || wxTheApp == nullptr) return;
            wxGetApp().CallAfter([this, state, files = std::move(files), data = std::move(data)]() {
                // Main thread, same thread that cancels, so a plain check is enough here.
                if (state->cancelled) return;
                ApplyThumbnails(files, data);
                if (wxGetApp().mainframe && wxGetApp().mainframe->m_webview) wxGetApp().mainframe->m_webview->SendRecentList(-1);
            });
        } catch (const std::exception &ex) {
            BOOST_LOG_TRIVIAL(error) << "LoadThumbnailsAsync failed: " << ex.what();
        } catch (...) {
            BOOST_LOG_TRIVIAL(error) << "LoadThumbnailsAsync failed";
        }
    }).detach();
}

void MainFrame::FileHistory::ApplyThumbnails(const std::vector<wxString> &files, const std::vector<std::string> &data)
{
    // Main thread. The history may have been added to or trimmed while the scan ran, which shifts
    // every index, so look each file up again by path. FindFileInHistory returns (size_t)wxNOT_FOUND
    // when the entry is gone, which the size check below rejects along with any stale index.
    size_t applied = 0;
    size_t dropped = 0;
    for (size_t i = 0; i < files.size(); ++i) {
        if (data[i].empty())
            continue;
        size_t idx = FindFileInHistory(files[i]);
        if (idx < m_thumbnails.size()) {
            m_thumbnails[idx] = data[i];
            ++applied;
        } else {
            ++dropped;
        }
    }
    BOOST_LOG_TRIVIAL(info) << KV(log_key::thumbnail_count, applied) << "applied recent project thumbnails";
    if (dropped > 0)
        BOOST_LOG_TRIVIAL(warning) << KV(log_key::thumbnail_count, dropped)
                                   << "dropped recent project thumbnails, the entries were removed while scanning";
}

inline void MainFrame::FileHistory::SetMaxFiles(int max)
{
    m_fileMaxFiles  = max;
    size_t numFiles = m_fileHistory.size();
    while (numFiles > m_fileMaxFiles)
        RemoveFileFromHistory(--numFiles);
}

void MainFrame::get_recent_projects(boost::property_tree::wptree &tree, int images)
{
    size_t sent       = 0;
    size_t with_image = 0;
    size_t missing    = 0;
    for (size_t i = 0; i < m_recent_projects.GetCount(); ++i) {
        boost::property_tree::wptree item;
        std::wstring proj = m_recent_projects.GetHistoryFile(i).ToStdWstring();
        std::wstring project_name = proj.substr(proj.find_last_of(L"/\\") + 1);
        // Entries persisted by an older build may still carry a path that breaks out of the
        // attribute it is rendered into, so filter on the way out as well as on the way in.
        // Both fields below reach the page, so the full path has to be clean, not just the name.
        if (Plater::has_html_unsafe_path_characters(wxString(proj)))
            continue;
        item.put(L"project_name", project_name);
        item.put(L"path", proj);
        boost::system::error_code ec;
        std::time_t t = boost::filesystem::last_write_time(proj, ec);
        if (!ec) {
            std::tm* local_tm = std::localtime(&t);
            if (local_tm != nullptr)
            {
                bool use_12h_format = wxGetApp().app_config->get_bool("use_12h_time_format");

                // Preserve the user's clock format while rendering an unambiguous date.
                std::wstringstream time_stream;
                time_stream << HumanDate::format(wxDateTime(t)).ToStdWstring() << L" "
                            << from_u8(Slic3r::format_time_hm(local_tm, use_12h_format));
                item.put(L"time", time_stream.str());

            }
            else
            {
                std::wstring time = HumanDate::date_time(wxDateTime(t), true).ToStdWstring();
                item.put(L"time", time);
            }
            if (i <= images) {
                auto thumbnail = m_recent_projects.GetThumbnailUrl(i);
                if (!thumbnail.empty()) {
                    item.put(L"image", thumbnail);
                    ++with_image;
                }
            }
        } else {
            item.put(L"time", _L("File is missing"));
            ++missing;
        }
        tree.push_back({L"", item});
        ++sent;
    }

    // The home page renders whatever this builds, so this line says what it had to work with.
    // images is the index up to which thumbnails are attached: -1 wraps around to SIZE_MAX in the
    // comparison above, which is how callers ask for every one of them.
    BOOST_LOG_TRIVIAL(info) << KV(log_key::file_count, sent) << KV(log_key::thumbnail_count, with_image)
                            << "send recent project list, images up to " << images << ", missing files " << missing;
}

void MainFrame::open_recent_project(size_t file_id, wxString const & filename)
{
    if (file_id == size_t(-1)) {
        file_id = m_recent_projects.FindFileInHistory(filename);
    }
    if (wxFileExists(filename)) {
        CallAfter([this, filename] {
            if (wxGetApp().can_load_project()) {
                // BBS: session file-tabs — open the recent project in a new tab.
                open_project_in_tab(filename);
            }
        });
    }
    else
    {
        MessageDialog msg(this, _L("The project is no longer available."), _L("Error"), wxOK | wxYES_DEFAULT);
        if (msg.ShowModal() == wxID_YES)
        {
            m_recent_projects.RemoveFileFromHistory(file_id);
            std::vector<std::string> recent_projects;
            size_t count = m_recent_projects.GetCount();
            for (size_t i = 0; i < count; ++i)
            {
                recent_projects.push_back(into_u8(m_recent_projects.GetHistoryFile(i)));
            }
            wxGetApp().app_config->set_recent_projects(recent_projects);
            wxGetApp().app_config->save();
            m_webview->SendRecentList(-1);
        }
    }
}

void MainFrame::remove_recent_project(size_t file_id, wxString const &filename)
{
    if (file_id == size_t(-1)) {
        if (filename.IsEmpty())
            while (m_recent_projects.GetCount() > 0)
                m_recent_projects.RemoveFileFromHistory(0);
        else
            file_id = m_recent_projects.FindFileInHistory(filename);
    }
    if (file_id != size_t(-1))
        m_recent_projects.RemoveFileFromHistory(file_id);
    std::vector<std::string> recent_projects;
    size_t count = m_recent_projects.GetCount();
    for (size_t i = 0; i < count; ++i)
    {
        recent_projects.push_back(into_u8(m_recent_projects.GetHistoryFile(i)));
    }
    wxGetApp().app_config->set_recent_projects(recent_projects);
    wxGetApp().app_config->save();
    m_webview->SendRecentList(-1);
}

void MainFrame::load_url(wxString url)
{
    BOOST_LOG_TRIVIAL(trace);
    auto evt = new wxCommandEvent(EVT_LOAD_URL, this->GetId());
    evt->SetString(url);
    wxQueueEvent(this, evt);
}

void MainFrame::load_printer_url(wxString url)
{
    BOOST_LOG_TRIVIAL(trace);
    auto evt = new wxCommandEvent(EVT_LOAD_PRINTER_URL, this->GetId());
    evt->SetString(url);
    wxQueueEvent(this, evt);
}

void MainFrame::load_printer_url()
{
    PresetBundle &preset_bundle = *wxGetApp().preset_bundle;
    if (preset_bundle.printers.get_edited_preset().is_bbl_vendor_preset(&preset_bundle))
        return;

    auto cfg = preset_bundle.printers.get_edited_preset().config;
    wxString url =
        cfg.opt_string("print_host_webui").empty() ? cfg.opt_string("print_host") : cfg.opt_string("print_host_webui");
    if (!url.empty()) {
        if (!url.Lower().starts_with("http"))
            url = wxString::Format("http://%s", url);

        load_printer_url(url);
    }
}

bool MainFrame::is_printer_view() const { return m_tabpanel->GetSelection() == TabPosition::tpMonitor; }


void MainFrame::refresh_plugin_tips()
{
    if (m_webview != nullptr)
        m_webview->ShowNetpluginTip();
}

void MainFrame::RunScript(wxString js)
{
    if (m_webview != nullptr)
        m_webview->RunScript(js);
}

void MainFrame::RunScriptLeft(wxString js)
{
    if (m_webview != nullptr)
        m_webview->RunScriptLeft(js);
}

void MainFrame::technology_changed()
{
    // Skip if DiffPresetDialog was never opened (lazy creation).
    if (m_diff_dialog)
        m_diff_dialog->update_presets();

    // update menu titles
    PrinterTechnology pt = plater()->printer_technology();
    if (int id = m_menubar->FindMenu(pt == ptFFF ? _omitL("Material Settings") : _L("Filament Settings")); id != wxNOT_FOUND)
        m_menubar->SetMenuLabel(id, pt == ptSLA ? _omitL("Material Settings") : _L("Filament Settings"));
}


//
// Called after the Preferences dialog is closed and the program settings are saved.
// Update the UI based on the current preferences.
void MainFrame::update_ui_from_settings()
{
    if (m_plater)
        m_plater->update_ui_from_settings();
    for (auto tab: wxGetApp().tabs_list)
        tab->update_ui_from_settings();
}


void MainFrame::show_sync_dialog()
{
    SimpleEvent* evt = new SimpleEvent(EVT_SYNC_CLOUD_PRESET);
    wxQueueEvent(this, evt);
}

#ifdef __APPLE__
void MainFrame::on_activate_app_show_sync_dialog(wxActivateEvent& evt)
{
    evt.Skip();
    if (!evt.GetActive())
        return;
    if (!m_sync_dialog_pending_activate)
        return;
    m_sync_dialog_pending_activate = false;
    wxGetApp().Unbind(wxEVT_ACTIVATE_APP, &MainFrame::on_activate_app_show_sync_dialog, this);
    show_sync_dialog();
}
#endif // __APPLE__

bool MainFrame::check_bbl_farm_client_installed()
{
#ifdef WIN32
    HKEY hKey;
    LONG result = RegOpenKeyEx(HKEY_LOCAL_MACHINE, TEXT("SOFTWARE\\Bambulab\\Bambu Farm Manager Client"), 0, KEY_READ, &hKey);
    LONG result_backup = RegOpenKeyEx(HKEY_LOCAL_MACHINE, TEXT("HKEY_CLASSES_ROOT\\bambu-farm-client\\shell\\open\\command"), 0, KEY_READ, &hKey);

    if (result == ERROR_SUCCESS || result_backup == ERROR_SUCCESS) {
        BOOST_LOG_TRIVIAL(info) << "Bambu Farm Manager Client found.";
        RegCloseKey(hKey);
        return true;
    } else {
        BOOST_LOG_TRIVIAL(info) << "Bambu Farm Manager Client Not found.";
        return false;
    }

#else
    return false;
#endif
}

bool MainFrame::check_bbl_farm_client_support_send_all()
{
#ifdef WIN32
    static const Semver min_version_for_send_all(3, 1, 0);

    wchar_t szVersion[64];
    DWORD   dwType = 0;
    DWORD   dwSize = sizeof(szVersion);
    LONG    result = RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Bambulab\\Bambu Farm Manager Client", L"Version",
                                  RRF_RT_REG_SZ, &dwType, szVersion, &dwSize);
    if (result != ERROR_SUCCESS) {
        BOOST_LOG_TRIVIAL(warning) << "Failed to read Bambu Farm Manager Client version from registry";
        return false;
    }

    boost::optional<Semver> version;
    try {
        version = Semver::parse(boost::nowide::narrow(szVersion));
    } catch (...) {
        BOOST_LOG_TRIVIAL(warning) << current_exception_message();
        return false;
    }
    if (!version) {
        BOOST_LOG_TRIVIAL(warning) << "Failed to parse Bambu Farm Manager Client version";
        return false;
    }

    bool supported = !(*version < min_version_for_send_all);
    BOOST_LOG_TRIVIAL(info) << "Bambu Farm Manager Client send all supported=" << (supported ? "true" : "false");
    return supported;
#else
    return false;
#endif
}

void MainFrame::update_side_preset_ui()
{
    // select last preset
    for (auto tab : wxGetApp().tabs_list) {
        tab->update_tab_ui();
    }

    //BBS: update the preset
    m_plater->sidebar().update_presets(Preset::TYPE_PRINTER);
    m_plater->sidebar().update_presets(Preset::TYPE_FILAMENT);


    //take off multi machine
    if(m_multi_machine){m_multi_machine->clear_page();}
}

void MainFrame::on_select_default_preset(SimpleEvent& evt)
{
#ifdef __APPLE__
    if (!wxGetApp().IsActive()) {
        if (!m_sync_dialog_pending_activate) {
            m_sync_dialog_pending_activate = true;
            wxGetApp().Bind(wxEVT_ACTIVATE_APP, &MainFrame::on_activate_app_show_sync_dialog, this);
        }
        return;
    }
#endif // __APPLE__

    // When the user has been logged out (e.g. a minor account not linked to a guardian was force
    // logged out right after login), don't prompt to sync cloud presets.
    if (!wxGetApp().is_user_login()) {
        BOOST_LOG_TRIVIAL(info) << "on_select_default_preset: skip cloud-sync prompt, user not logged in";
        return;
    }

    MessageDialog dialog(this,
                    _L("Do you want to synchronize your personal data from Bambu Cloud? \n"
                        "It contains the following information:\n"
                        "1. The Process presets\n"
                        "2. The Filament presets\n"
                        "3. The Printer presets"),
                    _L("Synchronization"),
                    wxCENTER |
                    wxYES_DEFAULT | wxYES_NO |
                    wxICON_INFORMATION);

    /* get setting list */
    NetworkAgent* agent = wxGetApp().getAgent();
    switch ( dialog.ShowModal() )
    {
        case wxID_YES: {
            wxGetApp().app_config->set_bool("sync_user_preset", true);
            wxGetApp().start_sync_user_preset(true);
            BOOST_LOG_TRIVIAL(info) << "sync_user_preset: true";
            break;
        }
        case wxID_NO:
            wxGetApp().app_config->set_bool("sync_user_preset", false);
            wxGetApp().stop_sync_user_preset();
            BOOST_LOG_TRIVIAL(info) << "sync_user_preset: false";
            break;
        default:
            break;
    }

    update_side_preset_ui();
}

std::string MainFrame::get_base_name(const wxString &full_name, const char *extension) const
{
    boost::filesystem::path filename = boost::filesystem::path(full_name.wx_str()).filename();
    if (extension != nullptr)
		filename = filename.replace_extension(extension);
    return filename.string();
}

std::string MainFrame::get_dir_name(const wxString &full_name) const
{
    return boost::filesystem::path(into_u8(full_name)).parent_path().string();
}


// ----------------------------------------------------------------------------
// SettingsDialog
// ----------------------------------------------------------------------------

SettingsDialog::SettingsDialog(MainFrame* mainframe)
:DPIDialog(NULL, wxID_ANY, wxString(SLIC3R_APP_NAME) + " - " + _L("Settings"), wxDefaultPosition, wxDefaultSize, wxDEFAULT_FRAME_STYLE, "settings_dialog"),
//: DPIDialog(mainframe, wxID_ANY, wxString(SLIC3R_APP_NAME) + " - " + _L("Settings"), wxDefaultPosition, wxDefaultSize,
//        wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxMINIMIZE_BOX | wxMAXIMIZE_BOX, "settings_dialog"),
    m_main_frame(mainframe)
{
    PERF_TRACE("startup.settings_dialog.ctor");
    if (wxGetApp().is_gcode_viewer())
        return;

#if defined(__WXMSW__)
    // ys_FIXME! temporary workaround for correct font scaling
    // Because of from wxWidgets 3.1.3 auto rescaling is implemented for the Fonts,
    // From the very beginning set dialog font to the wxSYS_DEFAULT_GUI_FONT
    this->SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
#else
    this->SetFont(wxGetApp().normal_font());
    this->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
#endif // __WXMSW__

    // Load the icon either from the exe, or from the ico file.
#if _WIN32
    {
        TCHAR szExeFileName[MAX_PATH];
        GetModuleFileName(nullptr, szExeFileName, MAX_PATH);
        SetIcon(wxIcon(szExeFileName, wxBITMAP_TYPE_ICO));
    }
#else
    SetIcon(wxIcon(var("BambuStudio_128px.png"), wxBITMAP_TYPE_PNG));
#endif // _WIN32

    //just hide the Frame on closing
    this->Bind(wxEVT_CLOSE_WINDOW, [this](wxCloseEvent& evt) { this->Hide(); });

#ifdef _MSW_DARK_MODE
    if (wxGetApp().tabs_as_menu()) {
        // menubar
        //m_menubar = new wxMenuBar();
        //add_tabs_as_menu(m_menubar, mainframe, this);
        //this->SetMenuBar(m_menubar);
    }
#endif

    // initialize layout
    auto sizer = new wxBoxSizer(wxVERTICAL);
    sizer->SetSizeHints(this);
    SetSizer(sizer);
    Fit();

    const wxSize min_size = wxSize(85 * em_unit(), 50 * em_unit());
#ifdef __APPLE__
    // Using SetMinSize() on Mac messes up the window position in some cases
    // cf. https://groups.google.com/forum/#!topic/wx-users/yUKPBBfXWO0
    SetSize(min_size);
#else
    SetMinSize(min_size);
    SetSize(GetMinSize());
#endif
    Layout();
}

void SettingsDialog::on_dpi_changed(const wxRect& suggested_rect)
{
    if (wxGetApp().is_gcode_viewer())
        return;

    const int& em = em_unit();
    const wxSize& size = wxSize(85 * em, 50 * em);

    // BBS
    m_tabpanel->Rescale();

    // update Tabs
    for (auto tab : wxGetApp().tabs_list)
        tab->msw_rescale();

    SetMinSize(size);
    Fit();
    Refresh();
}


} // GUI
} // Slic3r
