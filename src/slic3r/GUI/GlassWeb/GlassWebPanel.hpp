#ifndef slic3r_GUI_GlassWeb_GlassWebPanel_hpp_
#define slic3r_GUI_GlassWeb_GlassWebPanel_hpp_

// A panel that draws one glass HTML page (resources/web/glass) in the system
// web view. The page sends commands; only the ones on the page's list, with
// fields that pass GlassBridge::parse, reach the handler. State goes the other
// way with push(), held until the page says it is ready. The view may only
// show the glass folder's own files: any other navigation is stopped.
//
// When the web view cannot be made, or the page cannot load, failed() turns
// true and on_failed runs once, so the owner can show its native panel.

#include <functional>
#include <string>
#include <string_view>
#include <vector>

#include <wx/panel.h>

#include "GlassBridge.hpp"

class wxWebView;
class wxWebViewEvent;

namespace Slic3r::GUI {

class GlassWebPanel final : public wxPanel
{
public:
    using Handler = std::function<void(const GlassWeb::Message &)>;

    GlassWebPanel(wxWindow *parent, std::string page, std::vector<std::string_view> commands, Handler handler,
                  std::function<void()> on_failed);

    // The page's latest state as JSON; sent now if the page is ready, else on "ready".
    void push(const std::string &state_json);
    bool failed() const { return m_failed; }
    bool ready() const { return m_ready; }

    // True when the pages are on in the app's settings and this build has a web view.
    static bool wanted();

private:
    void on_message(wxWebViewEvent &event);
    void fail();

    wxWebView                     *m_view { nullptr };
    std::vector<std::string_view>  m_commands;
    Handler                        m_handler;
    std::function<void()>          m_on_failed;
    std::string                    m_pending;
    bool                           m_ready { false };
    bool                           m_failed { false };
};

} // namespace Slic3r::GUI

#endif // slic3r_GUI_GlassWeb_GlassWebPanel_hpp_
