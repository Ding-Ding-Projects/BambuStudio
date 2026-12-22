// Standalone assertions for src/libslic3r/GCode/LubricateRoutine.cpp: where the
// lubricate routine goes in every Bambu Lab start G-code template, the H2C
// homing window it must stay out of, and the moves and notes it writes. Build
// without NDEBUG (this file undefines it) and run it from the repository root:
//   g++ -std=c++17 -I. tests/lubricate_routine_test.cpp -o lrt && ./lrt
// tests/lubricate_routine.test.mjs compiles and runs it.
#undef NDEBUG
#include "../src/libslic3r/GCode/PrintMelodyCatalog.cpp"
#include "../src/libslic3r/GCode/LubricateRoutine.cpp"
#include "../src/slic3r/GUI/Melody/MelodyModel.hpp"
#include <cassert>
#include <cstdio>
#include <sstream>
#include <vector>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <string>

using namespace Slic3r;
static int assertions = 0;
#define CHECK(expr) do { assert(expr); ++assertions; } while (0)

// The machine_start_gcode string of a template file, unescaped. Enough JSON for
// these files: \n, \t, \", \\ and \/.
static std::string template_gcode(const std::filesystem::path &file, const std::string &field)
{
    std::ifstream in(file, std::ios::binary);
    const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    const size_t key = text.find("\"" + field + "\"");
    if (key == std::string::npos) return std::string();
    size_t i = text.find('"', text.find(':', key)) + 1;
    std::string out;
    for (; i < text.size() && text[i] != '"'; ++i) {
        if (text[i] != '\\') { out += text[i]; continue; }
        const char c = text[++i];
        out += c == 'n' ? '\n' : c == 't' ? '\t' : c;
    }
    return out;
}

static size_t line_of(const std::string &text, const std::string &what, size_t from = 0)
{
    const size_t at = text.find(what, from);
    return at == std::string::npos ? std::string::npos : size_t(std::count(text.begin(), text.begin() + at, '\n'));
}

static LubricateArea h2c_area()
{
    LubricateArea area;
    area.max_x  = 325;
    area.max_y  = 320;
    area.max_z  = 325;
    area.buzzer = true;
    return area;
}

static void h2c_assertions(const std::string &start)
{
    const std::string out = insert_lubricate_routine(start, h2c_area());
    const size_t routine  = line_of(out, ";===== lubricate mode: full travel of every axis =====");
    const size_t open     = line_of(out, "M1009 Q1 L1");
    const size_t home     = line_of(out, "G28 Z P0 T250");
    const size_t close    = line_of(out, "M1009 Q1 L0");
    const size_t end      = line_of(out, ";===== first homing end =====");
    CHECK(routine != std::string::npos);
    // The printer's own homing window closes before the routine starts...
    CHECK(open < home && home < close && close < routine && routine < end);
    // ...and the routine homes again inside the same window before the rest of the start.
    const size_t reopen  = line_of(out, "M1009 Q1 L1", out.find("; lubricate melody"));
    const size_t rehome  = line_of(out, "G28 Z P0 T250 ; home again after lubricate mode");
    const size_t reclose = line_of(out, "M1009 Q1 L0", out.find("home again after lubricate mode"));
    const size_t done    = line_of(out, ";===== lubricate mode end =====");
    CHECK(routine < reopen && reopen < rehome && rehome + 1 == reclose && reclose + 1 == done && done < end);
    // The bed moves with a beep before each segment, the toolhead covers X, Y and both diagonals.
    CHECK(out.find("G90\nG1 X175 Y160 F30000\nG28 Z P0 T250 ; home again after lubricate mode") != std::string::npos);
    CHECK(out.find("G1 Z5.00 F1200") != std::string::npos);
    CHECK(out.find("G1 Z320.00 F1200") != std::string::npos);
    CHECK(out.find("M1006 A48 B30 L99 C48 D30 M99 E48 F30 N99") != std::string::npos);
    CHECK(out.find("G1 X320.00 Y315.00") != std::string::npos);
    // Nothing of the template is lost, and no homing window is left open.
    CHECK(out.size() > start.size());
    size_t opens = 0, closes = 0;
    for (size_t at = out.find("M1009 Q1 L1"); at != std::string::npos; at = out.find("M1009 Q1 L1", at + 1)) ++opens;
    for (size_t at = out.find("M1009 Q1 L0"); at != std::string::npos; at = out.find("M1009 Q1 L0", at + 1)) ++closes;
    CHECK(opens == closes);
}

static void catalog_assertions()
{
    const std::set<std::string> stages{"start", "lubricate", "homing", "detection", "bed_heating", "hotend_heating",
        "chamber_heating", "filament", "nozzle_calibration", "flow_calibration", "nozzle_cleaning",
        "bed_leveling", "vibration", "prime_line", "print_begin", "first_layer_complete", "planned_pause",
        "material_change", "print_finish"};
    const std::set<std::string> seasons{"spring", "summer", "autumn", "winter"};
    std::set<std::string> ids, titles, sounds, actual_stages, actual_seasons, seasonal_scores;
    std::map<std::vector<int>, std::string> pitch_owners;
    for (const auto &phase : print_phases()) actual_stages.insert(phase.id);
    CHECK(actual_stages == stages);
    for (const auto &score : lubricate_melodies()) {
        CHECK(ids.insert(score.id).second);
        CHECK(titles.insert(score.name).second);
        const bool silent = std::string(score.id) == "silent";
        CHECK(score.notes.empty() == silent);
        for (const auto &stage : stages)
            CHECK(is_phase_melody(stage, score.id) == (silent || stage == score.phase_id));
        if (silent) continue;
        CHECK(stages.count(score.phase_id) == 1);
        CHECK(std::string(score.theme_id) == "classic" || seasons.count(score.theme_id) == 1);
        std::vector<int> intervals;
        int first_pitch = 0, previous_pitch = 0;
        for (const auto &note : score.notes) {
            CHECK(note.midi == 0 || (note.midi >= 24 && note.midi <= 95));
            CHECK(note.ticks > 0 && note.ticks <= 255);
            // Re-timing, adding rests or transposing a phrase does not give it a new stage owner.
            if (note.midi == 0 || note.midi == previous_pitch) continue;
            if (first_pitch == 0) first_pitch = note.midi;
            intervals.push_back(note.midi - first_pitch);
            previous_pitch = note.midi;
        }
        CHECK(!intervals.empty());
        const auto owner = pitch_owners.emplace(intervals, score.phase_id);
        CHECK(owner.second || owner.first->second == score.phase_id);
        // Compare the actual commands, excluding the name comment. Renaming an identical score cannot pass.
        CHECK(sounds.insert(tune_block(score.notes)).second);
        if (score.theme_pick) CHECK(seasonal_scores.insert(score.id).second);
    }
    CHECK(sounds.size() >= 283);
    const auto &twinkle = lubricate_melody("twinkle");
    CHECK(twinkle.childrens_song);
    CHECK(std::any_of(twinkle.alternate_names.begin(), twinkle.alternate_names.end(),
                      [](const char *name) { return std::string(name) == "ABC Song"; }));
    CHECK(std::count_if(lubricate_melodies().begin(), lubricate_melodies().end(),
                        [](const auto &score) { return score.childrens_song; }) >= 30);
    for (const auto &theme : melody_themes()) {
        CHECK(actual_seasons.insert(theme.id).second);
        const auto choices = melody_theme_choices(theme.id);
        CHECK(choices.size() == stages.size());
        const auto saved = serialize_phase_melodies(choices);
        CHECK(parse_phase_melodies(saved) == choices);
        const PhaseMelodyContext context{"silent", true, saved};
        CHECK(resolved_phase_melodies(context) == choices);
        for (const auto &stage : stages) {
            CHECK(choices.count(stage) == 1);
            const auto &id = choices.at(stage);
            CHECK(is_phase_melody(stage, id));
            CHECK(phase_melody_id(context, stage) == id);
            CHECK(seasonal_scores.erase(id) == 1);
            CHECK(std::string(lubricate_melody(id).theme_id) == theme.id);
        }
        // Exercise the same score encoders used by the slicer on real stage commands.
        const std::string bed = tune_block(lubricate_melody(choices.at("bed_heating")).notes);
        const std::string lubrication = tune_block(lubricate_melody(choices.at("lubricate")).notes);
        auto area = h2c_area();
        area.melody = phase_melody_id(context, "lubricate");
        const auto routine = lubricate_routine_gcode(area);
        CHECK(routine.find(lubrication) != std::string::npos && routine.find(bed) == std::string::npos);
        CHECK(add_print_phase_cues("M140 S60\nM190 S60\n", true, context) == "M140 S60\n" + bed + "M190 S60\n");
        CHECK(apply_print_start_melody("G28\n", choices.at("start")) == start_melody_gcode(choices.at("start")) + "G28\n");
    }
    CHECK(actual_seasons == seasons && seasonal_scores.empty());
    CHECK(melody_theme_choices("unknown").empty());
    CHECK(start_melody_gcode("unknown").empty());
    CHECK(!is_phase_melody("missing", "silent"));
    CHECK(phase_melody_id({"truck_backup", false, ""}, "start") == "copper_sunrise");
    CHECK(phase_melody_id({"twinkle", false, ""}, "start") == "twinkle");
    CHECK(phase_melody_id({"twinkle", false, ""}, "lubricate") == "truck_backup");
    const PhaseMelodyContext old{"amber_oven", false, "lubricate=amber_oven;bed_heating=amber_oven;homing=unknown;lost=truck_backup"};
    CHECK(phase_melody_id(old, "lubricate") == "truck_backup");
    CHECK(phase_melody_id(old, "bed_heating") == "amber_oven");
    CHECK(phase_melody_id(old, "homing") == "westminster");
    CHECK(serialize_phase_melodies(parse_phase_melodies(old.phase_melodies)) == "bed_heating=amber_oven");
    CHECK(serialize_phase_melodies({{"lubricate","amber_oven"}, {"bed_heating","truck_backup"}}).empty());
    CHECK(phase_melody_id({"silent", false, "bed_heating=cinder_glow"}, "bed_heating") == "cinder_glow");
    CHECK(phase_melody_id({"truck_backup", true, "lubricate=silent"}, "lubricate") == "silent");
}

static void plain_assertions()
{
    // Without a homing window the routine follows the last homing line, as before.
    const std::string start = "M17\nG28 ; home\nM104 S200\n";
    const std::string out = insert_lubricate_routine(start, h2c_area());
    CHECK(out.rfind("M17\nG28 ; home\n;===== lubricate mode", 0) == 0);
    CHECK(out.find("M400\nG28 ; home again after lubricate mode\n;===== lubricate mode end =====\nM104 S200\n") != std::string::npos);

    // A conditional homing line is skipped.
    const std::string conditional = "G28 X\nM622 J0\n    G28 R\nM623\nM104 S200\n";
    const std::string out2 = insert_lubricate_routine(conditional, h2c_area());
    CHECK(out2.rfind("G28 X\n;===== lubricate mode", 0) == 0);

    // No homing at all: the routine homes first.
    const std::string out3 = insert_lubricate_routine("M104 S200\n", h2c_area());
    CHECK(out3.rfind("G28 ; home before lubricate mode\n", 0) == 0);
}

// The homing tune plays at every real home of a start G-code, not only at the
// one the homing stage claim announces, and never inside an `M1009 L1` window.
static void westminster_assertions()
{
    // The full-hour Westminster Quarters: all four phrases, in order, played once.
    const std::vector<int> expected{60, 64, 62, 55, 60, 62, 64, 60, 64, 60, 62, 55, 55, 62, 64, 60};
    const auto &score = lubricate_melody("westminster");
    std::vector<int> pitches;
    int ticks = 0;
    for (const auto &event : score.notes) {
        if (event.midi > 0) pitches.push_back(event.midi);
        ticks += event.ticks;
    }
    CHECK(pitches == expected);
    CHECK(phase_melody_id({"truck_backup", false, ""}, "homing") == "westminster");
    // One note command for each event: nothing repeats.
    const std::string tune = tune_block(score.notes);
    size_t events = 0;
    for (size_t at = tune.find("M1006 A"); at != std::string::npos; at = tune.find("M1006 A", at + 1)) ++events;
    CHECK(events == score.notes.size());
    CHECK(ticks == 1320);
    // Lubricate on the Device page homes before and after the routine; both homes get the tune.
    LubricateArea area;
    area.min_x = 0; area.min_y = 0; area.max_x = 300; area.max_y = 300; area.max_z = 300;
    area.buzzer = true;
    const std::string manual = "G28\n" + lubricate_routine_gcode(area);
    const auto count = [](const std::string &text, const std::string &part) {
        size_t n = 0;
        for (size_t at = text.find(part); at != std::string::npos; at = text.find(part, at + part.size())) ++n;
        return n;
    };
    const std::string cued = add_print_phase_cues(manual, true, {"truck_backup", true, ""});
    CHECK(count(manual, "\nG28") + 1 == 2);
    CHECK(count(cued, tune + "G28") == 2);
    CHECK(cued.size() == manual.size() + 2 * tune.size());
    // The two-phrase version stays available as its own homing tune.
    CHECK(is_phase_melody("homing", "westminster_short"));
    CHECK(std::string(lubricate_melody("westminster_short").name) == "Westminster chimes (Short Version)");
    CHECK(phase_melody_id({"truck_backup", false, "homing=westminster_short"}, "homing") == "westminster_short");
    CHECK(lubricate_melody("westminster_short").notes.size() == 9);
}

static void homing_assertions(const std::string &start)
{
    const PhaseMelodyContext context{"truck_backup", false, ""};
    const std::string tune = tune_block(lubricate_melody(phase_melody_id(context, "homing")).notes);
    const std::string out = add_print_phase_cues(start, true, context);
    auto code = [](const std::string &line) {
        std::string c = line.substr(0, line.find(';'));
        c.erase(0, c.find_first_not_of(" \t"));
        return c;
    };
    auto command = [&](const std::string &line) { std::istringstream f(code(line)); std::string c; f >> c; return c; };
    // Homes in the template: one tune for each home outside a window, one for each window that homes.
    size_t expected = 0;
    bool open = false, window_homes = false;
    std::istringstream in(start);
    for (std::string line; std::getline(in, line);) {
        const std::string c = command(line);
        if (c == "M1009" && code(line).find("L1") != std::string::npos) { open = true; window_homes = false; }
        else if (c == "M1009" && code(line).find("L0") != std::string::npos) { if (window_homes) ++expected; open = false; }
        else if (c == "G28") { if (open) window_homes = true; else ++expected; }
    }
    size_t played = 0;
    for (size_t at = out.find(tune); at != std::string::npos; at = out.find(tune, at + tune.size())) ++played;
    CHECK(played == expected);
    // Each tune comes straight before a home or before the window it opens, never inside a window.
    std::istringstream lines(out);
    std::vector<std::string> all;
    for (std::string line; std::getline(lines, line);) all.push_back(line);
    open = false;
    for (size_t i = 0; i < all.size(); ++i) {
        const std::string c = command(all[i]);
        if (c == "M1009") open = code(all[i]).find("L1") != std::string::npos;
        if (c == "M1006" && code(all[i]).rfind("M1006 S1", 0) == 0 && i > 0 && out.find(tune) != std::string::npos)
            CHECK(!open);
    }
    // The homing claim on its own no longer plays the tune; the home after it does.
    CHECK(add_print_phase_cues("M1002 gcode_claim_action : 13\n", true, context).find(tune) == std::string::npos);
    CHECK(add_print_phase_cues("M1002 gcode_claim_action : 13\nG28 X\nG28 Z\n", true, context) ==
        "M1002 gcode_claim_action : 13\n" + tune + "G28 X\n" + tune + "G28 Z\n");
    // Calibration commands that share the letters are not homes, and tool change G-code plays no homing tune.
    CHECK(add_print_phase_cues("G28.140 S0\nG28.14 R0\n", true, context) == "G28.140 S0\nG28.14 R0\n");
    CHECK(add_print_phase_cues("G28\n", false, context) == "G28\n");
    CHECK(add_print_phase_cues("M1009 Q1 L1\nG91\nG28 Z P0 T250\nM1009 Q1 L0\n", true, context) ==
        tune + "M1009 Q1 L1\nG91\nG28 Z P0 T250\nM1009 Q1 L0\n");
}

static void additional_stage_assertions()
{
    const PhaseMelodyContext defaults{"truck_backup", false, ""};
    const PhaseMelodyContext selected{"truck_backup", false,
        "first_layer_complete=first_layer_tap;planned_pause=pause_double_tap;"
        "material_change=material_handoff;print_finish=finish_final_bar"};
    const PhaseMelodyContext silent{"truck_backup", false,
        "first_layer_complete=silent;planned_pause=silent;material_change=silent;print_finish=silent"};
    CHECK(print_phase_cue(defaults, "first_layer_complete") == print_phase_cue(selected, "first_layer_complete"));
    CHECK(print_phase_cue(silent, "first_layer_complete").empty());
    CHECK(print_phase_cue(selected, "first_layer_complete") ==
        "; print melody: first_layer_complete\n" + tune_block(lubricate_melody("first_layer_tap").notes));

    const std::string pause = "G90\n  M400 U1 ; pause\nM117 resumed";
    CHECK(apply_planned_pause_melody(pause, selected) ==
        "G90\nM400\n" + print_phase_cue(selected, "planned_pause") + "  M400 U1 ; pause\nM117 resumed");
    CHECK(apply_planned_pause_melody(pause, silent) == pause);
    CHECK(apply_planned_pause_melody(";M400 U1\nM400 S1\n", selected) == ";M400 U1\nM400 S1\n");

    const std::string before_tool = "M620 S3A H0\n";
    const std::string after_tool = "T3 H0\nM621 S3A\n";
    const std::string material = print_phase_cue(selected, "material_change");
    const std::string legacy = tune_block(lubricate_melody("spool_dance").notes);
    CHECK(add_print_phase_cues(before_tool + after_tool, false, selected, 3) ==
        before_tool + material + after_tool);
    CHECK(add_print_phase_cues(before_tool + after_tool + before_tool + after_tool, false, selected, 3) ==
        before_tool + material + after_tool + before_tool + after_tool);
    CHECK(add_print_phase_cues(before_tool + after_tool, true, selected) == before_tool + legacy + after_tool);
    CHECK(add_print_phase_cues(before_tool + after_tool, false, defaults, 3) == before_tool + material + after_tool);
    CHECK(add_print_phase_cues(before_tool + after_tool, false, {"silent", false, ""}, 3) == before_tool + after_tool);
    CHECK(add_print_phase_cues(before_tool + after_tool, false, {"truck_backup", false, "filament=spool_dance"}, 3) ==
        before_tool + material + after_tool);
    CHECK(add_print_phase_cues(before_tool + after_tool, false, silent, 3) == before_tool + after_tool);
    CHECK(add_print_phase_cues("M620 S3A\nT255\nM621 S3A\nT3\n", false, selected, 3) ==
        "M620 S3A\nT255\nM621 S3A\nT3\n");
    CHECK(add_print_phase_cues("M620 M\nT3\n", false, selected, 3) == "M620 M\nT3\n");

    const std::string finish_start = "M104 S0\n;=====printer finish sound=====\nM17\nM400 S1\n";
    const std::string vendor = "M1006 S1\nM1006 A20 B7\nM1006 W\n";
    const std::string finish_end = "M400\nM18\n";
    const std::string finish = finish_start + vendor + finish_end;
    CHECK(apply_print_finish_melody(finish, defaults) == finish);
    CHECK(apply_print_finish_melody(finish_end, defaults) == apply_print_finish_melody(finish_end, selected));
    CHECK(apply_print_finish_melody(finish, silent) == finish_start + finish_end);
    CHECK(apply_print_finish_melody(finish, selected) == finish_start + print_phase_cue(selected, "print_finish") + finish_end);
    const std::string authored = ";===== melody start =====\nM1006 S1\nM1006 W\n;===== melody end =====\n";
    CHECK(apply_print_finish_melody(finish + authored, selected) == finish_start + finish_end + authored);
    CHECK(apply_print_finish_melody(finish + vendor, selected) == finish_start + finish_end + vendor);
    CHECK(apply_print_finish_melody(finish_end, selected) == "M400\n" + print_phase_cue(selected, "print_finish") + finish_end);
}

// Every score reaches the buzzer as written: decoding the M1006 block gives back
// each note's pitch and length, in order, at full volume on all three channels,
// with rests as silent steps of the same length. Short jingles play twice and
// whole songs once, inside one M1006 S1 ... M1006 W block.
static void score_encoding_assertions()
{
    for (const auto &score : lubricate_melodies()) {
        const std::string block = tune_block(score.notes);
        if (score.notes.empty()) { CHECK(block.empty()); continue; }
        std::istringstream lines(block);
        std::string line;
        CHECK(std::getline(lines, line) && line == "M1006 S1");
        std::vector<LubricateNote> played;
        bool closed = false;
        while (std::getline(lines, line)) {
            if (line == "M1006 W") { closed = true; break; }
            int a = -1, b = -1, l = -1, c = -1, d = -1, m = -1, e = -1, f = -1, n = -1;
            CHECK(std::sscanf(line.c_str(), "M1006 A%d B%d L%d C%d D%d M%d E%d F%d N%d", &a, &b, &l, &c, &d, &m, &e, &f, &n) == 9);
            CHECK(a == c && a == e && b == d && b == f && l == m && l == n);
            CHECK(l == (a == 0 ? 0 : 99));
            played.push_back({a == 0 ? 0 : a + 23, b});
        }
        CHECK(closed && !std::getline(lines, line));
        const size_t repeats = score.notes.size() >= 20 ? 1 : 2;
        CHECK(played.size() == score.notes.size() * repeats);
        for (size_t i = 0; i < played.size(); ++i) {
            const LubricateNote &want = score.notes[i % score.notes.size()];
            CHECK(played[i].midi == want.midi && played[i].ticks == want.ticks);
        }
    }
}

// A real start G-code with every stage at its default tune: each tune is one
// closed M1006 block holding only notes, and the prime line tune plays once,
// right after the nozzle load or purge line heading and after the nozzle has
// heated. Silent, for every stage or as the master melody, adds no sound.
static void playback_assertions(const std::string &start)
{
    const std::string out = add_print_phase_cues(start, true, {"truck_backup", false, ""});
    std::istringstream lines(out);
    std::string line;
    bool open = false;
    while (std::getline(lines, line)) {
        const std::string code = line.substr(0, line.find(';'));
        if (code.rfind("M1006 S1", 0) == 0) { CHECK(!open); open = true; }
        else if (code.rfind("M1006 W", 0) == 0) { CHECK(open); open = false; }
        else if (open) CHECK(code.rfind("M1006 A", 0) == 0);
    }
    CHECK(!open);
    const std::string prime = tune_block(lubricate_melody("prime_line_draw").notes);
    const size_t at = out.find(prime);
    CHECK(at != std::string::npos && out.find(prime, at + 1) == std::string::npos);
    const size_t heading = out.rfind('\n', at - 2) + 1;
    CHECK(out.compare(heading, 6, ";=====") == 0);
    const std::string title = out.substr(heading, at - heading);
    CHECK(title.find("load line") != std::string::npos || title.find("purge line") != std::string::npos);
    CHECK(out.rfind("M109", at) != std::string::npos);
    auto sounds = [](const std::string &gcode) {
        size_t count = 0;
        for (size_t pos = gcode.find("M1006"); pos != std::string::npos; pos = gcode.find("M1006", pos + 1)) ++count;
        return count;
    };
    std::string every_stage_silent;
    for (const PrintPhase &phase : print_phases())
        every_stage_silent += std::string(every_stage_silent.empty() ? "" : ";") + phase.id + "=silent";
    CHECK(sounds(add_print_phase_cues(start, true, {"silent", false, ""})) == sounds(start));
    CHECK(sounds(add_print_phase_cues(start, true, {"truck_backup", false, every_stage_silent})) == sounds(start));
}

int main(int argc, char **argv)
{
    const std::filesystem::path root = argc > 1 ? argv[1] : ".";
    const std::filesystem::path machines = root / "resources" / "profiles" / "BBL" / "machine";
    size_t templates = 0;
    for (const auto &entry : std::filesystem::directory_iterator(machines)) {
        const std::string name = entry.path().filename().string();
        if (name.find("template machine_end_gcode") != std::string::npos) {
            const auto end = template_gcode(entry.path(), "machine_end_gcode");
            if (end.find("M1006 S1") != std::string::npos) {
                CHECK(without_vendor_melody(end, true).find("M1006 S1") == std::string::npos);
                CHECK(without_vendor_melody(end, false) == end);
            }
        }
        if (name.find("template machine_start_gcode") == std::string::npos) continue;
        const std::string start = template_gcode(entry.path(), "machine_start_gcode");
        if (start.empty()) continue;
        ++templates;
        const std::string out = insert_lubricate_routine(start, h2c_area());
        // Every template gets exactly one routine and keeps its own text.
        CHECK(out.find(";===== lubricate mode: full travel of every axis =====") != std::string::npos);
        CHECK(out.find(";===== lubricate mode end =====") != std::string::npos);
        CHECK(out.size() > start.size());
        if (start.find("M1006 S1") != std::string::npos) {
            const auto once = apply_print_start_melody(start, "twinkle");
            const size_t begin = once.find("M1006 S1");
            CHECK(begin != std::string::npos && once.find("M1006 S1", begin + 1) == std::string::npos);
            CHECK(apply_print_start_melody(start, "silent").find("M1006 S1") == std::string::npos);
            const std::string creator = ";===== melody start =====\nM1006 S1\nM1006 W\n;===== melody end =====\n";
            const auto authored = apply_print_start_melody(start + creator, "twinkle");
            CHECK(authored == creator + without_vendor_melody(start, false));
        }
        if (name == "Bambu Lab A1 0.4 nozzle template machine_start_gcode.json") {
            Slic3r::GUI::Melody parsed;
            CHECK(Slic3r::GUI::melody_parse_gcode(start, parsed));
            const auto note = std::find_if(parsed.steps.begin(), parsed.steps.end(), [](const auto &step) {
                return step.voices[1].pitch == 60 && step.voices[1].ticks == 10;
            });
            CHECK(note != parsed.steps.end());
            CHECK(Slic3r::GUI::melody_to_gcode(parsed).find("C37 D10") != std::string::npos);
        }
        if (name.find("H2C") != std::string::npos) h2c_assertions(start);
        homing_assertions(start);
        playback_assertions(start);
    }
    CHECK(templates >= 10);
    catalog_assertions();
    score_encoding_assertions();
    additional_stage_assertions();
    westminster_assertions();
    const auto twinkle = start_melody_gcode("twinkle");
    CHECK(twinkle.find("M17\nM400 S1\nM1006 S1\n") != std::string::npos);
    CHECK(twinkle.find("M1006 A37 B40 L99") != std::string::npos);
    CHECK(twinkle.find("M1006 A44 B80 L99") != std::string::npos);
    CHECK(twinkle.find("M1006 A37 B80 L99") < twinkle.find("M1006 W"));
    // The full song, six lines of seven notes, not only its first phrase.
    size_t twinkle_notes = 0;
    for (size_t at = twinkle.find("M1006 A"); at != std::string::npos; at = twinkle.find("M1006 A", at + 1)) ++twinkle_notes;
    CHECK(twinkle_notes == 42);
    CHECK(start_melody_gcode("truck_backup").find("M1006 A0 B45 L0") != std::string::npos);
    CHECK(start_melody_gcode("silent").empty());
    const std::string finish = ";=====printer finish  sound=========\nM17\nM400 S1\nM1006 S1\nM1006 A20 B7\nM1006 W\nM18\n";
    CHECK(without_vendor_melody(finish, true) == ";=====printer finish  sound=========\nM17\nM400 S1\nM18\n");
    CHECK(without_vendor_melody(finish, false) == finish);
    const std::string older = ";=====start printer sound===\nM104 S140\nM17\nM400 S1\nM1006 S1\nM1006 L99 M99 N99\nM1006 A0 B0 C37 D10 E37 F10\nM1006 W\n";
    CHECK(without_vendor_melody(older, false) == ";=====start printer sound===\nM104 S140\nM17\nM400 S1\n");
    const std::string unrelated = ";=====printer start sound===\nM1006 S1\nG28\nM1006 W\n";
    CHECK(without_vendor_melody(unrelated, false) == unrelated);
    const std::string bed = tune_block(lubricate_melody("amber_oven").notes);
    const std::string chamber = tune_block(lubricate_melody("chamber_bloom").notes);
    const std::string spool = tune_block(lubricate_melody("spool_dance").notes);
    CHECK(bed != chamber && bed != spool && chamber != spool);
    CHECK(add_print_phase_cues("M140 S0\nM140 S60\nM190 S60\nM191 S45\n", true) ==
          "M140 S0\nM140 S60\n" + bed + "M190 S60\n" + chamber + "M191 S45\n");
    CHECK(add_print_phase_cues("M141 S45\nM141 S0\n", true) == "M141 S45\n" + chamber + "M141 S0\n");
    CHECK(add_print_phase_cues("M620 S3A\nT3\nM621 S3A\nT2\n", false, {"truck_backup", false, ""}, 3) ==
          "M620 S3A\n" + print_phase_cue({"truck_backup", false, ""}, "material_change") + "T3\nM621 S3A\nT2\n");
    CHECK(add_print_phase_cues("; M140 S60\nM620 M\nT0\nM141 S0\n", true) ==
          "; M140 S60\nM620 M\nT0\nM141 S0\n");
    {
        // Per-phase melodies: a chosen phase plays once at its claim marker, others stay quiet.
        const std::string start = "M1002 gcode_claim_action : 13\nG28\nM1002 gcode_claim_action : 8\nM1002 gcode_claim_action : 8\nM1002 gcode_claim_action : 1\n";
        PhaseMelodyContext chosen{"truck_backup", false, "flow_calibration=pocket_waltz;bed_leveling=ode_to_joy"};
        const std::string flow_tune = tune_block(lubricate_melody("pocket_waltz").notes);
        const std::string ode = tune_block(lubricate_melody("ode_to_joy").notes);
        const std::string homing_tune = tune_block(lubricate_melody("westminster").notes);
        CHECK(add_print_phase_cues(start, true, chosen) ==
              "M1002 gcode_claim_action : 13\n" + homing_tune + "G28\nM1002 gcode_claim_action : 8\n" + flow_tune +
              "M1002 gcode_claim_action : 8\nM1002 gcode_claim_action : 1\n" + ode);
        CHECK(phase_melody_id(chosen, "homing") == "westminster");
        // Every stage has a cue by default; Silent for a stage or as the master melody turns it off.
        for (const PrintPhase &phase : print_phases())
            CHECK(phase_melody_id({"truck_backup", false, ""}, phase.id) != "silent");
        CHECK(phase_melody_id({"truck_backup", false, "homing=silent"}, "homing") == "silent");
        // The prime line plays once, at its start marker, never at its end marker.
        const std::string prime = tune_block(lubricate_melody("prime_line_draw").notes);
        CHECK(add_print_phase_cues(";===== nozzle load line ====\nG1 X20\n;===== nozzle load line end ====\n;===== noozle load line ====\n", true) ==
              ";===== nozzle load line ====\n" + prime + "G1 X20\n;===== nozzle load line end ====\n;===== noozle load line ====\n");
        CHECK(add_print_phase_cues("; purge line to wipe the nozzle\n", true, {"truck_backup", false, "prime_line=silent"}) ==
              "; purge line to wipe the nozzle\n");
        CHECK(add_print_phase_cues(";===== noozle load line ====\n", false) == ";===== noozle load line ====\n");
        // A comment that only mentions the purge line is not the moment it is drawn.
        const std::string note = "; express print mode: preparation skipped except the purge line\n";
        CHECK(add_print_phase_cues(note + ";===== nozzle load line ====\nG1 X20\n", true) ==
              note + ";===== nozzle load line ====\n" + prime + "G1 X20\n");
        CHECK(phase_melody_id(chosen, "bed_heating") == "amber_oven");
        CHECK(phase_melody_id({"silent", false, ""}, "bed_heating") == "silent");
        CHECK(phase_melody_id({"truck_backup", true, ""}, "start") == "silent");
        CHECK(phase_melody_id({"truck_backup", false, "start=twinkle"}, "start") == "twinkle");
        CHECK(serialize_phase_melodies(parse_phase_melodies("bed_leveling=ode_to_joy;start=twinkle;bogus")) ==
              "start=twinkle;bed_leveling=ode_to_joy");
    }
    {
        // Christmas carols are in the library and play their scored notes.
        for (const char *id : {"jingle_bells", "merry_christmas", "deck_the_halls", "silent_night",
                               "joy_to_the_world", "o_christmas_tree", "good_king_wenceslas"}) {
            CHECK(std::string(lubricate_melody(id).id) == id);
            CHECK(!lubricate_melody(id).notes.empty());
        }
    }
    plain_assertions();
    std::cout << "lubricate routine: " << templates << " templates, " << assertions << " assertions passed\n";
    return 0;
}
