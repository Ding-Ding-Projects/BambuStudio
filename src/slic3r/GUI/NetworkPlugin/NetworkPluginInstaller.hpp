#ifndef slic3r_GUI_NetworkPlugin_NetworkPluginInstaller_hpp_
#define slic3r_GUI_NetworkPlugin_NetworkPluginInstaller_hpp_

// Installs the Bambu network plug-in in the background, with no Install or OK
// click, and shows its progress in one notification that never blocks the
// window. It uses the app's own download_plugin() and install_plugin(), so the
// files come from Bambu's download service as before, and the plug-in's
// certificate is still checked when it loads.
//
// With "Install the network plug-in automatically" off in Preferences, every
// request that came from a click opens the old download dialog instead.

namespace Slic3r::GUI::NetworkPluginInstaller {

// Start an install if the rules in PluginAutoInstall allow it.
// user_asked: the request came from a click (a login, Retry, a menu item).
// post_login: open the login page once the plug-in is ready.
// Returns true when an install is running after the call, or the old dialog
// was shown because the setting is off.
bool request(bool user_asked, bool post_login = false);

bool running();

// Whether requests install by themselves (the Preferences setting).
bool automatic();

// Stop and wait for a running install. Called once while the app closes.
void shutdown();

} // namespace Slic3r::GUI::NetworkPluginInstaller

#endif
