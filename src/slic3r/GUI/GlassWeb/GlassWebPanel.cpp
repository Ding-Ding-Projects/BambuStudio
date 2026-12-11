#include "GlassWebPanel.hpp"

#include "../GUI.hpp"
#include "../GUI_App.hpp"
#include "../Widgets/WebView.hpp"

#include "libslic3r/AppConfig.hpp"
#include "libslic3r/Utils.hpp"

#include <boost/log/trivial.hpp>

#include <wx/sizer.h>
#include <wx/webview.h>

namespace Slic3r::GUI {

bool GlassWebPanel::wanted()
{
#if wxUSE_WEBVIEW
    AppConfig *cfg = wxGetApp().app_config;
    return GlassWeb::enabled(cfg ? cfg->get(GlassWeb::kEnabledKey) : std::string());
#else
    return false;
#endif
}

GlassWebPanel::GlassWebPanel(wxWindow *parent, std::string page, std::vector<std::string_view> commands, Handler handler,
                             std::function<void()> on_failed)
    : wxPanel(parent, wxID_ANY), m_commands(std::move(commands)), m_handler(std::move(handler)), m_on_failed(std::move(on_failed))
{
    SetName("glass-" + page);
    auto *sizer = new wxBoxSizer(wxVERTICAL);
    SetSizer(sizer);
    if (!GlassWeb::valid_page(page)) {
        BOOST_LOG_TRIVIAL(error) << "glass page refused: " << page;
        CallAfter([this]() { fail(); });
        return;
    }
    // Forward slashes on every system, so the page's own address passes the
    // same navigation check as everything it asks to open.
    wxString root = from_u8(resources_dir());
    root.Replace("\\", "/");
    const wxString url = wxString::Format("file://%s/%s/%s", root, GlassWeb::kFolder, wxString::FromUTF8(page));
    m_view             = WebView::CreateWebView(this, url, GetName());
    if (m_view == nullptr || WebView::CreationFault(m_view)) {
        CallAfter([this]() { fail(); });
        return;
    }
    // A local page with no browser menu: the context menu is neither Material nor translated.
    m_view->EnableContextMenu(false);
    sizer->Add(m_view, 1, wxEXPAND);

    m_view->Bind(wxEVT_WEBVIEW_SCRIPT_MESSAGE_RECEIVED, &GlassWebPanel::on_message, this);
    m_view->Bind(wxEVT_WEBVIEW_NAVIGATING, [](wxWebViewEvent &event) {
        if (!GlassWeb::allowed_navigation(event.GetURL().ToStdString(wxConvUTF8))) {
            BOOST_LOG_TRIVIAL(warning) << "glass page navigation stopped";
            event.Veto();
        }
    });
    m_view->Bind(wxEVT_WEBVIEW_NEWWINDOW, [](wxWebViewEvent &event) { event.Veto(); });
    m_view->Bind(wxEVT_WEBVIEW_ERROR, [this](wxWebViewEvent &event) {
        if (!m_ready && GlassWeb::allowed_navigation(event.GetURL().ToStdString(wxConvUTF8))) CallAfter([this]() { fail(); });
    });
}

void GlassWebPanel::push(const std::string &state_json)
{
    m_pending = state_json;
    if (m_ready && m_view != nullptr && !m_failed) WebView::RunScript(m_view, wxString::FromUTF8(GlassWeb::receive_script(m_pending)));
}

void GlassWebPanel::on_message(wxWebViewEvent &event)
{
    if (m_view == nullptr || m_failed) return;
    if (!GlassWeb::allowed_navigation(m_view->GetCurrentURL().ToStdString(wxConvUTF8))) return;
    const std::string text = event.GetString().ToStdString(wxConvUTF8);
    const auto        message = GlassWeb::parse(text, m_commands);
    if (!message) {
        BOOST_LOG_TRIVIAL(warning) << "glass page message refused";
        return;
    }
    if (message->command == "ready") {
        m_ready = true;
        WebView::NotifyReady(m_view);
        if (!m_pending.empty()) WebView::RunScript(m_view, wxString::FromUTF8(GlassWeb::receive_script(m_pending)));
    }
    if (m_handler) m_handler(*message);
}

void GlassWebPanel::fail()
{
    if (m_failed) return;
    m_failed = true;
    BOOST_LOG_TRIVIAL(warning) << "glass page unavailable, showing the native panel: " << GetName().ToStdString();
    if (m_on_failed) m_on_failed();
}

} // namespace Slic3r::GUI
