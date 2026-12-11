#include "GlassBridge.hpp"

#include <algorithm>
#include <cctype>

#include <nlohmann/json.hpp>

namespace Slic3r::GUI::GlassWeb {

namespace {

using nlohmann::json;

bool word(std::string_view s, std::size_t limit, bool underscore)
{
    if (s.size() > limit) return false;
    return std::all_of(s.begin(), s.end(), [underscore](char c) {
        return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || (underscore && c == '_');
    });
}

std::string lower(std::string_view s)
{
    std::string out(s);
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    return out;
}

} // namespace

std::optional<Message> parse(std::string_view text, const std::vector<std::string_view> &allowed)
{
    if (text.empty() || text.size() > kMessageLimit) return std::nullopt;
    json j = json::parse(text.begin(), text.end(), nullptr, false);
    if (j.is_discarded() || !j.is_object()) return std::nullopt;

    const auto command = j.find("command");
    if (command == j.end() || !command->is_string()) return std::nullopt;
    Message m;
    m.command = command->get<std::string>();
    if (std::find(allowed.begin(), allowed.end(), std::string_view(m.command)) == allowed.end()) return std::nullopt;

    if (const auto id = j.find("id"); id != j.end()) {
        if (!id->is_string()) return std::nullopt;
        m.id = id->get<std::string>();
        if (!word(m.id, kIdLimit, false)) return std::nullopt;
    }
    if (const auto delta = j.find("delta"); delta != j.end()) {
        if (!delta->is_number_integer()) return std::nullopt;
        const auto d = delta->get<long long>();
        if (d < -1 || d > 1) return std::nullopt;
        m.delta = int(d);
    }
    if (const auto value = j.find("value"); value != j.end()) {
        if (!value->is_string()) return std::nullopt;
        m.value = value->get<std::string>();
        if (!word(m.value, kValueLimit, true)) return std::nullopt;
    }
    return m;
}

bool allowed_navigation(std::string_view url)
{
    const std::string u = lower(url);
    if (u.rfind("file:", 0) != 0) return false;
    if (u.find("..") != std::string::npos || u.find("%2e") != std::string::npos || u.find('\\') != std::string::npos ||
        u.find("%5c") != std::string::npos)
        return false;
    return u.find("/web/glass/") != std::string::npos;
}

bool valid_page(std::string_view page)
{
    constexpr std::string_view ext = ".html";
    if (page.size() <= ext.size() || page.size() > 64 || page.substr(page.size() - ext.size()) != ext) return false;
    return word(page.substr(0, page.size() - ext.size()), 64, false);
}

std::string receive_script(std::string_view state_json)
{
    // Parse and dump again: whatever came in, what goes out is one JSON value
    // in plain ASCII.
    json j = json::parse(state_json.begin(), state_json.end(), nullptr, false);
    if (j.is_discarded()) j = json::object();
    return "window.glassReceive&&window.glassReceive(" + j.dump(-1, ' ', true, json::error_handler_t::replace) + ");";
}

bool enabled(std::string_view stored) { return stored != "0"; }

std::string to_json(const LocalToolsView &view)
{
    json j;
    j["theme"]       = view.theme == "dark" ? "dark" : "light";
    j["filter"]      = view.filter;
    j["reorder"]     = view.reorder;
    j["activity_on"] = view.activity_on;
    j["chips"]       = json::array();
    for (const Chip &c : view.chips) j["chips"].push_back({{"id", c.id}, {"label", c.label}, {"on", c.on}});
    j["cards"] = json::array();
    for (const Card &c : view.cards)
        j["cards"].push_back({{"id", c.id},
                              {"glyph", c.glyph},
                              {"title", c.title},
                              {"summary", c.summary},
                              {"where", c.where},
                              {"keywords", c.keywords},
                              {"status", c.status},
                              {"reason", c.reason},
                              {"is_new", c.is_new},
                              {"pinned", c.pinned},
                              {"first", c.first},
                              {"last", c.last}});
    j["order"] = view.order;
    j["activity"] = json::array();
    for (const ActivityRow &a : view.activity) j["activity"].push_back({{"glyph", a.glyph}, {"text", a.text}, {"meta", a.meta}, {"bad", a.bad}});
    j["strings"] = json::object();
    for (const auto &[key, text] : view.strings) j["strings"][key] = text;
    return j.dump(-1, ' ', false, json::error_handler_t::replace);
}

const std::vector<std::string_view> &local_tools_commands()
{
    static const std::vector<std::string_view> commands = {"ready", "open",    "pin",   "move",        "filter",
                                                           "refresh", "history", "every", "changelog", "activity-on",
                                                           "classic"};
    return commands;
}

} // namespace Slic3r::GUI::GlassWeb
