#ifndef slic3r_GUI_MelodyCatalogList_hpp_
#define slic3r_GUI_MelodyCatalogList_hpp_

#include "ListBox.hpp"
#include "Label.hpp"
#include "StateColor.hpp"
#include <wx/dcclient.h>
#include <algorithm>

namespace Slic3r { namespace GUI {

// Keep the native list's single-selection, accessibility and keyboard model.
// Only the catalog gives each two-line item a radio indicator and type hierarchy.
class MelodyCatalogList final : public ListBox
{
public:
    explicit MelodyCatalogList(wxWindow *parent) : ListBox(parent, wxID_ANY) {}

    void FitResults()
    {
        const size_t visible = std::min<size_t>(GetItemCount(), 4);
        const int height = visible == 0 ? 0 : int(visible) * OnMeasureItem(0) + FromDIP(4);
        SetMinSize(wxSize(-1, height));
        Show(visible != 0);
    }

    int RowAt(int y) const { return VirtualHitTest(y); }

protected:
    wxCoord OnMeasureItem(size_t) const override
    {
        wxClientDC dc(const_cast<MelodyCatalogList *>(this));
        dc.SetFont(Label::Head_14);
        const int title = dc.GetCharHeight();
        dc.SetFont(Label::Body_12);
        return std::max(FromDIP(52), title + dc.GetCharHeight() + FromDIP(14));
    }

    void OnDrawItem(wxDC &dc, const wxRect &rect, size_t n) const override
    {
        wxDCClipper clip(dc, rect);
        const bool selected = IsSelected(n);
        const wxColour accent = StateColor::semantic(selected ? MD3::Role::Primary : MD3::Role::OnSurfaceVariant);
        const wxPoint center(rect.x + FromDIP(23), rect.y + rect.height / 2);
        dc.SetPen(wxPen(accent, FromDIP(2)));
        dc.SetBrush(*wxTRANSPARENT_BRUSH);
        dc.DrawCircle(center, FromDIP(8));
        if (selected) {
            dc.SetBrush(wxBrush(accent));
            dc.DrawCircle(center, FromDIP(4));
        }

        const wxString row = GetString(unsigned(n));
        const int x = rect.x + FromDIP(45);
        const int width = std::max(0, rect.GetRight() - x - FromDIP(16));
        if (width == 0) return;
        dc.SetFont(Label::Head_14);
        const int title_height = dc.GetCharHeight();
        dc.SetFont(Label::Body_12);
        const int y = rect.y + (rect.height - title_height - dc.GetCharHeight() - FromDIP(2)) / 2;
        dc.SetTextForeground(StateColor::semantic(MD3::Role::OnSurfaceVariant));
        dc.DrawText(wxControl::Ellipsize(row.AfterFirst('\n'), dc, wxELLIPSIZE_END, width), x, y + title_height + FromDIP(2));
        dc.SetFont(Label::Head_14);
        dc.SetTextForeground(StateColor::semantic(selected ? MD3::Role::OnSecondaryContainer : MD3::Role::OnSurface));
        dc.DrawText(wxControl::Ellipsize(row.BeforeFirst('\n'), dc, wxELLIPSIZE_END, width), x, y);
    }
};

}} // namespace Slic3r::GUI

#endif
