#pragma once

#include "ProfileCopy.hpp"
#include "I18N.hpp"
#include "GUI_Init.hpp"

#include <nlohmann/json.hpp>
#include <boost/interprocess/sync/file_lock.hpp>
#include <boost/interprocess/sync/scoped_lock.hpp>
#include <memory>
#include <wx/config.h>
#include <wx/msgdlg.h>

namespace Slic3r::GUI::ProfileLocation {
using Path = std::filesystem::path;
struct State {
    std::string active, previous, pending;
    bool restore = false;
};

inline State read(wxConfig &config)
{
    wxString raw;
    if (!config.Read("ProfileLocationV1", &raw)) return {};
    const auto value = nlohmann::json::parse(raw.ToStdString(wxConvUTF8));
    return {value.at("active").get<std::string>(), value.at("previous").get<std::string>(),
            value.at("pending").get<std::string>(), value.at("restore").get<bool>()};
}

inline void write(wxConfig &config, const State &state)
{
    nlohmann::json value = {{"active",state.active}, {"previous",state.previous},
                            {"pending",state.pending}, {"restore",state.restore}};
    if (!config.Write("ProfileLocationV1", wxString::FromUTF8(value.dump())) || !config.Flush())
        throw std::runtime_error("Could not persist the profile location.");
}

inline std::string startup(const std::string &fallback, const wxString &name)
{
    // Keep the lock outside the data tree. All managed-profile instances hold a
    // shared lock for their lifetime; only a solitary startup may switch.
    const auto lock_path = std::filesystem::u8path(fallback + ".profile-location.lock");
    std::filesystem::create_directories(lock_path.parent_path());
    { std::ofstream out(lock_path, std::ios::app); if (!out) throw std::runtime_error("Profile lock unavailable."); }
    using Lock = boost::interprocess::file_lock;
    static std::unique_ptr<Lock> lifetime_lock;
    lifetime_lock = std::make_unique<Lock>(lock_path.string().c_str());
    boost::interprocess::scoped_lock<Lock> writer(*lifetime_lock, boost::interprocess::try_to_lock);
    if (!writer.owns()) lifetime_lock->lock_sharable();
    wxConfig config(name + "-ProfileLocation");
    auto state = read(config);
    const auto source = std::filesystem::u8path(state.active.empty() ? fallback : state.active);
    if (writer.owns() && !state.pending.empty()) {
        try {
            auto target = std::filesystem::u8path(state.pending);
            if (state.restore) {
                ProfileCopy::check_local(target);
                if (!std::filesystem::is_directory(target) ||
                    (state.pending != fallback && state.pending != state.previous))
                    throw std::runtime_error("The saved recovery location is unavailable.");
            } else {
                ProfileCopy::verified_copy(source, target);
            }
            State next{target.u8string(), source.u8string(), {}, false};
            write(config, next);
            state = next;
        } catch (const std::exception &e) {
            state.pending.clear();
            state.restore = false;
            write(config, state);
            startup_message(_L("Profile switch did not finish. The original folder is still selected. Any partial copy was retained.") +
                         "\n" + wxString::FromUTF8(e.what()), _L("Profile folder"), wxOK | wxICON_WARNING);
        }
    }
    if (writer.owns()) {
        writer.unlock();
        lifetime_lock->lock_sharable();
        state = read(config);
    }
    const auto selected = state.active.empty() ? fallback : state.active;
    if (!state.active.empty() && !std::filesystem::is_directory(std::filesystem::u8path(selected))) {
        if (startup_message(_L("The selected profile is unavailable. Return to the default folder? Cancel to close."),
                         _L("Profile folder"), wxOK | wxCANCEL | wxICON_WARNING) != wxOK)
            throw std::runtime_error("Selected profile unavailable.");
        write(config, {});
        return fallback;
    }
    return selected;
}

inline void queue(const wxString &name, const std::string &path, bool restore)
{
    wxConfig config(name + "-ProfileLocation");
    auto state = read(config);
    state.pending = path;
    state.restore = restore;
    write(config, state);
}
}
