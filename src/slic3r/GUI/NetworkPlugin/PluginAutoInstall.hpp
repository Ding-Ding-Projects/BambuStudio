#ifndef slic3r_GUI_NetworkPlugin_PluginAutoInstall_hpp_
#define slic3r_GUI_NetworkPlugin_PluginAutoInstall_hpp_

// Rules for installing the Bambu network plug-in without asking.
//
// The plug-in is fetched from Bambu's own download service, with the same
// download and unpacking code the old dialog used. These rules only decide
// when to start, how often to repaint the progress notice, and what the
// notice says. They know nothing of wxWidgets, so they are tested alone.

#include <string>
#include <string_view>

namespace Slic3r::GUI::PluginAutoInstall {

// App setting. Anything but "0" or "false" means the plug-in installs by itself.
constexpr const char *kEnabledKey = "network_plugin_auto_install";

bool enabled(std::string_view stored);

struct Inputs
{
    bool enabled{true};        // the setting above
    bool plugin_ready{false};  // a compatible plug-in is loaded
    bool running{false};       // an install is already under way
    bool failed_once{false};   // an automatic try failed earlier in this run
    bool user_asked{false};    // started from a click, such as Retry or a login
    bool gcode_viewer{false};  // the G-code viewer never needs the plug-in
};

enum class Decision {
    Start,       // install now, with the notice
    AskInDialog, // the setting is off: keep the old dialog the user clicks through
    Skip,        // nothing to do
};

Decision decide(const Inputs &in);

// Repaint the progress notice only in steps of 10 percent, and always at 100.
bool should_report(int last_reported, int percent);

enum class Stage { Downloading, Installing, Done, DownloadFailed, InstallFailed, Cancelled };

// English text for the notice; the caller translates it with _u8L on the same
// literals, which are listed in the translation catalogue.
std::string_view message(Stage stage);

// "Downloading the network plug-in... 40%" style progress, clamped to 0..100.
int clamp_percent(int percent);

} // namespace Slic3r::GUI::PluginAutoInstall

#endif
