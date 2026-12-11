// Rules for installing the Bambu network plug-in without asking.
#include "src/slic3r/GUI/NetworkPlugin/PluginAutoInstall.hpp"
#include "src/slic3r/GUI/NetworkPlugin/PluginAutoInstall.cpp"

#include <cstdio>
#include <cstdlib>
#include <string>

using namespace Slic3r::GUI::PluginAutoInstall;

static int failures = 0;
#define CHECK(x)                                                         \
    do {                                                                 \
        if (!(x)) {                                                      \
            std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x); \
            ++failures;                                                  \
        }                                                                \
    } while (0)

int main()
{
    // The setting: on unless turned off.
    CHECK(enabled(""));
    CHECK(enabled("true"));
    CHECK(enabled("1"));
    CHECK(!enabled("false"));
    CHECK(!enabled("0"));

    Inputs base;
    CHECK(decide(base) == Decision::Start);

    // Nothing to do when the plug-in is ready, already installing, or in the G-code viewer.
    { Inputs in = base; in.plugin_ready = true; CHECK(decide(in) == Decision::Skip); }
    { Inputs in = base; in.running = true; in.user_asked = true; CHECK(decide(in) == Decision::Skip); }
    { Inputs in = base; in.gcode_viewer = true; in.user_asked = true; CHECK(decide(in) == Decision::Skip); }

    // Setting off: never on its own; a click gets the old dialog.
    { Inputs in = base; in.enabled = false; CHECK(decide(in) == Decision::Skip); }
    { Inputs in = base; in.enabled = false; in.user_asked = true; CHECK(decide(in) == Decision::AskInDialog); }

    // After a failed try: no new download until the user asks.
    { Inputs in = base; in.failed_once = true; CHECK(decide(in) == Decision::Skip); }
    { Inputs in = base; in.failed_once = true; in.user_asked = true; CHECK(decide(in) == Decision::Start); }

    // Progress repaints in 10 percent steps, always at the start and at 100.
    CHECK(should_report(-1, 0));
    CHECK(!should_report(0, 5));
    CHECK(should_report(5, 10));
    CHECK(!should_report(10, 19));
    CHECK(should_report(19, 31));
    CHECK(should_report(90, 100));
    CHECK(!should_report(100, 100));
    CHECK(should_report(95, 140));
    CHECK(clamp_percent(-3) == 0);
    CHECK(clamp_percent(250) == 100);

    // Every stage has words, and the failures say what happened.
    for (Stage s : {Stage::Downloading, Stage::Installing, Stage::Done, Stage::DownloadFailed, Stage::InstallFailed, Stage::Cancelled})
        CHECK(!message(s).empty());
    CHECK(std::string(message(Stage::DownloadFailed)).find("could not be downloaded") != std::string::npos);

    if (failures) return EXIT_FAILURE;
    std::puts("network plug-in rules: all checks passed");
    return EXIT_SUCCESS;
}
