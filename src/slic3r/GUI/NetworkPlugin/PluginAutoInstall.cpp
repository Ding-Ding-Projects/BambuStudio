#include "PluginAutoInstall.hpp"

namespace Slic3r::GUI::PluginAutoInstall {

bool enabled(std::string_view stored) { return stored != "0" && stored != "false"; }

Decision decide(const Inputs &in)
{
    if (in.gcode_viewer || in.plugin_ready || in.running) return Decision::Skip;
    if (!in.enabled) return in.user_asked ? Decision::AskInDialog : Decision::Skip;
    // After a failed automatic try, wait for the user's Retry rather than
    // downloading again on every page that wants the plug-in.
    if (in.failed_once && !in.user_asked) return Decision::Skip;
    return Decision::Start;
}

bool should_report(int last_reported, int percent)
{
    percent = clamp_percent(percent);
    if (percent >= 100) return last_reported < 100;
    return percent / 10 > clamp_percent(last_reported) / 10 || last_reported < 0;
}

int clamp_percent(int percent) { return percent < 0 ? 0 : percent > 100 ? 100 : percent; }

std::string_view message(Stage stage)
{
    switch (stage) {
    case Stage::Downloading: return "Downloading the Bambu Network Plug-in in the background";
    case Stage::Installing: return "Installing the Bambu Network Plug-in";
    case Stage::Done: return "The Bambu Network Plug-in is installed. Network features are ready.";
    case Stage::DownloadFailed: return "The Bambu Network Plug-in could not be downloaded.";
    case Stage::InstallFailed: return "The Bambu Network Plug-in could not be installed. Anti-virus software may have blocked it.";
    case Stage::Cancelled: return "The Bambu Network Plug-in install was stopped.";
    }
    return {};
}

} // namespace Slic3r::GUI::PluginAutoInstall
