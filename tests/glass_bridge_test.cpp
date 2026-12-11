// The glass HTML pages' bridge: what a page may send and what it is sent.
#include "src/slic3r/GUI/GlassWeb/GlassBridge.cpp"

#include <cstdio>
#include <cstdlib>
#include <string>

using namespace Slic3r::GUI::GlassWeb;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); ++failures; } } while (0)

int main()
{
    const auto &cmds = local_tools_commands();

    auto m = parse(R"({"command":"pin","id":"virtual-disks"})", cmds);
    CHECK(m && m->command == "pin" && m->id == "virtual-disks" && m->delta == 0);
    m = parse(R"({"command":"move","id":"base64","delta":-1})", cmds);
    CHECK(m && m->delta == -1);
    m = parse(R"({"command":"filter","id":""})", cmds);
    CHECK(m && m->id.empty());
    m = parse(R"({"command":"activity-on","value":"on_1"})", cmds);
    CHECK(m && m->value == "on_1");
    CHECK(parse(R"({"command":"ready","extra":{"x":1}})", cmds)); // unknown fields ignored

    CHECK(!parse("", cmds));
    CHECK(!parse("not json", cmds));
    CHECK(!parse(R"(["pin"])", cmds));
    CHECK(!parse(R"({"id":"x"})", cmds));
    CHECK(!parse(R"({"command":"run_shell"})", cmds));
    CHECK(!parse(R"({"command":1})", cmds));
    CHECK(!parse(R"({"command":"open","id":"../x"})", cmds));
    CHECK(!parse(R"({"command":"open","id":"Upper"})", cmds));
    CHECK(!parse(R"({"command":"open","id":5})", cmds));
    CHECK(!parse(R"({"command":"move","id":"a","delta":2})", cmds));
    CHECK(!parse(R"({"command":"move","id":"a","delta":0.5})", cmds));
    CHECK(!parse(R"({"command":"activity-on","value":"a b"})", cmds));
    CHECK(!parse(R"({"command":"open","id":")" + std::string(kIdLimit + 1, 'a') + "\"}", cmds));
    CHECK(!parse(std::string(kMessageLimit + 1, ' '), cmds));
    CHECK(!parse(R"({"command":"pin"})", {"open"}));

    CHECK(allowed_navigation("file:///C:/Program%20Files/Bambu/resources/web/glass/local-tools.html"));
    CHECK(allowed_navigation("FILE:///opt/bs/resources/web/glass/local-tools.html#x"));
    CHECK(!allowed_navigation("https://example.com/web/glass/local-tools.html"));
    CHECK(!allowed_navigation("file:///opt/bs/resources/web/guide/index.html"));
    CHECK(!allowed_navigation("file:///opt/bs/resources/web/glass/../guide/index.html"));
    CHECK(!allowed_navigation("file:///opt/bs/resources/web/glass/%2E%2E/guide/index.html"));
    CHECK(!allowed_navigation("file:///opt/bs/resources/web/glass/..%5Cguide"));
    CHECK(!allowed_navigation("javascript:alert(1)"));
    CHECK(!allowed_navigation("about:blank"));

    CHECK(valid_page("local-tools.html"));
    CHECK(!valid_page(".html"));
    CHECK(!valid_page("../x.html"));
    CHECK(!valid_page("Local.html"));
    CHECK(!valid_page("x.htm"));

    CHECK(enabled("") && enabled("1") && !enabled("0"));

    const std::string script = receive_script(R"({"a":"caf\u00e9 \u2028 </script>"})");
    CHECK(script.rfind("window.glassReceive&&window.glassReceive(", 0) == 0);
    CHECK(script.find("\\u00e9") != std::string::npos && script.find("\\u2028") != std::string::npos);
    for (unsigned char c : script) CHECK(c < 0x80);
    CHECK(receive_script("broken{") == "window.glassReceive&&window.glassReceive({});");

    LocalToolsView view;
    view.theme  = "dark";
    view.filter = "pinned";
    view.chips.push_back({"pinned", "Pinned 2", true});
    Card card;
    card.id     = "virtual-disks";
    card.glyph  = 0xF80E;
    card.title  = "Virtual disks";
    card.status = "In the library: 3";
    card.pinned = card.first = true;
    view.cards.push_back(card);
    view.activity.push_back({0xE5D5, "Attached \"a\".vhdx", "Virtual disks  12:00", true});
    view.strings.push_back({"open", "Open"});
    const nlohmann::json j = nlohmann::json::parse(to_json(view));
    CHECK(j["theme"] == "dark" && j["filter"] == "pinned");
    CHECK(j["cards"].size() == 1 && j["cards"][0]["glyph"] == 0xF80E && j["cards"][0]["first"] == true && j["cards"][0]["last"] == false);
    CHECK(j["activity"][0]["text"] == "Attached \"a\".vhdx" && j["activity"][0]["bad"] == true);
    CHECK(j["strings"]["open"] == "Open" && j["chips"][0]["on"] == true);
    view.theme = "<script>";
    CHECK(nlohmann::json::parse(to_json(view))["theme"] == "light");

    if (failures) { std::printf("%d failed\n", failures); return 1; }
    std::printf("glass bridge: all checks passed\n");
    return 0;
}
