#ifndef slic3r_GUI_GlassWeb_GlassBridge_hpp_
#define slic3r_GUI_GlassWeb_GlassBridge_hpp_

// The wx-free half of the glass HTML pages: pages under resources/web/glass
// that draw a native panel with the BambuStudio Glass kit
// (design/bambu-studio-glass) in the system web view. The C++ side keeps the
// work and the state; the page only draws what it is sent and sends back the
// commands its controls name. This file checks what comes back and builds what
// goes out, so tests/glass_bridge_test.cpp compiles it on its own.

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace Slic3r::GUI::GlassWeb {

constexpr std::size_t kMessageLimit = 4096; // bytes of one message from a page
constexpr std::size_t kIdLimit      = 64;
constexpr std::size_t kValueLimit   = 64;
constexpr const char *kEnabledKey   = "glass_html_pages"; // AppConfig: "0" turns the pages off
constexpr const char *kFolder       = "web/glass";       // under resources_dir()

// One command from a page: {"command": "...", "id": "...", "delta": -1|0|1, "value": "..."}.
struct Message
{
    std::string command;
    std::string id;    // a feature id or a filter: a-z, 0-9 and '-' only, may be empty
    int         delta = 0;
    std::string value; // a short word: a-z, 0-9, '-' and '_' only, may be empty
};

// Nothing for text that is too long, not a JSON object, has an unknown or
// missing command, or a field outside its rules. Unknown fields are ignored.
std::optional<Message> parse(std::string_view text, const std::vector<std::string_view> &allowed);

// Only the glass folder's own files: a file: URL whose path has /web/glass/ in
// it and no ".." in any spelling. Everything else is refused.
bool allowed_navigation(std::string_view url);

// The page's file name, checked: letters, digits and '-' then ".html".
bool valid_page(std::string_view page);

// The script that hands `state_json` to the page. Non-ASCII is escaped so no
// character can end the script early.
std::string receive_script(std::string_view state_json);

// "on" unless the stored value is "0".
bool enabled(std::string_view stored);

// ---------------------------------------------------------------- Local tools

struct Chip
{
    std::string id;    // "pinned", "" for every tool, or a group id
    std::string label; // translated, with its count
    bool        on = false;
};

struct Card
{
    std::string   id;
    std::uint32_t glyph = 0; // Material Symbols code point
    std::string   title, summary, where, keywords, status, reason;
    bool          is_new = false;
    bool          pinned = false;
    bool          first  = false; // first pin: no "earlier"
    bool          last   = false; // last pin: no "later"
};

struct ActivityRow
{
    std::uint32_t glyph = 0;
    std::string   text, meta;
    bool          bad = false;
};

struct LocalToolsView
{
    std::string                                      theme = "light"; // "light" or "dark"
    std::string                                      filter;
    bool                                             reorder = false; // pinned chip on, more than one pin
    std::vector<Chip>                                chips;
    std::vector<Card>                                cards; // every tool, catalogue order
    std::vector<std::string>                         order; // the chip's tools, in its order
    bool                                             activity_on = true;
    std::vector<ActivityRow>                         activity;
    std::vector<std::pair<std::string, std::string>> strings; // key, translated text
};

std::string to_json(const LocalToolsView &view);

// The commands the Local tools page may send.
const std::vector<std::string_view> &local_tools_commands();

} // namespace Slic3r::GUI::GlassWeb

#endif // slic3r_GUI_GlassWeb_GlassBridge_hpp_
