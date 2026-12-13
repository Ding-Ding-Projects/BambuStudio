#pragma once

#include "DeviceCore/DevManager.h"
#include "FeatureServices/SurfaceRegistry.hpp"
#include "GUI_App.hpp"
#include "I18N.hpp"
#include "Widgets/Button.hpp"
#include "Widgets/Label.hpp"
#include "Widgets/MD3DialogChrome.hpp"
#include "Widgets/MD3ScrolledWindow.hpp"
#include "Widgets/MD3Tokens.hpp"
#include "Widgets/MaterialIcon.hpp"
#include "Widgets/TextInput.hpp"
#include <wx/dialog.h>
#include <wx/display.h>
#include <wx/sizer.h>
#ifdef __WXMSW__
#include <wx/msw/wrapwin.h>
#endif

namespace Slic3r::GUI {

// Deliberately separate from ConnectPrinterDialog. Only the saved identifier
// returns to the caller. No probe or login runs in the modal event loop.
class QuickAddPrinterDialog final : public wxDialog
{
public:
    explicit QuickAddPrinterDialog(wxWindow *parent)
        : wxDialog(parent, wxID_ANY, _L("Quick add printer"), wxDefaultPosition, wxDefaultSize, wxBORDER_NONE)
    {
        const bool dark = wxGetApp().dark_mode();
        const auto area = wxDisplay(parent).GetClientArea();
        const int width = std::min(FromDIP(440), area.width - FromDIP(16));
        m_wrap = width - FromDIP(84);
        SetBackgroundColour(MD3::Glass::dialogGround(dark));
        auto *root = new wxBoxSizer(wxVERTICAL);
        root->Add(new MD3DialogCaption(this, GetTitle()), 0, wxEXPAND);
        m_body = new MD3ScrolledWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL | wxTAB_TRAVERSAL);
        m_body->SetScrollRate(0, FromDIP(12));
        m_body->SetBackgroundColour(GetBackgroundColour());
        auto *card = new StaticBox(m_body);
        card->SetCornerRadius(FromDIP(18));
        card->SetBackgroundColor(MD3::Glass::dialogCard(dark));
        card->SetBorderColor(MD3::Glass::dialogEdge(dark));
        auto *form = new wxBoxSizer(wxVERTICAL);
        auto *model = new Label(card, "Bambu Lab H2C");
        model->SetFont(Label::Head_14);
        model->SetForegroundColour(StateColor::semantic(MD3::Role::Primary));
        form->Add(model, 0, wxBOTTOM, FromDIP(4));
        auto *intro = new Label(card, _L("Find the IP address and access code in Network settings on the printer. Saving does not connect or print."));
        intro->Wrap(m_wrap);
        form->Add(intro, 0, wxEXPAND);
        auto field = [&](const wxString &title, bool sensitive = false) {
            auto *label = new Label(card, title);
            label->Wrap(m_wrap);
            form->Add(label, 0, wxEXPAND | wxTOP, FromDIP(12));
            auto *row = new wxBoxSizer(wxHORIZONTAL);
            auto *input = new TextInput(card, wxEmptyString, "", "", wxDefaultPosition, wxDefaultSize,
                                        sensitive ? wxTE_PASSWORD : 0);
            input->SetMinSize(wxSize(FromDIP(92), FromDIP(42)));
            row->Add(input, 1, wxEXPAND);
            auto *edit = input->GetTextCtrl();
            edit->SetName(title);
            // Allow overlong pastes to reach validation, never silently trim a code.
            edit->SetMaxLength(256);
            edit->Bind(wxEVT_TEXT_ENTER, [this](wxCommandEvent &) { save(); });
            if (sensitive) {
                FeatureServices::SurfaceRegistry::instance().register_sensitive(input);
                FeatureServices::SurfaceRegistry::instance().register_sensitive(edit);
                m_code = edit;
                m_visibility = icon(card, row, MaterialIcon::Visibility, _L("Show access code"));
                m_visibility->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { mask(!m_masked); });
                auto *clear = icon(card, row, MaterialIcon::Close, _L("Clear access code"));
                clear->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) {
                    m_code->ChangeValue(wxEmptyString);
                    mask(true);
                    m_code->SetFocus();
                });
                mask(true);
            }
            form->Add(row, 0, wxEXPAND | wxTOP, FromDIP(4));
            return edit;
        };
        m_name = field(_L("Printer name (optional)"));
        m_address = field(_L("Printer IP address"));
        m_serial = field(_L("Serial number"));
        field(_L("Access code"), true);
        auto *padding = new wxBoxSizer(wxVERTICAL);
        padding->Add(form, 0, wxEXPAND | wxALL, FromDIP(16));
        card->SetSizer(padding);
        auto *content = new wxBoxSizer(wxVERTICAL);
        content->Add(card, 0, wxEXPAND | wxALL, FromDIP(12));
        m_body->SetSizer(content);
        root->Add(m_body, 1, wxEXPAND);
        m_error = new Label(this, wxEmptyString);
        m_error->SetForegroundColour(StateColor::semantic(MD3::Role::Error));
        m_error->Hide();
        root->Add(m_error, 0, wxEXPAND | wxLEFT | wxRIGHT, FromDIP(20));
        auto *actions = new wxBoxSizer(wxHORIZONTAL);
        actions->AddStretchSpacer();
        auto *cancel = new Button(this, _L("Cancel"));
        cancel->SetVariant(Button::Variant::Text);
        cancel->SetGlyph(MaterialIcon::Close);
        cancel->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { EndModal(wxID_CANCEL); });
        actions->Add(cancel, 0, wxRIGHT, FromDIP(8));
        auto *submit = new Button(this, _L("Save"));
        submit->SetVariant(Button::Variant::Filled);
        submit->SetGlyph(MaterialIcon::Save);
        submit->Bind(wxEVT_BUTTON, [this](wxCommandEvent &) { save(); });
        actions->Add(submit);
        root->Add(actions, 0, wxEXPAND | wxALL, FromDIP(12));
        SetSizer(root);
        SetClientSize(width, std::min(area.height - FromDIP(24), content->CalcMin().y + FromDIP(136)));
        Layout();
        m_body->FitInside();
        MD3DialogCaption::FinishChrome(this);
        CentreOnParent();
        Bind(wxEVT_CHAR_HOOK, [this](wxKeyEvent &event) {
            if (event.GetKeyCode() == WXK_ESCAPE) EndModal(wxID_CANCEL);
            else event.Skip();
        });
        m_address->SetFocus();
    }

    ~QuickAddPrinterDialog() override { m_code->ChangeValue(wxEmptyString); }
    const std::string &saved_serial() const { return m_saved; }

private:
    Button *icon(wxWindow *parent, wxSizer *row, uint32_t glyph, const wxString &title)
    {
        auto *button = new Button(parent, wxEmptyString);
        button->SetIconButton(Button::IconShape::Square, FromDIP(44));
        button->SetGlyph(glyph);
        button->SetName(title);
        button->SetToolTip(title);
        row->Add(button, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(4));
        return button;
    }

    void mask(bool hidden)
    {
        // TextInput strips alignment bits that overlap wxTE_PASSWORD. Verify
        // the actual EDIT control before accepting input, even on first use.
#ifdef __WXMSW__
        auto hwnd = static_cast<HWND>(m_code->GetHWND());
        ::SendMessageW(hwnd, EM_SETPASSWORDCHAR, hidden ? 0x25CF : 0, 0);
        m_masked = ::SendMessageW(hwnd, EM_GETPASSWORDCHAR, 0, 0) != 0;
        if (hidden && !m_masked) {
            m_code->ChangeValue(wxEmptyString);
            m_code->Disable();
            m_visibility->Disable();
            return;
        }
        m_code->Refresh();
#else
        m_masked = m_code->HasFlag(wxTE_PASSWORD);
        m_code->Enable(m_masked);
        m_visibility->Disable();
#endif
        const auto title = m_masked ? _L("Show access code") : _L("Hide access code");
        m_visibility->SetGlyph(m_masked ? MaterialIcon::Visibility : MaterialIcon::VisibilityOff);
        m_visibility->SetName(title);
        m_visibility->SetToolTip(title);
    }

    void invalid(wxTextCtrl *field, const wxString &reason)
    {
        m_error->SetLabelText(reason);
        m_error->Wrap(m_wrap);
        m_error->Show();
        Layout();
        m_body->FitInside();
        field->SetFocus();
        m_body->RevealChild(field);
    }

    void save()
    {
        mask(true);
        auto *manager = wxGetApp().getDeviceManager();
        if (!manager || !m_code->IsEnabled()) {
            invalid(m_address, _L("Secure printer storage is unavailable. Nothing was added."));
            return;
        }
        const auto serial = m_serial->GetValue().Trim().Trim(false).Upper().ToStdString(wxConvUTF8);
        using Result = DeviceManager::QuickAddLanResult;
        const auto result = manager->save_quick_add_lan(m_address->GetValue().Trim().Trim(false).ToStdString(wxConvUTF8),
            serial, m_code->GetValue().ToStdString(wxConvUTF8), "H2C", m_name->GetValue().Trim().Trim(false).ToStdString(wxConvUTF8));
        switch (result) {
        case Result::Saved:
            m_saved = serial;
            m_code->ChangeValue(wxEmptyString);
            EndModal(wxID_OK);
            return;
        case Result::InvalidAddress:
            return invalid(m_address, _L("Enter a private IPv4 address on your local network."));
        case Result::InvalidSerial:
        case Result::UnsupportedModel:
            return invalid(m_serial, _L("Enter the H2C serial number starting with 31B (15 or 18 characters)."));
        case Result::InvalidName:
            return invalid(m_name, _L("Use a shorter printer name without control characters."));
        case Result::InvalidAccessCode:
            return invalid(m_code, _L("Enter the eight letters or digits shown on the printer."));
        case Result::AlreadySaved:
            return invalid(m_serial, _L("This printer is already saved. Select it from the printer list."));
        case Result::StorageUnavailable:
            return invalid(m_address, _L("Secure printer storage is unavailable. Nothing was added."));
        }
    }

    MD3ScrolledWindow *m_body{};
    wxTextCtrl *m_name{}, *m_address{}, *m_serial{}, *m_code{};
    Button *m_visibility{};
    Label *m_error{};
    int m_wrap{};
    bool m_masked{true};
    std::string m_saved;
};

} // namespace Slic3r::GUI
