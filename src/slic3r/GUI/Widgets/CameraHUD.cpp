#include "CameraHUD.hpp"
#include "../wxMediaCtrl3.h"
#include <wx/menu.h>

#include <algorithm>
#include <cmath>

#include <wx/dcbuffer.h>
#include <wx/dcgraph.h> // wxGCDC
#include <wx/graphics.h>
#include <wx/settings.h>
#if wxUSE_ACCESSIBILITY
#include <wx/access.h>
#endif

#ifdef _WIN32
#include <windows.h>
#endif

#include "../I18N.hpp" // _L
#include "Button.hpp"
#include "Label.hpp"     // ::Label::Mono_11 (Roboto Mono 11.5/400)
#include "MD3Motion.hpp" // reduced-motion preference
#include "MD3Menu.hpp"   // MD3::PopupMenuBelow, the Material menu

namespace Slic3r { namespace GUI {

namespace {
constexpr double kPi          = 3.14159265358979323846;
constexpr int    kPulsePeriod = 1600; // ms, one full breath
constexpr int    kPulseTick   = 50;   // ms between repaints of the dot
constexpr int    kChipDIP     = 34;
constexpr int    kChipGlyphPx = 18;   // logical px; the gc scales it by DPI
constexpr int    kHudHeight   = 44;
constexpr int    kTempChipPadX  = 10; // kit temp-chip horizontal padding
constexpr int    kTempChipPillH = 26; // minimum height; measured text may grow it
constexpr int    kTempChipGap   = 6;  // gap between the nozzle / bed chips
constexpr int    kTempChipPadIconX = 7;  // left padding when a leading icon is shown
constexpr int    kTempChipIconPx   = 16; // leading icon size, logical px
constexpr int    kTempChipIconGap  = 5;  // gap between the icon and the value

bool has_temp_icon(uint32_t glyph) { return glyph != 0 && MaterialIcon::available(); }

// "°C" as a UTF-8 unit suffix. Kept split ("\xC2\xB0" "C") so the trailing 'C'
// is not swallowed into the \x hex escape.
inline wxString deg_c(int value) { return wxString::Format("%d", value) + wxString::FromUTF8("\xC2\xB0" "C"); }

bool is_activation_key(int key_code)
{
    return key_code == WXK_SPACE || key_code == WXK_RETURN || key_code == WXK_NUMPAD_ENTER;
}

// The zoom percentage chip shows the zoom and carries it in its accessible
// name ("Camera zoom percentage, 125%"): the stock button's text was its name,
// and the kit Button prefers a SetName() name, so both change together here.
void show_zoom_percent(Button *chip, int percent)
{
    const wxString label = wxString::Format("%d%%", percent);
    chip->SetLabel(label);
    chip->SetName(wxString::Format(_L("%s, %s"), _L("Camera zoom percentage"), label));
}

#if wxUSE_ACCESSIBILITY
class CameraHUDChipAccessible final : public wxWindowAccessible
{
public:
    explicit CameraHUDChipAccessible(CameraHUD::CameraHUDChip *chip)
        : wxWindowAccessible(chip), m_chip(chip)
    {
    }

    wxAccStatus GetName(int child_id, wxString *name) override
    {
        if (child_id != wxACC_SELF || name == nullptr)
            return wxACC_NOT_IMPLEMENTED;
        const wxString configured_name = m_chip->GetName();
        *name = !configured_name.IsEmpty() && configured_name != wxASCII_STR(wxPanelNameStr)
                    ? configured_name
                    : m_chip->GetToolTipText();
        return wxACC_OK;
    }

    wxAccStatus GetRole(int child_id, wxAccRole *role) override
    {
        if (child_id != wxACC_SELF || role == nullptr)
            return wxACC_NOT_IMPLEMENTED;
        *role = wxROLE_SYSTEM_PUSHBUTTON;
        return wxACC_OK;
    }

    wxAccStatus GetState(int child_id, long *state) override
    {
        if (child_id != wxACC_SELF || state == nullptr)
            return wxACC_NOT_IMPLEMENTED;
        *state = 0;
        if (m_chip->AcceptsFocusFromKeyboard())
            *state |= wxACC_STATE_SYSTEM_FOCUSABLE;
        if (m_chip->HasFocus())
            *state |= wxACC_STATE_SYSTEM_FOCUSED;
        if (m_chip->IsPressedForAccessibility())
            *state |= wxACC_STATE_SYSTEM_PRESSED;
        if (!m_chip->IsEnabled())
            *state |= wxACC_STATE_SYSTEM_UNAVAILABLE;
        if (!m_chip->IsShown())
            *state |= wxACC_STATE_SYSTEM_INVISIBLE;
        return wxACC_OK;
    }

    wxAccStatus GetDefaultAction(int child_id, wxString *action_name) override
    {
        if (child_id != wxACC_SELF || action_name == nullptr)
            return wxACC_NOT_IMPLEMENTED;
        *action_name = _L("Press");
        return wxACC_OK;
    }

    wxAccStatus DoDefaultAction(int child_id) override
    {
        if (child_id != wxACC_SELF)
            return wxACC_NOT_IMPLEMENTED;
        m_chip->AccessibilityActivate();
        return wxACC_OK;
    }

private:
    CameraHUD::CameraHUDChip *m_chip;
};
#endif
} // namespace

// ---------------------------------------------------------------------------
// Fixed-dark palette in normal themes; system palette in high contrast.
// ---------------------------------------------------------------------------
bool CameraHUD::HighContrastActive()
{
#ifdef _WIN32
    HIGHCONTRASTW high_contrast = {sizeof(high_contrast)};
    return ::SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(high_contrast), &high_contrast, FALSE) &&
           (high_contrast.dwFlags & HCF_HIGHCONTRASTON) != 0;
#else
    return false;
#endif
}

wxColour CameraHUD::CardBg()
{
    return HighContrastActive() ? wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW)
                                : MD3::resolve(MD3::Role::SurfaceContainerLowest, true);
}

wxColour CameraHUD::Border()
{
    return HighContrastActive() ? wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT)
                                : MD3::resolve(MD3::Role::OutlineVariant, true);
}

wxColour CameraHUD::ChipBg()
{
    return HighContrastActive() ? wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE)
                                : MD3::resolve(MD3::Role::SurfaceContainer, true);
}

wxColour CameraHUD::ChipHover()
{
    return HighContrastActive() ? wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT)
                                : MD3::resolve(MD3::Role::SurfaceContainerHigh, true);
}

wxColour CameraHUD::ChipPress()
{
    return HighContrastActive() ? wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT)
                                : MD3::resolve(MD3::Role::SurfaceContainerHighest, true);
}

wxColour CameraHUD::Glyph()
{
    return HighContrastActive() ? wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT)
                                : MD3::resolve(MD3::Role::OnSurface, true);
}

wxColour CameraHUD::GlyphMuted()
{
    return HighContrastActive() ? wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT)
                                : MD3::resolve(MD3::Role::OnSurfaceVariant, true);
}

wxColour CameraHUD::FocusRing()
{
    return HighContrastActive() ? wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT)
                                : MD3::resolve(MD3::Role::Primary, true, MD3::ColorScheme::Device);
}

// ===========================================================================
// CameraHUDChip
// ===========================================================================
CameraHUD::CameraHUDChip::CameraHUDChip(wxWindow *parent, uint32_t glyph, const wxString &fallback_icon)
    : wxWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE)
    , m_glyph(glyph)
    , m_fallback_name(fallback_icon.ToStdString())
{
    SetBackgroundStyle(wxBG_STYLE_PAINT);
#ifdef __WINDOWS__
    SetDoubleBuffered(true);
#endif
    const wxSize s(FromDIP(kChipDIP), FromDIP(kChipDIP));
    SetMinSize(s);
    SetMaxSize(s);
    SetCursor(wxCursor(wxCURSOR_HAND));

    if (!m_fallback_name.empty())
        m_fallback = ScalableBitmap(this, m_fallback_name, kChipGlyphPx);

    // StatusPanel still owns the existing LEFT_DOWN / LEFT_DCLICK actions. This
    // local LEFT_DOWN hook only moves keyboard focus and then Skip()s so those
    // legacy handlers keep receiving their exact mouse event and coordinates.
    Bind(wxEVT_PAINT, &CameraHUDChip::on_paint, this);
    Bind(wxEVT_ENTER_WINDOW, &CameraHUDChip::on_enter, this);
    Bind(wxEVT_LEAVE_WINDOW, &CameraHUDChip::on_leave, this);
    Bind(wxEVT_LEFT_DOWN, &CameraHUDChip::on_left_down, this);
    Bind(wxEVT_KEY_DOWN, &CameraHUDChip::on_key_down, this);
    Bind(wxEVT_KEY_UP, &CameraHUDChip::on_key_up, this);
    Bind(wxEVT_SET_FOCUS, &CameraHUDChip::on_focus, this);
    Bind(wxEVT_KILL_FOCUS, &CameraHUDChip::on_focus, this);
#if wxUSE_ACCESSIBILITY
    SetAccessible(new CameraHUDChipAccessible(this));
#endif
}

void CameraHUD::CameraHUDChip::reset_hover()
{
    if (m_hover) {
        m_hover = false;
        Refresh();
    }
}

bool CameraHUD::CameraHUDChip::Enable(bool enable)
{
    const bool ret = wxWindow::Enable(enable);
    m_hover           = false;
    m_keyboard_pressed = false;
    Refresh();
    return ret;
}

void CameraHUD::CameraHUDChip::msw_rescale()
{
    const wxSize s(FromDIP(kChipDIP), FromDIP(kChipDIP));
    SetMinSize(s);
    SetMaxSize(s);
    if (!m_fallback_name.empty())
        m_fallback.msw_rescale();
    Refresh();
}

void CameraHUD::CameraHUDChip::on_enter(wxMouseEvent &evt)
{
    if (!m_hover) {
        m_hover = true;
        Refresh();
    }
    evt.Skip();
}

void CameraHUD::CameraHUDChip::on_leave(wxMouseEvent &evt)
{
    if (m_hover) {
        m_hover = false;
        Refresh();
    }
    evt.Skip();
}

void CameraHUD::CameraHUDChip::on_left_down(wxMouseEvent &evt)
{
    if (AcceptsFocus())
        SetFocus();
    evt.Skip();
}

void CameraHUD::CameraHUDChip::on_key_down(wxKeyEvent &evt)
{
    if (!is_activation_key(evt.GetKeyCode())) {
        if (evt.GetKeyCode() == WXK_TAB || evt.GetKeyCode() == WXK_LEFT || evt.GetKeyCode() == WXK_RIGHT ||
            evt.GetKeyCode() == WXK_UP || evt.GetKeyCode() == WXK_DOWN)
            HandleAsNavigationKey(evt);
        else
            evt.Skip();
        return;
    }

    if (!m_keyboard_pressed) {
        m_keyboard_pressed = true;
        Refresh(false);
#if wxUSE_ACCESSIBILITY
        wxAccessible::NotifyEvent(wxACC_EVENT_OBJECT_STATECHANGE, this, wxOBJID_CLIENT, wxACC_SELF);
#endif
    }
}

void CameraHUD::CameraHUDChip::on_key_up(wxKeyEvent &evt)
{
    if (!is_activation_key(evt.GetKeyCode())) {
        evt.Skip();
        return;
    }

    if (m_keyboard_pressed) {
        m_keyboard_pressed = false;
        Refresh(false);
#if wxUSE_ACCESSIBILITY
        wxAccessible::NotifyEvent(wxACC_EVENT_OBJECT_STATECHANGE, this, wxOBJID_CLIENT, wxACC_SELF);
#endif
        AccessibilityActivate();
    }
}

void CameraHUD::CameraHUDChip::on_focus(wxFocusEvent &evt)
{
    if (evt.GetEventType() == wxEVT_KILL_FOCUS)
        m_keyboard_pressed = false;
    Refresh(false);
#if wxUSE_ACCESSIBILITY
    if (evt.GetEventType() == wxEVT_SET_FOCUS)
        wxAccessible::NotifyEvent(wxACC_EVENT_OBJECT_FOCUS, this, wxOBJID_CLIENT, wxACC_SELF);
#endif
    evt.Skip();
}

bool CameraHUD::CameraHUDChip::AcceptsFocus() const
{
    return IsEnabled() && IsShown();
}

bool CameraHUD::CameraHUDChip::AcceptsFocusFromKeyboard() const
{
    return AcceptsFocus();
}

void CameraHUD::CameraHUDChip::send_activation_event()
{
    wxMouseEvent event(wxEVT_LEFT_DOWN);
    event.SetEventObject(this);
    GetEventHandler()->ProcessEvent(event);
}

void CameraHUD::CameraHUDChip::AccessibilityActivate()
{
    if (IsEnabled() && IsShown())
        send_activation_event();
}

void CameraHUD::CameraHUDChip::SetName(const wxString &name)
{
    if (name == wxWindow::GetName())
        return;
    wxWindow::SetName(name);
#if wxUSE_ACCESSIBILITY
    wxAccessible::NotifyEvent(wxACC_EVENT_OBJECT_NAMECHANGE, this, wxOBJID_CLIENT, wxACC_SELF);
#endif
}

#ifdef __WIN32__
WXLRESULT CameraHUD::CameraHUDChip::MSWWindowProc(WXUINT message, WXWPARAM w_param, WXLPARAM l_param)
{
    if (message == WM_GETDLGCODE)
        return DLGC_WANTMESSAGE;
    if (message == WM_KEYDOWN && w_param == WXK_RETURN) {
        wxKeyEvent event(CreateKeyEvent(wxEVT_KEY_DOWN, w_param, l_param));
        GetEventHandler()->ProcessEvent(event);
        return 0;
    }
    return wxWindow::MSWWindowProc(message, w_param, l_param);
}
#endif

void CameraHUD::CameraHUDChip::on_paint(wxPaintEvent &)
{
    wxAutoBufferedPaintDC pdc(this);
    wxGCDC                dc(pdc);
    wxGraphicsContext *   gc = dc.GetGraphicsContext();
    if (!gc)
        return;
    gc->SetAntialiasMode(wxANTIALIAS_DEFAULT);
    const wxSize sz = GetClientSize();

    // Always the band colour, never the parent's current window colour: the
    // band is dark chrome, and a recoloured parent would show square corners.
    gc->SetPen(*wxTRANSPARENT_PEN);
    gc->SetBrush(wxBrush(CameraHUD::CardBg()));
    gc->DrawRectangle(0, 0, sz.x, sz.y);

    const wxColour bg = !IsEnabled()                    ? CameraHUD::CardBg()
                        : (m_hover || m_keyboard_pressed) ? CameraHUD::ChipHover()
                                                          : CameraHUD::ChipBg();
    gc->SetBrush(wxBrush(bg));
    const double d  = std::min(sz.x, sz.y);
    const double cx = (sz.x - d) / 2.0;
    const double cy = (sz.y - d) / 2.0;
    gc->DrawEllipse(cx, cy, d, d);

    const wxColour gcol = IsEnabled() ? CameraHUD::Glyph() : CameraHUD::GlyphMuted();
    if (MaterialIcon::available()) {
        // The variable icon face must not reach GDI+ as a font (heap
        // corruption); composite a plain-GDI raster at device resolution
        // (bitmapPx applies the DPI factor, matching the old point-size
        // scaling the graphics context performed).
        const double   ds = GetDPIScaleFactor() > 0.0 ? GetDPIScaleFactor() : 1.0;
        const wxBitmap gb = MaterialIcon::bitmapPx(m_glyph, kChipGlyphPx, gcol, ds);
        gc->DrawBitmap(gb, (sz.x - gb.GetWidth()) / 2.0, (sz.y - gb.GetHeight()) / 2.0,
                       gb.GetWidth(), gb.GetHeight());
    } else if (m_fallback.bmp().IsOk()) {
        const wxBitmap &b = m_fallback.bmp();
        gc->DrawBitmap(b, (sz.x - b.GetScaledWidth()) / 2.0, (sz.y - b.GetScaledHeight()) / 2.0, b.GetScaledWidth(),
                       b.GetScaledHeight());
    }

    if (HasFocus() && IsEnabled()) {
        const double inset = std::max(FromDIP(2), 1);
        gc->SetBrush(*wxTRANSPARENT_BRUSH);
        gc->SetPen(wxPen(CameraHUD::FocusRing(), std::max(FromDIP(2), 1)));
        gc->DrawEllipse(cx + inset, cy + inset, std::max(0.0, d - 2.0 * inset),
                        std::max(0.0, d - 2.0 * inset));
    }
}

// ===========================================================================
// CameraHUDTempChip
// ===========================================================================
CameraHUD::CameraHUDTempChip::CameraHUDTempChip(wxWindow *parent, uint32_t glyph)
    : wxWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE)
    , m_glyph(glyph)
{
    SetBackgroundStyle(wxBG_STYLE_PAINT);
#ifdef __WINDOWS__
    SetDoubleBuffered(true);
#endif
    SetFont(::Label::Mono_13);
    Bind(wxEVT_PAINT, &CameraHUDTempChip::on_paint, this);
}

void CameraHUD::CameraHUDTempChip::SetText(const wxString &text)
{
    if (m_text == text)
        return;
    m_text = text;
    InvalidateBestSize();
    if (wxWindow *p = GetParent())
        p->Layout();
    Refresh();
}

void CameraHUD::CameraHUDTempChip::msw_rescale()
{
    SetFont(::Label::Mono_13);
    InvalidateBestSize();
    Refresh();
}

wxSize CameraHUD::CameraHUDTempChip::DoGetBestSize() const
{
    // Measure the current value (or a 3-digit placeholder so an empty chip still
    // reserves a sane width) in the mono face and pad to the kit pill geometry.
    int      tw = 0, th = 0;
    wxString probe = m_text.empty() ? wxString("000") + wxString::FromUTF8("\xC2\xB0" "C") : m_text;
    GetTextExtent(probe, &tw, &th, nullptr, nullptr, &::Label::Mono_13);
    const int icon_w = has_temp_icon(m_glyph) ? FromDIP(kTempChipIconPx + kTempChipIconGap) : 0;
    const int pad_l  = has_temp_icon(m_glyph) ? FromDIP(kTempChipPadIconX) : FromDIP(kTempChipPadX);
    return wxSize(pad_l + icon_w + tw + FromDIP(kTempChipPadX), std::max(FromDIP(kTempChipPillH), th + FromDIP(8)));
}

void CameraHUD::CameraHUDTempChip::on_paint(wxPaintEvent &)
{
    wxAutoBufferedPaintDC pdc(this);
    wxGCDC                dc(pdc);
    wxGraphicsContext *   gc = dc.GetGraphicsContext();
    if (!gc)
        return;
    gc->SetAntialiasMode(wxANTIALIAS_DEFAULT);
    const wxSize sz = GetClientSize();

    // Fill with the band colour first, then a fully rounded tonal pill in the
    // same ChipBg tone as the round control chips, so every element of the band
    // reads as one family (design/graphite-shell/DeviceCamera.dc.html).
    gc->SetPen(*wxTRANSPARENT_PEN);
    gc->SetBrush(wxBrush(CameraHUD::CardBg()));
    gc->DrawRectangle(0, 0, sz.x, sz.y);

    if (m_text.empty())
        return;

    const double pillH  = sz.y;
    const double pillY  = (sz.y - pillH) / 2.0;
    gc->SetBrush(wxBrush(CameraHUD::ChipBg()));
    gc->DrawRoundedRectangle(0, pillY, sz.x, pillH, pillH / 2.0);

    double x = FromDIP(kTempChipPadX);
    if (has_temp_icon(m_glyph)) {
        x = FromDIP(kTempChipPadIconX);
        // The variable icon face must not reach GDI+ as a font; composite a
        // plain-GDI raster at device resolution, as the control chips do.
        const double   ds = GetDPIScaleFactor() > 0.0 ? GetDPIScaleFactor() : 1.0;
        const wxBitmap gb = MaterialIcon::bitmapPx(m_glyph, kTempChipIconPx, CameraHUD::GlyphMuted(), ds);
        gc->DrawBitmap(gb, x, pillY + (pillH - gb.GetHeight()) / 2.0, gb.GetWidth(), gb.GetHeight());
        x += FromDIP(kTempChipIconPx + kTempChipIconGap);
    }

    gc->SetFont(::Label::Mono_13, CameraHUD::Glyph());
    wxDouble tw = 0, thd = 0, desc = 0, lead = 0;
    gc->GetTextExtent(m_text, &tw, &thd, &desc, &lead);
    // Keep the value inside the pill even if the gc metrics differ slightly
    // from the DC metrics used for the best size.
    x = std::min(x, std::max(0.0, sz.x - FromDIP(kTempChipPadX) - tw));
    gc->DrawText(m_text, x, pillY + (pillH - thd) / 2.0);
}

// ===========================================================================
// CameraHUD
// ===========================================================================
CameraHUD::CameraHUD(wxWindow *parent)
    : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL | wxNO_BORDER)
{
    SetBackgroundStyle(wxBG_STYLE_PAINT);
    SetDoubleBuffered(true);
    SetBackgroundColour(CardBg());
    SetMinSize(wxSize(-1, FromDIP(kHudHeight)));

    m_pulse_timer.SetOwner(this);

    auto *hsizer = new wxBoxSizer(wxHORIZONTAL);
    // Left: reserve room for the painted LIVE badge (drawn in on_paint).
    m_badge_spacer = hsizer->Add(FromDIP(80), FromDIP(kHudHeight), 0);

    // Nozzle / bed temperature chips, immediately right of the LIVE badge (the
    // kit groups the temp readouts with the live/status chrome). Hidden until a
    // printer is connected and StatusPanel feeds SetTemperatures().
    m_nozzle_chip = new CameraHUDTempChip(this, MaterialIcon::ModeHeat);
    m_bed_chip    = new CameraHUDTempChip(this, MaterialIcon::Thermostat);
    m_nozzle_chip->SetToolTip(_L("Nozzle temperature"));
    m_bed_chip->SetToolTip(_L("Bed temperature"));
    m_nozzle_chip->Hide();
    m_bed_chip->Hide();
    hsizer->Add(m_nozzle_chip, 0, wxALIGN_CENTER_VERTICAL);
    hsizer->Add(m_bed_chip, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(kTempChipGap));

    hsizer->AddStretchSpacer();

    // Status indicators (filled by StatusPanel), then the two control chips.
    m_status_slot = new wxBoxSizer(wxHORIZONTAL);
    hsizer->Add(m_status_slot, 0, wxALIGN_CENTER_VERTICAL);

#ifndef __WXMAC__
    auto *zoom_sizer = new wxBoxSizer(wxHORIZONTAL);
    zoom_sizer->AddStretchSpacer();
    m_zoom_out = new CameraHUDChip(this, MaterialIcon::Remove, "");
    m_zoom_out->SetName(_L("Zoom out"));
    m_zoom_out->SetToolTip(_L("Zoom out (-)"));
    m_zoom_in = new CameraHUDChip(this, MaterialIcon::Add, "");
    m_zoom_in->SetName(_L("Zoom in"));
    m_zoom_in->SetToolTip(_L("Zoom in (+)"));
    m_zoom_reset = new CameraHUDChip(this, MaterialIcon::Refresh, "");
    m_zoom_reset->SetName(_L("Reset camera view"));
    m_zoom_reset->SetToolTip(_L("Reset camera view (0)"));
    // A kit text Button on the HUD's own chip tones (the HUD is dark camera
    // chrome in every theme, so the theme-following variants do not apply).
    m_zoom_percent = new Button(this, "100%");
    show_zoom_percent(m_zoom_percent, 100);
    m_zoom_percent->SetToolTip(_L("Choose camera zoom percentage"));
    style_zoom_percent();
    m_zoom_percent->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
        wxMenu menu;
        for (int percent : {100, 125, 150, 200, 300, 400, 500}) {
            const int id = wxWindow::NewControlId();
            menu.Append(id, wxString::Format("%d%%", percent));
            menu.Bind(wxEVT_MENU, [this, percent](wxCommandEvent &) {
                if (auto *media = m_media.get()) static_cast<wxMediaCtrl3 *>(media)->SetZoom(percent / 100.0);
            }, id);
        }
        // The Material menu, opened under the percentage like every kit dropdown.
        MD3::PopupMenuBelow(m_zoom_percent, &menu);
    });
    zoom_sizer->Add(m_zoom_out, 0, wxALIGN_CENTER_VERTICAL);
    zoom_sizer->Add(m_zoom_percent, 0, wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT, FromDIP(4));
    zoom_sizer->Add(m_zoom_in, 0, wxALIGN_CENTER_VERTICAL);
    zoom_sizer->Add(m_zoom_reset, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(6));
    m_zoom_out->Bind(wxEVT_LEFT_DOWN, [this](wxMouseEvent &) { change_zoom(1.0 / 1.2); });
    m_zoom_in->Bind(wxEVT_LEFT_DOWN, [this](wxMouseEvent &) { change_zoom(1.2); });
    m_zoom_reset->Bind(wxEVT_LEFT_DOWN, [this](wxMouseEvent &) {
        if (auto *media = m_media.get()) static_cast<wxMediaCtrl3 *>(media)->ResetCameraView();
    });
#endif

    m_setting_chip    = new CameraHUDChip(this, MaterialIcon::Settings, "camera_setting");
    m_fullscreen_chip = new CameraHUDChip(this, MaterialIcon::Fullscreen, "camera_fullscreen");
    hsizer->Add(m_setting_chip, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(10)); // wider gap separates the status glyphs from the controls
    hsizer->Add(m_fullscreen_chip, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(6));
    hsizer->AddSpacer(FromDIP(12));

#ifndef __WXMAC__
    zoom_sizer->AddSpacer(FromDIP(12));
    auto *bands = new wxBoxSizer(wxVERTICAL);
    bands->Add(hsizer, 0, wxEXPAND);
    bands->Add(zoom_sizer, 0, wxEXPAND);
    SetSizer(bands);
    SetMinSize(wxSize(-1, FromDIP(kHudHeight + kChipDIP)));
#else
    SetSizer(hsizer);
#endif
    Layout();

    Bind(wxEVT_PAINT, &CameraHUD::on_paint, this);
    Bind(wxEVT_TIMER, &CameraHUD::on_pulse, this);
}

CameraHUD::~CameraHUD()
{
    AttachMedia(nullptr);
    if (m_pulse_timer.IsRunning())
        m_pulse_timer.Stop();
}

void CameraHUD::AttachMedia(wxWindow *media)
{
#ifndef __WXMAC__
    if (auto *old = m_media.get())
        old->Unbind(EVT_MEDIA_CTRL_VIEW_CHANGED, &CameraHUD::on_view_changed, this);
    m_media = media;
    if (media) {
        media->Bind(EVT_MEDIA_CTRL_VIEW_CHANGED, &CameraHUD::on_view_changed, this);
        show_zoom_percent(m_zoom_percent, int(static_cast<wxMediaCtrl3 *>(media)->GetZoom() * 100 + .5));
    }
    for (auto *chip : {m_zoom_out, m_zoom_in, m_zoom_reset}) chip->Enable(media != nullptr);
    m_zoom_percent->Enable(media != nullptr);
#else
    (void)media;
#endif
}

void CameraHUD::on_view_changed(wxCommandEvent &evt)
{
    if (m_zoom_percent) show_zoom_percent(m_zoom_percent, evt.GetInt());
    evt.Skip();
}

void CameraHUD::change_zoom(double factor)
{
#ifndef __WXMAC__
    if (auto *media = m_media.get()) {
        auto *camera = static_cast<wxMediaCtrl3 *>(media);
        camera->SetZoom(camera->GetZoom() * factor);
    }
#endif
}

void CameraHUD::SetLiveActive(bool live)
{
    if (m_live != live) {
        m_live = live;
        if (!m_live)
            m_phase = 0.0;
        Refresh(); // one full repaint to draw / erase the badge pill
    }

    // Reconcile the timer with the live flag AND on-screen visibility so a busy
    // 50 ms timer never survives on a hidden monitor tab. When the page is
    // shown again StatusPanel's per-second update calls this again and restarts
    // the pulse.
    if (m_live && IsShownOnScreen() && !MD3::Motion::reduced() && !HighContrastActive()) {
        if (!m_pulse_timer.IsRunning())
            m_pulse_timer.Start(kPulseTick);
    } else {
        if (m_pulse_timer.IsRunning())
            m_pulse_timer.Stop();
        if (m_phase != 0.0) {
            m_phase = 0.0; // steady maximum-opacity LIVE dot
            if (m_dot_rect.IsEmpty())
                Refresh();
            else
                RefreshRect(m_dot_rect);
        }
    }
}

void CameraHUD::SetTemperatures(int nozzle_c, int bed_c)
{
    bool changed = false;
    if (m_nozzle_chip) {
        m_nozzle_chip->SetText(deg_c(nozzle_c));
        if (!m_nozzle_chip->IsShown()) {
            m_nozzle_chip->Show();
            changed = true;
        }
    }
    if (m_bed_chip) {
        m_bed_chip->SetText(deg_c(bed_c));
        if (!m_bed_chip->IsShown()) {
            m_bed_chip->Show();
            changed = true;
        }
    }
    if (changed)
        Layout();
}

void CameraHUD::HideTemperatures()
{
    bool changed = false;
    if (m_nozzle_chip && m_nozzle_chip->IsShown()) {
        m_nozzle_chip->Hide();
        changed = true;
    }
    if (m_bed_chip && m_bed_chip->IsShown()) {
        m_bed_chip->Hide();
        changed = true;
    }
    if (changed)
        Layout();
}

bool CameraHUD::Enable(bool enable)
{
    const bool ret = wxPanel::Enable(enable);
    if (!enable) {
        m_live = false;
        if (m_pulse_timer.IsRunning())
            m_pulse_timer.Stop();
    }
    if (m_setting_chip)
        m_setting_chip->Enable(enable);
    if (m_fullscreen_chip)
        m_fullscreen_chip->Enable(enable);
    Refresh();
    return ret;
}

void CameraHUD::style_zoom_percent()
{
    m_zoom_percent->SetFont(::Label::Mono_13);
    m_zoom_percent->SetBackgroundColor(StateColor(std::make_pair(ChipPress(), (int) StateColor::Pressed),
                                                  std::make_pair(ChipHover(), (int) StateColor::Hovered),
                                                  std::make_pair(ChipBg(), (int) StateColor::Normal)));
    // A hairline OutlineVariant ring marks the percentage as a value between the
    // round zoom chips instead of a flat grey block (DeviceCamera.dc.html).
    m_zoom_percent->SetBorderColor(StateColor(std::make_pair(FocusRing(), (int) StateColor::Focused),
                                              std::make_pair(Border(), (int) StateColor::Normal)));
    m_zoom_percent->SetTextColor(StateColor(std::make_pair(GlyphMuted(), (int) StateColor::Disabled),
                                            std::make_pair(Glyph(), (int) StateColor::Normal)));
    m_zoom_percent->SetCornerRadius(FromDIP(kChipDIP) / 2.0);
    m_zoom_percent->SetMinSize(wxSize(FromDIP(60), FromDIP(kChipDIP)));
}

void CameraHUD::msw_rescale()
{
    SetBackgroundColour(CardBg());
#ifndef __WXMAC__
    SetMinSize(wxSize(-1, FromDIP(kHudHeight + kChipDIP)));
    for (auto *chip : {m_zoom_out, m_zoom_in, m_zoom_reset})
        if (chip) chip->msw_rescale();
    if (m_zoom_percent) {
        style_zoom_percent();
        m_zoom_percent->Rescale();
    }
#else
    SetMinSize(wxSize(-1, FromDIP(kHudHeight)));
#endif
    if (m_badge_spacer)
        m_badge_spacer->SetMinSize(FromDIP(80), FromDIP(kHudHeight));
    if (m_setting_chip)
        m_setting_chip->msw_rescale();
    if (m_fullscreen_chip)
        m_fullscreen_chip->msw_rescale();
    if (m_nozzle_chip)
        m_nozzle_chip->msw_rescale();
    if (m_bed_chip)
        m_bed_chip->msw_rescale();
    Layout();
    Refresh();
}

void CameraHUD::on_pulse(wxTimerEvent &)
{
    if (!m_live || !IsShownOnScreen() || MD3::Motion::reduced() || HighContrastActive()) {
        m_pulse_timer.Stop();
        m_phase = 0.0;
        if (m_dot_rect.IsEmpty())
            Refresh();
        else
            RefreshRect(m_dot_rect);
        return;
    }
    m_phase += 2.0 * kPi * kPulseTick / static_cast<double>(kPulsePeriod);
    if (m_phase > 2.0 * kPi)
        m_phase -= 2.0 * kPi;

    // Repaint ONLY the dot's bounding box, never the whole strip/panel.
    if (m_dot_rect.IsEmpty())
        Refresh();
    else
        RefreshRect(m_dot_rect);
}

void CameraHUD::on_paint(wxPaintEvent &)
{
    wxAutoBufferedPaintDC pdc(this);
    const wxSize          sz = GetClientSize();
    if (sz.x <= 0 || sz.y <= 0)
        return;

    wxGCDC             dc(pdc);
    wxGraphicsContext *gc = dc.GetGraphicsContext();
    if (!gc)
        return;
    gc->SetAntialiasMode(wxANTIALIAS_DEFAULT);

    // Carve rounded TOP corners against the page colour: fill everything with
    // the parent background, then lay a dark rounded rectangle that extends
    // below the visible area so only the top two corners round off.
    const wxColour behind = GetParent() ? GetParent()->GetBackgroundColour() : CardBg();
    gc->SetPen(*wxTRANSPARENT_PEN);
    gc->SetBrush(wxBrush(behind));
    gc->DrawRectangle(0, 0, sz.x, sz.y);

    const double radius = FromDIP(16);
    gc->SetBrush(wxBrush(CardBg()));
    gc->DrawRoundedRectangle(0, 0, sz.x, sz.y + radius, radius);

    // Hairline that separates the strip from the video below.
    gc->SetPen(wxPen(Border(), 1));
    gc->StrokeLine(0, sz.y - 0.5, sz.x, sz.y - 0.5);

    if (m_live) {
        const wxString live = _L("LIVE");

        wxFont badge = GetFont();
        badge.SetWeight(wxFONTWEIGHT_SEMIBOLD); // kit LIVE label is weight 600
        double pt = 11.0;
#ifndef __APPLE__
        pt = pt * 4.0 / 5.0;
#endif
        badge.SetFractionalPointSize(pt);
        gc->SetFont(badge, Glyph());

        wxDouble tw = 0, th = 0;
        gc->GetTextExtent(live, &tw, &th);

        const double padX  = FromDIP(9);
        const double dotR  = FromDIP(7) / 2.0; // kit dot is 7x7px
        const double gap   = FromDIP(6);
        const double pillH = FromDIP(22);
        const double pillX = FromDIP(14);
        const double pillY = (sz.y - pillH) / 2.0;
        const double pillW = padX + dotR * 2.0 + gap + tw + padX;

        // A faint live-red tint in normal themes, so the badge reads as the one
        // live indicator rather than another grey block; the current system
        // button surface in Windows high contrast.
        const wxColour badge_bg = HighContrastActive()
                                      ? wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE)
                                      : wxColour(MD3::Viewport::live.Red(), MD3::Viewport::live.Green(),
                                                 MD3::Viewport::live.Blue(), 41);
        gc->SetBrush(wxBrush(badge_bg));
        gc->DrawRoundedRectangle(pillX, pillY, pillW, pillH, pillH / 2.0);

        const double dotCx = pillX + padX + dotR;
        const double dotCy = pillY + pillH / 2.0;
        const double op    = 0.45 + 0.55 * (0.5 + 0.5 * std::cos(m_phase));
        const int    alpha = std::clamp(static_cast<int>(op * 255.0 + 0.5), 0, 255);
        const wxColour live_col = HighContrastActive()
                                      ? wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT)
                                      : MD3::Viewport::live;
        gc->SetBrush(wxBrush(wxColour(live_col.Red(), live_col.Green(), live_col.Blue(),
                                      HighContrastActive() ? 255 : alpha)));
        gc->DrawEllipse(dotCx - dotR, dotCy - dotR, dotR * 2.0, dotR * 2.0);

        gc->DrawText(live, pillX + padX + dotR * 2.0 + gap, pillY + (pillH - th) / 2.0);

        const int pad = static_cast<int>(FromDIP(2));
        m_dot_rect    = wxRect(static_cast<int>(dotCx - dotR) - pad, static_cast<int>(dotCy - dotR) - pad,
                               static_cast<int>(dotR * 2.0) + 2 * pad, static_cast<int>(dotR * 2.0) + 2 * pad);
    } else {
        m_dot_rect = wxRect();
    }
}

}} // namespace Slic3r::GUI
