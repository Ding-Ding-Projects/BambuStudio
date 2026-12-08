#include "LubricateRoutine.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <map>
#include <set>
#include <sstream>
#include <vector>

namespace Slic3r {

namespace {

// Distance kept from every edge of the bed and from the nozzle, in mm.
constexpr double edge_margin   = 5.;
constexpr double z_near_nozzle = 5.;
// Bed and toolhead speeds (mm/min). Every stroke runs as one smooth move.
constexpr int z_feed  = 1200;
constexpr int xy_feed = 12000;
constexpr int cycles  = 2;
std::string fmt(double v)
{
    std::ostringstream out;
    out.setf(std::ios::fixed);
    out.precision(2);
    out << v;
    return out.str();
}

// One queued note on all three buzzer channels, the same line shape as the start
// tune of the Bambu Lab profiles. A rest queues silence of the same shape, so the
// rhythm of the tune survives.
std::string note(const LubricateNote &event)
{
    const std::string d = std::to_string(event.ticks);
    if (event.midi == 0) {
        return "M1006 A0 B" + d + " L0 C0 D" + d + " M0 E0 F" + d + " N0\n";
    }
    const std::string n = std::to_string(event.midi - 23);
    return "M1006 A" + n + " B" + d + " L99 C" + n + " D" + d + " M99 E" + n + " F" + d + " N99\n";
}

// The whole tune as one block: start the buffer once, queue every note, then play
// it and wait, exactly like the start tune in the Bambu Lab profiles. Queuing one
// note with a wait before every bed segment broke the tune into separate beeps and
// made the bed stop and start between segments.
std::string tune_block(const std::vector<LubricateNote> &notes)
{
    if (notes.empty())
        return std::string();
    std::string out = "M1006 S1\n";
    // Short jingles play twice; a whole song (20 notes or more) plays once.
    const int repeats = notes.size() >= 20 ? 1 : 2;
    for (int phrase = 0; phrase < repeats; ++phrase)
        for (const auto &event : notes)
            out += note(event);
    out += "M1006 W\n";
    return out;
}

bool is_full_homing_line(const std::string &line)
{
    // G28 followed by the end of the line, a space, a comment or axis letters;
    // G28.140 and the like are calibration commands, not homing.
    size_t start = line.find_first_not_of(" \t");
    if (start == std::string::npos || line.compare(start, 3, "G28") != 0)
        return false;
    const size_t next = start + 3;
    return next == line.size() || line[next] == ' ' || line[next] == '\t' || line[next] == ';' || line[next] == '\r';
}

} // namespace

const std::vector<LubricateMelody> &lubricate_melodies()
{
    // Explicit MIDI pitches and centisecond durations retain the score across both print paths.
    static const std::vector<LubricateMelody> melodies{
        // The beeper of a reversing truck: beep, pause, beep.
        {"truck_backup", "Truck backing up", {{71, 30}, {0, 45}, {71, 30}, {0, 45}, {71, 30}, {0, 45}, {71, 30}, {0, 45}}},
        {"two_tone_siren", "Two-tone siren", {{69, 30}, {64, 30}, {69, 30}, {64, 30}, {69, 30}, {64, 30}}},
        {"rising_chirp", "Rising chirp", {{60, 12}, {64, 12}, {67, 12}, {72, 24}, {0, 18}, {60, 12}, {64, 12}, {67, 12}, {72, 24}}},
        // Beethoven, Symphony No. 9 (public domain).
        {"ode_to_joy", "Ode to Joy", {{64, 40}, {64, 40}, {65, 40}, {67, 40}, {67, 40}, {65, 40}, {64, 40}, {62, 40}, {60, 40}, {60, 40}, {62, 40}, {64, 40}, {64, 60}, {62, 20}, {62, 80}}},
        // Traditional (public domain).
        // The whole song: both verses of the refrain and the middle phrase twice.
        {"twinkle", "Twinkle, Twinkle, Little Star", {{60, 40}, {60, 40}, {67, 40}, {67, 40}, {69, 40}, {69, 40}, {67, 80},
          {65, 40}, {65, 40}, {64, 40}, {64, 40}, {62, 40}, {62, 40}, {60, 80},
          {67, 40}, {67, 40}, {65, 40}, {65, 40}, {64, 40}, {64, 40}, {62, 80},
          {67, 40}, {67, 40}, {65, 40}, {65, 40}, {64, 40}, {64, 40}, {62, 80},
          {60, 40}, {60, 40}, {67, 40}, {67, 40}, {69, 40}, {69, 40}, {67, 80},
          {65, 40}, {65, 40}, {64, 40}, {64, 40}, {62, 40}, {62, 40}, {60, 80}}},
        // Christmas carols, traditional (public domain).
        {"jingle_bells", "Jingle Bells", {{64, 25}, {64, 25}, {64, 50}, {64, 25}, {64, 25}, {64, 50}, {64, 25}, {67, 25}, {60, 37}, {62, 12}, {64, 100}, {65, 25}, {65, 25}, {65, 37}, {65, 12}, {65, 25}, {64, 25}, {64, 25}, {64, 12}, {64, 12}, {64, 25}, {62, 25}, {62, 25}, {64, 25}, {62, 50}, {67, 50}, {64, 25}, {64, 25}, {64, 50}, {64, 25}, {64, 25}, {64, 50}, {64, 25}, {67, 25}, {60, 37}, {62, 12}, {64, 100}, {65, 25}, {65, 25}, {65, 37}, {65, 12}, {65, 25}, {64, 25}, {64, 25}, {64, 12}, {64, 12}, {67, 25}, {67, 25}, {65, 25}, {62, 25}, {60, 100}}},
        {"merry_christmas", "We Wish You a Merry Christmas", {{62, 30}, {67, 30}, {67, 15}, {69, 15}, {67, 15}, {66, 15}, {64, 30}, {60, 30}, {64, 30}, {69, 30}, {69, 15}, {71, 15}, {69, 15}, {67, 15}, {66, 30}, {62, 30}, {66, 30}, {71, 30}, {71, 15}, {72, 15}, {71, 15}, {69, 15}, {67, 30}, {64, 30}, {62, 15}, {62, 15}, {64, 30}, {69, 30}, {66, 30}, {67, 60}}},
        {"deck_the_halls", "Deck the Halls", {{67, 37}, {65, 12}, {64, 25}, {62, 25}, {60, 25}, {62, 25}, {64, 25}, {60, 25}, {62, 12}, {64, 12}, {65, 12}, {62, 12}, {64, 37}, {62, 12}, {60, 25}, {59, 25}, {60, 50}, {67, 37}, {65, 12}, {64, 25}, {62, 25}, {60, 25}, {62, 25}, {64, 25}, {60, 25}, {62, 12}, {64, 12}, {65, 12}, {62, 12}, {64, 37}, {62, 12}, {60, 25}, {59, 25}, {60, 50}}},
        {"silent_night", "Silent Night", {{67, 45}, {69, 15}, {67, 30}, {64, 90}, {67, 45}, {69, 15}, {67, 30}, {64, 90}, {74, 60}, {74, 30}, {71, 90}, {72, 60}, {72, 30}, {67, 90}, {69, 60}, {69, 30}, {72, 45}, {71, 15}, {69, 30}, {67, 45}, {69, 15}, {67, 30}, {64, 90}, {69, 60}, {69, 30}, {72, 45}, {71, 15}, {69, 30}, {67, 45}, {69, 15}, {67, 30}, {64, 90}, {74, 60}, {74, 30}, {77, 45}, {74, 15}, {71, 30}, {72, 90}, {76, 90}, {72, 45}, {67, 15}, {64, 30}, {67, 45}, {65, 15}, {62, 30}, {60, 120}}},
        {"joy_to_the_world", "Joy to the World", {{72, 50}, {71, 37}, {69, 12}, {67, 75}, {65, 25}, {64, 50}, {62, 50}, {60, 75}, {67, 25}, {69, 75}, {69, 25}, {71, 75}, {71, 25}, {72, 100}}},
        {"o_christmas_tree", "O Christmas Tree", {{62, 25}, {67, 37}, {67, 12}, {67, 50}, {69, 25}, {71, 37}, {71, 12}, {71, 50}, {71, 25}, {69, 25}, {71, 25}, {72, 50}, {66, 50}, {69, 50}, {67, 50}}},
        {"good_king_wenceslas", "Good King Wenceslas", {{67, 25}, {67, 25}, {67, 25}, {69, 25}, {67, 25}, {67, 25}, {62, 50}, {64, 25}, {62, 25}, {64, 25}, {66, 25}, {67, 50}, {67, 50}}},
        // Beethoven, Bagatelle No. 25 (public domain).
        {"fur_elise", "Fur Elise", {{76, 20}, {75, 20}, {76, 20}, {75, 20}, {76, 20}, {71, 20}, {74, 20}, {72, 20}, {69, 60}}},
        // The Westminster Quarters (public domain).
        {"westminster", "Westminster chimes", {{64, 55}, {60, 55}, {62, 55}, {55, 110}, {0, 55}, {55, 55}, {62, 55}, {64, 55}, {60, 110}}},
        {"copper_sunrise", "Copper sunrise", {{60, 24}, {64, 36}, {67, 18}, {71, 42}, {72, 24}, {67, 36}, {64, 18}, {62, 72}}},
        {"lantern_walk", "Lantern walk", {{62, 36}, {65, 18}, {69, 42}, {65, 24}, {67, 36}, {64, 18}, {62, 42}, {57, 72}}},
        {"glass_elevator", "Glass elevator", {{64, 18}, {67, 42}, {71, 24}, {74, 36}, {71, 18}, {76, 42}, {74, 24}, {67, 72}}},
        {"river_ferry", "River ferry", {{55, 42}, {62, 24}, {59, 36}, {64, 18}, {62, 42}, {57, 24}, {59, 36}, {55, 72}}},
        {"paper_kite", "Paper kite", {{67, 24}, {69, 36}, {72, 18}, {76, 42}, {74, 24}, {71, 36}, {69, 18}, {67, 72}}},
        {"midnight_shuttle", "Midnight shuttle", {{57, 36}, {60, 18}, {64, 42}, {63, 24}, {64, 36}, {67, 18}, {60, 42}, {57, 72}}},
        {"brass_buttons", "Brass buttons", {{65, 18}, {65, 42}, {60, 24}, {67, 36}, {69, 18}, {67, 42}, {64, 24}, {65, 72}}},
        {"orbit_bells", "Orbit bells", {{72, 42}, {67, 24}, {74, 36}, {69, 18}, {76, 42}, {71, 24}, {79, 36}, {72, 72}}},
        {"pocket_waltz", "Pocket waltz", {{60, 24}, {67, 36}, {64, 18}, {62, 42}, {69, 24}, {65, 36}, {64, 18}, {60, 42}, {67, 72}}},
        {"rain_on_glass", "Rain on glass", {{76, 36}, {72, 18}, {69, 42}, {74, 24}, {71, 36}, {67, 18}, {64, 42}, {69, 72}}},
        {"marble_steps", "Marble steps", {{55, 18}, {59, 42}, {62, 24}, {60, 36}, {64, 18}, {67, 42}, {65, 24}, {62, 72}}},
        {"harbor_lights", "Harbor lights", {{62, 42}, {69, 24}, {67, 36}, {65, 18}, {62, 42}, {64, 24}, {60, 36}, {57, 72}}},
        {"sunlit_arcade", "Sunlit arcade", {{64, 24}, {71, 36}, {76, 18}, {74, 42}, {67, 24}, {72, 36}, {71, 18}, {64, 72}}},
        {"painted_wheel", "Painted wheel", {{69, 36}, {72, 18}, {76, 42}, {72, 24}, {74, 36}, {69, 18}, {65, 42}, {67, 72}}},
        {"clockwork_swing", "Clockwork swing", {{60, 18}, {63, 42}, {67, 24}, {70, 36}, {69, 18}, {65, 42}, {63, 24}, {60, 72}}},
        {"blue_comet", "Blue comet", {{71, 42}, {74, 24}, {78, 36}, {81, 18}, {78, 42}, {76, 24}, {73, 36}, {71, 72}}},
        {"garden_gate", "Garden gate", {{65, 24}, {69, 36}, {72, 18}, {69, 42}, {67, 24}, {62, 36}, {64, 18}, {65, 72}}},
        {"snow_lantern", "Snow lantern", {{74, 36}, {69, 18}, {65, 42}, {67, 24}, {72, 36}, {71, 18}, {67, 42}, {62, 72}}},
        {"beacon_call", "Beacon call", {{67, 18}, {72, 42}, {67, 24}, {74, 36}, {67, 18}, {76, 42}, {74, 24}, {72, 72}}},
        {"ribbon_reel", "Ribbon reel", {{62, 42}, {65, 24}, {67, 36}, {69, 18}, {72, 42}, {69, 24}, {67, 36}, {65, 18}, {62, 72}}},
        {"cinder_glow", "Cinder glow", {{55, 24}, {58, 36}, {62, 18}, {65, 42}, {63, 24}, {62, 36}, {58, 18}, {55, 72}}},
        {"cloud_staircase", "Cloud staircase", {{60, 36}, {62, 18}, {65, 42}, {69, 24}, {67, 36}, {71, 18}, {74, 42}, {72, 72}}},
        {"amber_oven", "Amber oven", {{60, 18}, {64, 42}, {67, 24}, {72, 36}, {71, 18}, {67, 42}, {64, 24}, {60, 72}}},
        {"chamber_bloom", "Chamber bloom", {{55, 42}, {62, 24}, {67, 36}, {69, 18}, {74, 42}, {69, 24}, {67, 36}, {62, 72}}},
        {"spool_dance", "Spool dance", {{72, 24}, {67, 36}, {69, 18}, {64, 42}, {67, 24}, {62, 36}, {64, 18}, {60, 72}}},
        {"silent", "Silent", {}},
    };
    return melodies;
}

const LubricateMelody &lubricate_melody(const std::string &id)
{
    for (const LubricateMelody &m : lubricate_melodies())
        if (id == m.id)
            return m;
    return lubricate_melodies().front();
}

std::string start_melody_gcode(const std::string &melody_id)
{
    const LubricateMelody &melody = lubricate_melody(melody_id);
    if (melody.notes.empty())
        return std::string();
    return "; start melody: " + std::string(melody.id) + "\nM17\nM400 S1\n" + tune_block(melody.notes);
}

const std::vector<PrintPhase> &print_phases()
{
    // Claim codes are the stage numbers the Bambu Lab start G-code announces with
    // `M1002 gcode_claim_action : N` before each preparation step.
    static const std::vector<PrintPhase> phases{
        {"start", "Print start", "", {}},
        {"lubricate", "Lubricate mode", "", {}},
        {"homing", "Homing", "silent", {13}},
        {"detection", "Bed and hotend detection", "silent", {11, 72, 73, 74, 75}},
        {"bed_heating", "Bed heating", "amber_oven", {2}},
        {"hotend_heating", "Hotend heating", "silent", {7}},
        {"chamber_heating", "Chamber heating", "chamber_bloom", {}},
        {"filament", "Filament load and ink dispense", "spool_dance", {4}},
        {"nozzle_calibration", "Nozzle offset calibration", "silent", {39, 54}},
        {"flow_calibration", "Dynamic flow calibration", "silent", {8}},
        {"nozzle_cleaning", "Nozzle cleaning", "silent", {14, 49}},
        {"bed_leveling", "Bed leveling", "silent", {1}},
        {"vibration", "Vibration and motor noise calibration", "silent", {3, 25}},
        {"print_begin", "First layer begins", "silent", {0}},
    };
    return phases;
}

std::map<std::string, std::string> parse_phase_melodies(const std::string &text)
{
    std::map<std::string, std::string> out;
    std::istringstream in(text);
    std::string pair;
    while (std::getline(in, pair, ';')) {
        const size_t eq = pair.find('=');
        if (eq == std::string::npos || eq == 0 || eq + 1 == pair.size()) continue;
        out[pair.substr(0, eq)] = pair.substr(eq + 1);
    }
    return out;
}

std::string serialize_phase_melodies(const std::map<std::string, std::string> &choices)
{
    std::string out;
    for (const PrintPhase &phase : print_phases()) {
        const auto it = choices.find(phase.id);
        if (it == choices.end() || it->second.empty()) continue;
        if (!out.empty()) out += ';';
        out += std::string(phase.id) + "=" + it->second;
    }
    return out;
}

std::string phase_melody_id(const PhaseMelodyContext &context, const std::string &phase_id)
{
    const auto choices = parse_phase_melodies(context.phase_melodies);
    const auto it = choices.find(phase_id);
    if (it != choices.end()) return lubricate_melody(it->second).id;
    // Unchosen phases keep the behaviour from before per-phase melodies: the lubricate
    // melody plays at the start (or during lubricate mode) and the three phase cues
    // follow it, so a silent lubricate melody keeps the whole print quiet.
    const bool quiet = context.lubricate_melody == "silent";
    if (phase_id == "lubricate") return lubricate_melody(context.lubricate_melody).id;
    if (phase_id == "start") return context.lubricate_mode ? std::string("silent") : lubricate_melody(context.lubricate_melody).id;
    for (const PrintPhase &phase : print_phases())
        if (phase_id == phase.id) return quiet ? std::string("silent") : std::string(phase.default_melody);
    return "silent";
}

std::string add_print_phase_cues(const std::string &gcode, bool include_heaters)
{
    PhaseMelodyContext context;
    context.lubricate_melody = "truck_backup";
    return add_print_phase_cues(gcode, include_heaters, context);
}

std::string add_print_phase_cues(const std::string &gcode, bool include_heaters, const PhaseMelodyContext &context)
{
    std::map<std::string, std::string> chosen;
    for (const PrintPhase &phase : print_phases()) chosen[phase.id] = phase_melody_id(context, phase.id);
    std::istringstream input(gcode);
    std::string output, line;
    std::set<std::string> played;
    bool loading = false;
    while (std::getline(input, line)) {
        std::istringstream fields(line.substr(0, line.find(';')));
        std::string command, arg;
        fields >> command;
        const bool heat_bed = command == "M140" || command == "M190";
        const bool heat_chamber = command == "M141" || command == "M191";
        const bool heat_hotend = command == "M109";
        bool positive = false;
        int claim = -1;
        if (command == "M1002") {
            std::string word, colon;
            if (fields >> word && word == "gcode_claim_action" && fields >> colon && colon == ":" && fields >> arg) {
                char *end = nullptr;
                const long value = std::strtol(arg.c_str(), &end, 10);
                if (end != arg.c_str() && *end == 0) claim = int(value);
            }
        } else {
            while (fields >> arg) {
                if (arg[0] != 'S') continue;
                char *end = nullptr;
                const double value = std::strtod(arg.c_str() + 1, &end);
                positive = end != arg.c_str() + 1 && *end == 0 && value > 0;
                if (command == "M620" && end != arg.c_str() + 1 && std::string(end) == "A")
                    loading = true;
            }
        }
        if (command == "M621") loading = false;
        std::string phase;
        if (include_heaters && heat_bed && positive) phase = "bed_heating";
        else if (include_heaters && heat_chamber && positive) phase = "chamber_heating";
        else if (include_heaters && heat_hotend && positive) phase = "hotend_heating";
        else if (claim >= 0 && include_heaters) {
            for (const PrintPhase &p : print_phases())
                if (std::find(p.claims.begin(), p.claims.end(), claim) != p.claims.end()) { phase = p.id; break; }
        }
        bool filament = false;
        if (loading && command.size() > 1 && command[0] == 'T' &&
            command.find_first_not_of("0123456789", 1) == std::string::npos &&
            std::strtol(command.c_str() + 1, nullptr, 10) < 255) {
            phase = "filament";
            filament = true;
            loading = false;
        }
        // Each preparation phase plays once; the filament cue plays at every load.
        std::string tune;
        if (!phase.empty() && (filament || played.insert(phase).second)) {
            if (filament) played.insert(phase);
            tune = tune_block(lubricate_melody(chosen[phase]).notes);
        }
        const bool blocking = command == "M190" || command == "M191" || command == "M109" || (!command.empty() && command[0] == 'T');
        if (!tune.empty() && blocking) output += tune;
        output += line + "\n";
        if (!tune.empty() && !blocking) output += tune;
    }
    return output;
}

bool has_creator_melody(const std::string &gcode)
{
    const size_t start = gcode.find(";===== melody start =====");
    return start != std::string::npos && gcode.find(";===== melody end =====", start) != std::string::npos;
}

std::string without_vendor_melody(const std::string &gcode, bool finish)
{
    const std::string marker = finish ? "printerfinishsound" : "printerstartsound";
    bool armed = false;
    size_t sequence = std::string::npos;
    for (size_t pos = 0; pos < gcode.size();) {
        const size_t newline = gcode.find('\n', pos);
        const size_t next = newline == std::string::npos ? gcode.size() : newline + 1;
        std::string line = gcode.substr(pos, next - pos);
        const size_t first = line.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            line.erase(0, first);
            if (line.front() == ';') {
                if (sequence == std::string::npos) {
                    line.erase(std::remove_if(line.begin(), line.end(), [](char c) {
                        return c == ';' || c == '=' || c == ' ' || c == '\t' || c == '\r' || c == '\n';
                    }), line.end());
                    armed = line == marker || (!finish && line == "startprintersound");
                }
            } else {
                const size_t comment = line.find(';');
                if (comment != std::string::npos) line.erase(comment);
                line.erase(line.find_last_not_of(" \t\r\n") + 1);
                if (sequence != std::string::npos) {
                    if (line == "M1006 W") return gcode.substr(0, sequence) + gcode.substr(next);
                    if (line.compare(0, 6, "M1006 ") != 0) {
                        sequence = std::string::npos;
                        armed = false;
                    }
                } else if (armed && line == "M1006 S1") {
                    sequence = pos;
                } else if (line != "M17" && line != "M400 S1" && line.compare(0, 5, "M104 ") != 0) {
                    armed = false;
                }
            }
        }
        pos = next;
    }
    return gcode;
}

std::string apply_print_start_melody(const std::string &gcode, const std::string &melody_id)
{
    const std::string prepared = without_vendor_melody(gcode, false);
    if (has_creator_melody(prepared)) {
        // The creator appends its block to the preset. Play that trailing block
        // before preparation and homing, including for previously saved presets.
        const size_t begin = prepared.find(";===== melody start =====");
        const std::string end_marker = ";===== melody end =====";
        const size_t end = prepared.find(end_marker, begin) + end_marker.size();
        if (prepared.find_first_not_of(" \t\r\n", end) == std::string::npos) {
            std::string block = prepared.substr(begin);
            if (block.back() != '\n') block += '\n';
            return block + prepared.substr(0, begin);
        }
        return prepared;
    }
    return start_melody_gcode(melody_id) + prepared;
}

std::string lubricate_routine_gcode(const LubricateArea &area, const std::string &rehome)
{
    const double x0 = area.min_x + edge_margin, x1 = area.max_x - edge_margin;
    const double y0 = area.min_y + edge_margin, y1 = area.max_y - edge_margin;
    const double z0 = z_near_nozzle, z1 = std::max(z0, area.max_z - edge_margin);

    std::ostringstream out;
    out << ";===== lubricate mode: full travel of every axis =====\n";
    if (x1 <= x0 || y1 <= y0) {
        out << "; lubricate mode skipped: the printable area is too small\n";
        return out.str();
    }
    const LubricateMelody &melody = lubricate_melody(area.melody);
    const std::string      tune   = area.buzzer ? tune_block(melody.notes) : std::string();
    out << "; lubricate melody: " << melody.id << "\n";
    out << "G90\n";
    out << "G1 Z" << fmt(z0) << " F" << z_feed << "\n";
    for (int c = 0; c < cycles; ++c) {
        // The tune plays while the machine stands still, then every stroke runs in one move.
        out << tune;
        // Bed: all the way down and back up.
        out << "G1 Z" << fmt(z1) << " F" << z_feed << "\n";
        out << "G1 Z" << fmt(z0) << " F" << z_feed << "\n";
        // Toolhead: the whole length of X and of Y, then both diagonals.
        out << "G1 X" << fmt(x0) << " Y" << fmt(y0) << " F" << xy_feed << "\n";
        out << "G1 X" << fmt(x1) << "\n";
        out << "G1 X" << fmt(x0) << "\n";
        out << "G1 Y" << fmt(y1) << "\n";
        out << "G1 Y" << fmt(y0) << "\n";
        out << "G1 X" << fmt(x1) << " Y" << fmt(y1) << "\n";
        out << "G1 X" << fmt(x0) << " Y" << fmt(y0) << "\n";
        out << "G1 X" << fmt(x1) << " Y" << fmt(y0) << "\n";
        out << "G1 X" << fmt(x0) << " Y" << fmt(y1) << "\n";
        out << "M400\n";
    }
    if (rehome.empty())
        out << "G28 ; home again after lubricate mode\n";
    else if (rehome.find('\n') != std::string::npos)
        out << rehome; // several lines, already commented and terminated
    else
        out << rehome << " ; home again after lubricate mode\n";
    out << ";===== lubricate mode end =====\n";
    return out.str();
}

std::string insert_lubricate_routine(const std::string &start_gcode, const LubricateArea &area)
{
    std::vector<std::string> lines;
    std::istringstream       in(start_gcode);
    for (std::string line; std::getline(in, line);)
        lines.push_back(line);

    // M622 ... M623 is a firmware conditional on Bambu Lab printers (the H2C start
    // G-code homes with `G28 R` inside one that only runs when bed leveling is
    // skipped), so a homing line inside it may never run and is not a place to start.
    int last_home = -1;
    int conditional_depth = 0;
    for (int i = 0; i < int(lines.size()); ++i) {
        const std::string &line  = lines[i];
        const size_t       start = line.find_first_not_of(" \t");
        if (start != std::string::npos && line.compare(start, 4, "M622") == 0)
            ++conditional_depth;
        else if (start != std::string::npos && line.compare(start, 4, "M623") == 0)
            conditional_depth = std::max(0, conditional_depth - 1);
        else if (conditional_depth == 0 && is_full_homing_line(line))
            last_home = i;
    }

    if (last_home < 0)
        return "G28 ; home before lubricate mode\n" + lubricate_routine_gcode(area) + start_gcode;

    // A line without its comment, its trailing blanks and its indentation.
    auto code_of = [](std::string line) {
        const size_t comment = line.find(';');
        if (comment != std::string::npos)
            line.erase(comment);
        while (!line.empty() && (line.back() == ' ' || line.back() == '\t' || line.back() == '\r'))
            line.pop_back();
        const size_t start = line.find_first_not_of(" \t");
        return start == std::string::npos ? std::string() : line.substr(start);
    };
    std::string rehome       = code_of(lines[last_home]);
    int         insert_after = last_home;

    // The H2C homes Z inside `M1009 Q1 L1` ... `M1009 Q1 L0`. The command is not
    // documented, so the routine does not run inside that window: it goes after
    // the closing line, and homing again repeats the same window.
    auto nearby_code = [&](int from, int step) {
        for (int i = from + step; i >= 0 && i < int(lines.size()) && std::abs(i - from) <= 8; i += step)
            if (!code_of(lines[i]).empty())
                return i;
        return -1;
    };
    const int close = nearby_code(last_home, 1);
    if (close >= 0 && code_of(lines[close]).rfind("M1009", 0) == 0) {
        int open = -1;
        for (int i = last_home - 1; i >= 0 && last_home - i <= 8; --i)
            if (code_of(lines[i]).rfind("M1009", 0) == 0) {
                open = i;
                break;
            }
        if (open >= 0) {
            // Repeat the whole window, not only its homing line: inside it the start
            // G-code lowers the bed and parks the toolhead over the bed before homing Z,
            // and homing Z from the corner where the routine ends misses the bed.
            rehome.clear();
            for (int i = open; i <= close; ++i) {
                const std::string code = code_of(lines[i]);
                if (code.empty())
                    continue;
                rehome += code;
                rehome += i == last_home ? " ; home again after lubricate mode\n" : "\n";
            }
            insert_after = close;
        }
    }

    std::string result;
    for (int i = 0; i < int(lines.size()); ++i) {
        result += lines[i];
        result += '\n';
        if (i == insert_after)
            result += lubricate_routine_gcode(area, rehome);
    }
    if (!start_gcode.empty() && start_gcode.back() != '\n' && !result.empty())
        result.pop_back();
    return result;
}

} // namespace Slic3r
