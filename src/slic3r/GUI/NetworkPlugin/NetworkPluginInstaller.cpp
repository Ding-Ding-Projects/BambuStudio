#include "NetworkPluginInstaller.hpp"

#include "PluginAutoInstall.hpp"

#include "../GUI.hpp"
#include "../GUI_App.hpp"
#include "../I18N.hpp"
#include "../NotificationManager.hpp"
#include "../Plater.hpp"
#include "../Jobs/UpgradeNetworkJob.hpp"

#include "libslic3r/AppConfig.hpp"

#include <boost/log/trivial.hpp>

#include <atomic>
#include <mutex>
#include <string>
#include <thread>

namespace Slic3r::GUI::NetworkPluginInstaller {

namespace PA = PluginAutoInstall;

namespace {

std::mutex        g_mutex;
std::thread       g_worker;
std::atomic<bool> g_running{false};
std::atomic<bool> g_cancel{false};
std::atomic<bool> g_closing{false};
bool              g_failed_once{false}; // GUI thread only

// The texts are listed here as literals so the translation tools find them;
// PluginAutoInstall::message() holds the same English for the tests.
std::string stage_text(PA::Stage stage)
{
    switch (stage) {
    case PA::Stage::Downloading: return _u8L("Downloading the Bambu Network Plug-in in the background");
    case PA::Stage::Installing: return _u8L("Installing the Bambu Network Plug-in");
    case PA::Stage::Done: return _u8L("The Bambu Network Plug-in is installed. Network features are ready.");
    case PA::Stage::DownloadFailed: return _u8L("The Bambu Network Plug-in could not be downloaded.");
    case PA::Stage::InstallFailed:
        return _u8L("The Bambu Network Plug-in could not be installed. Anti-virus software may have blocked it.");
    case PA::Stage::Cancelled: return _u8L("The Bambu Network Plug-in install was stopped.");
    }
    return {};
}

NotificationManager *notices()
{
    Plater *plater = wxGetApp().plater();
    return plater ? plater->get_notification_manager() : nullptr;
}

// Runs on the GUI thread.
void show(PA::Stage stage, int percent)
{
    NotificationManager *nm = notices();
    if (nm == nullptr) return;
    std::string text = stage_text(stage);
    switch (stage) {
    case PA::Stage::Downloading:
    case PA::Stage::Installing:
        text += " (" + std::to_string(PA::clamp_percent(percent)) + "%)";
        nm->bbl_show_plugin_auto_install_notification(text, false, false);
        break;
    case PA::Stage::Done: nm->bbl_show_plugin_auto_install_notification(text, false, true); break;
    case PA::Stage::Cancelled: nm->bbl_close_plugin_auto_install_notification(); break;
    case PA::Stage::DownloadFailed:
    case PA::Stage::InstallFailed:
        nm->bbl_show_plugin_auto_install_notification(text, true, false, " " + _u8L("Try again"), [](wxEvtHandler *) {
            wxGetApp().CallAfter([] { request(true); });
            return true;
        });
        break;
    }
}

void post(PA::Stage stage, int percent)
{
    if (g_closing) return;
    wxGetApp().CallAfter([stage, percent] {
        if (!g_closing) show(stage, percent);
    });
}

void finish(PA::Stage stage, bool post_login)
{
    if (g_closing) return;
    wxGetApp().CallAfter([stage, post_login] {
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            if (g_worker.joinable()) g_worker.join();
        }
        g_running = false;
        if (g_closing) return;
        if (stage == PA::Stage::Done) {
            g_failed_once = false;
            wxGetApp().restart_networking();
            show(PA::Stage::Done, 100);
            if (post_login) wxGetApp().request_login();
        } else {
            if (stage != PA::Stage::Cancelled) g_failed_once = true;
            show(stage, 0);
        }
    });
}

void work(bool post_login)
{
    const std::string name    = "plugins";
    const std::string package = "networking_plugins.zip";
    auto cancelled = []() { return g_cancel.load() || g_closing.load(); };

    int last = -1;
    int result = wxGetApp().download_plugin(
        name, package,
        [&last](int state, int percent, bool & /*cancel*/) {
            if (state == InstallStatusDownloadFailed) return;
            if (PA::should_report(last, percent)) {
                last = PA::clamp_percent(percent);
                post(PA::Stage::Downloading, last);
            }
        },
        cancelled);
    if (cancelled()) return finish(PA::Stage::Cancelled, post_login);
    if (result < 0) {
        BOOST_LOG_TRIVIAL(warning) << "network plug-in background download failed";
        return finish(PA::Stage::DownloadFailed, post_login);
    }

    post(PA::Stage::Installing, 0);
    last   = -1;
    result = wxGetApp().install_plugin(
        name, package,
        [&last](int /*state*/, int percent, bool & /*cancel*/) {
            if (PA::should_report(last, percent)) {
                last = PA::clamp_percent(percent);
                post(PA::Stage::Installing, last);
            }
        },
        cancelled);
    if (cancelled()) return finish(PA::Stage::Cancelled, post_login);
    if (result != 0) {
        BOOST_LOG_TRIVIAL(warning) << "network plug-in background install failed";
        return finish(PA::Stage::InstallFailed, post_login);
    }
    BOOST_LOG_TRIVIAL(info) << "network plug-in installed in the background";
    finish(PA::Stage::Done, post_login);
}

} // namespace

bool automatic()
{
    AppConfig *cfg = wxGetApp().app_config;
    return PA::enabled(cfg ? cfg->get(PA::kEnabledKey) : std::string());
}

bool running() { return g_running.load(); }

bool request(bool user_asked, bool post_login)
{
    if (g_closing) return false;
    PA::Inputs in;
    in.enabled      = automatic();
    in.plugin_ready = wxGetApp().getAgent() != nullptr && wxGetApp().is_compatibility_version();
    in.running      = g_running.load();
    in.failed_once  = g_failed_once;
    in.user_asked   = user_asked;
    in.gcode_viewer = wxGetApp().is_gcode_viewer();

    switch (PA::decide(in)) {
    case PA::Decision::Skip: return in.running;
    case PA::Decision::AskInDialog: wxGetApp().ShowDownNetPluginDialogOnly(post_login); return true;
    case PA::Decision::Start: break;
    }

    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_running.exchange(true)) return true;
    if (g_worker.joinable()) g_worker.join();
    g_cancel = false;
    BOOST_LOG_TRIVIAL(info) << "network plug-in background install started";
    show(PA::Stage::Downloading, 0);
    try {
        g_worker = std::thread(work, post_login);
    } catch (const std::exception &e) {
        BOOST_LOG_TRIVIAL(error) << "network plug-in install thread failed to start: " << e.what();
        g_running = false;
        g_failed_once = true;
        show(PA::Stage::DownloadFailed, 0);
        return false;
    }
    return true;
}

void shutdown()
{
    g_closing = true;
    g_cancel  = true;
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_worker.joinable()) g_worker.join();
    g_running = false;
}

} // namespace Slic3r::GUI::NetworkPluginInstaller
