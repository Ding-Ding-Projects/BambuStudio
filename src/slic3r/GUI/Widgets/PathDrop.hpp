#ifndef slic3r_GUI_PathDrop_hpp_
#define slic3r_GUI_PathDrop_hpp_

#include "../I18N.hpp"
#include "StateColor.hpp"
#include <wx/control.h>
#include <wx/dcbuffer.h>
#include <wx/dnd.h>
#include <wx/filename.h>
#include <wx/sizer.h>
#include <wx/timer.h>
#include <wx/tipwin.h>
#include <algorithm>
#include <functional>
#include <utility>
#include <vector>

namespace Slic3r { namespace GUI { namespace PathDrop {

enum class Kind { File, Folder };
using Extensions = std::function<std::vector<wxString>()>;
using Accept = std::function<bool(const wxString &)>;

class FieldTarget final : public wxControl
{
public:
    FieldTarget(wxWindow *parent, Kind kind, Extensions extensions, Accept accept)
        : wxControl(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE),
          m_kind(kind), m_extensions(std::move(extensions)), m_accept(std::move(accept)), m_timer(this)
    {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        m_idle = kind == Kind::File ? _L("Drop file") : _L("Drop folder");
        SetName(m_idle);
        SetMinSize(FromDIP(wxSize(88, 32)));
        Bind(wxEVT_PAINT, &FieldTarget::paint, this);
        Bind(wxEVT_TIMER, [this](wxTimerEvent &) { set_state(State::Idle); });
        SetDropTarget(new Target(*this));
    }

private:
    enum class State { Idle, Hover, Accepted, Invalid };
    class Target final : public wxFileDropTarget
    {
    public:
        explicit Target(FieldTarget &field) : m_field(field) { SetDefaultAction(wxDragCopy); }
        wxDragResult OnDragOver(wxCoord, wxCoord, wxDragResult) override {
            if (!m_field.IsEnabled()) return wxDragNone;
            m_field.set_state(State::Hover);
            return wxDragCopy;
        }
        void OnLeave() override { m_field.set_state(State::Idle); }
        bool OnDropFiles(wxCoord, wxCoord, const wxArrayString &files) override { return m_field.drop(files); }
    private:
        FieldTarget &m_field;
    };

    void set_state(State state) {
        if (m_state == state) return;
        m_state = state;
        if (state == State::Hover || state == State::Idle) m_timer.Stop();
        Refresh(false);
    }
    bool drop(const wxArrayString &files) {
        if (!IsEnabled()) return false;
        wxString reason;
        if (files.size() != 1) reason = _L("Drop exactly one item.");
        else if (!wxFileName::Exists(files[0])) reason = _L("The dropped path does not exist.");
        else if (m_kind == Kind::Folder && !wxDirExists(files[0])) reason = _L("This field needs a folder.");
        else if (m_kind == Kind::File && !wxFileExists(files[0])) reason = _L("This field needs a file.");
        else if (m_kind == Kind::File && m_extensions) {
            const auto allowed = m_extensions();
            const auto ext = wxFileName(files[0]).GetExt();
            if (!allowed.empty() && std::none_of(allowed.begin(), allowed.end(),
                    [&](const wxString &s) { return ext.CmpNoCase(s) == 0; }))
                reason = _L("This file type is not accepted here.");
        }
        if (!reason.empty()) {
            set_state(State::Invalid);
            SetToolTip(reason);
            CallAfter([this, reason] { new wxTipWindow(this, reason, FromDIP(280)); });
            m_timer.StartOnce(2500);
            return false;
        }
        const bool applied = m_accept && m_accept(files[0]);
        set_state(applied ? State::Accepted : State::Invalid);
        SetToolTip(applied ? _L("Path selected") : _L("The path was not accepted."));
        m_timer.StartOnce(1600);
        return applied;
    }
    void paint(wxPaintEvent &) {
        wxAutoBufferedPaintDC dc(this);
        dc.SetBackground(wxBrush(GetParent()->GetBackgroundColour()));
        dc.Clear();
        const auto color = StateColor::semantic(m_state == State::Invalid ? MD3::Role::Error :
                                                m_state == State::Idle ? MD3::Role::Outline : MD3::Role::Primary);
        dc.SetPen(wxPen(color, FromDIP(1), wxPENSTYLE_SHORT_DASH));
        dc.SetBrush(*wxTRANSPARENT_BRUSH);
        wxRect rect = GetClientRect().Deflate(FromDIP(2));
        dc.DrawRoundedRectangle(rect, FromDIP(7));
        dc.SetTextForeground(color);
        dc.DrawLabel(m_state == State::Hover ? _L("Release here") : m_state == State::Accepted ? _L("Path selected") :
                     m_state == State::Invalid ? _L("Check drop") : m_idle, rect, wxALIGN_CENTER);
    }
    Kind m_kind;
    Extensions m_extensions;
    Accept m_accept;
    wxTimer m_timer;
    wxString m_idle;
    State m_state = State::Idle;
};

inline FieldTarget *add(wxWindow *parent, wxSizer *row, Kind kind, Extensions extensions, Accept accept)
{
    auto *target = new FieldTarget(parent, kind, std::move(extensions), std::move(accept));
    row->Add(target, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, parent->FromDIP(6));
    return target;
}

}}} // namespace Slic3r::GUI::PathDrop
#endif
