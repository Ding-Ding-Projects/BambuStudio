#include "LubricateRoutine.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <map>
#include <set>
#include <sstream>
#include <cctype>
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

std::string start_melody_gcode(const std::string &melody_id)
{
    const LubricateMelody &melody = lubricate_melody(melody_id);
    if (melody.notes.empty())
        return std::string();
    return "; start melody: " + std::string(melody.id) + "\nM17\nM400 S1\n" + tune_block(melody.notes);
}

std::string print_phase_cue(const PhaseMelodyContext &context, const std::string &phase_id)
{
    const std::string melody_id = phase_melody_id(context, phase_id);
    const auto &melody = lubricate_melody(melody_id);
    if (melody.notes.empty())
        return {};
    return "; print melody: " + phase_id + "\n" + tune_block(melody.notes);
}

std::string add_print_phase_cues(const std::string &gcode, bool include_heaters)
{
    PhaseMelodyContext context;
    context.lubricate_melody = "truck_backup";
    return add_print_phase_cues(gcode, include_heaters, context);
}

// The start G-code marks its prime line (the nozzle load or purge line drawn before
// the first layer) with a section heading such as ";===== nozzle load line ====".
// Only a heading that begins with the name counts: an ordinary comment that
// mentions a purge line in passing (the express print mode note at the top of
// the start G-code, for one) is not the moment the line is drawn. The matching
// "... end" heading is not a start marker either.
static bool is_prime_line_marker(const std::string &line)
{
    const size_t first = line.find_first_not_of(" \t");
    if (first == std::string::npos || line[first] != ';') return false;
    const size_t name = line.find_first_not_of("=; \t", first);
    if (name == std::string::npos || line.find('=', first) != first + 1) return false;
    std::string text = line.substr(name);
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    if (text.find(" end") != std::string::npos) return false;
    for (const char *marker : {"nozzle load line", "noozle load line", "purge line", "prime line"})
        if (text.compare(0, std::char_traits<char>::length(marker), marker) == 0) return true;
    return false;
}

std::string add_print_phase_cues(const std::string &gcode, bool include_heaters, const PhaseMelodyContext &context,
    int changing_filament_id)
{
    const auto chosen = resolved_phase_melodies(context);
    std::istringstream input(gcode);
    std::string output, line;
    std::set<std::string> played;
    bool loading = false;
    int loading_filament = -1;
    size_t window_at = std::string::npos;
    bool window_tuned = false;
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
                if (command == "M620" && end != arg.c_str() + 1 && std::string(end) == "A") {
                    loading = true;
                    loading_filament = value >= 0 && value < 255 && value == int(value) ? int(value) : -1;
                }
            }
        }
        if (command == "M621") loading = false;
        std::string phase;
        if (include_heaters && heat_bed && positive) phase = "bed_heating";
        else if (include_heaters && heat_chamber && positive) phase = "chamber_heating";
        else if (include_heaters && heat_hotend && positive) phase = "hotend_heating";
        else if (claim >= 0 && include_heaters) {
            // Homing follows the homes themselves (below), not the stage claim: a start
            // G-code homes several times but claims the homing stage only once.
            for (const PrintPhase &p : print_phases())
                if (std::string(p.id) != "homing" && std::find(p.claims.begin(), p.claims.end(), claim) != p.claims.end()) { phase = p.id; break; }
        }
        // Every real home (G28 with any axes, not the G28.x calibration commands).
        const bool home = include_heaters && command == "G28";
        if (phase.empty() && home) phase = "homing";
        if (phase.empty() && include_heaters && command.empty() && is_prime_line_marker(line)) phase = "prime_line";
        bool filament = false;
        if (loading && command.size() > 1 && command[0] == 'T' &&
            command.find_first_not_of("0123456789", 1) == std::string::npos) {
            const long tool = std::strtol(command.c_str() + 1, nullptr, 10);
            if (changing_filament_id >= 0 && tool == loading_filament && tool == changing_filament_id) {
                phase = "material_change";
            } else if (changing_filament_id < 0 && tool < 255) {
                phase = "filament";
                filament = true;
            }
            if (!phase.empty()) loading = false;
        }
        // Each preparation phase plays once; the filament cue plays at every load and the
        // homing tune at every home.
        std::string tune;
        if (!phase.empty() && (filament || home || played.insert(phase).second)) {
            if (filament || home) played.insert(phase);
            tune = phase == "material_change" ? print_phase_cue(context, phase) :
                tune_block(lubricate_melody(chosen.at(phase)).notes);
        }
        // The H2C homes Z inside `M1009 Q1 L1` ... `M1009 Q1 L0`, a command that is not
        // documented, so a home inside that window plays its tune just before the window opens.
        const bool window_open  = command == "M1009" && line.find("L1") != std::string::npos;
        const bool window_close = command == "M1009" && line.find("L0") != std::string::npos;
        if (window_open) { window_at = output.size(); window_tuned = false; }
        if (home && !tune.empty() && window_at != std::string::npos) {
            if (!window_tuned) output.insert(window_at, tune);
            window_tuned = true;
            tune.clear();
        }
        const bool blocking = home || command == "M190" || command == "M191" || command == "M109" || (!command.empty() && command[0] == 'T');
        if (!tune.empty() && blocking) output += tune;
        output += line + "\n";
        if (!tune.empty() && !blocking) output += tune;
        if (window_close) window_at = std::string::npos;
    }
    return output;
}

bool has_creator_melody(const std::string &gcode)
{
    const size_t start = gcode.find(";===== melody start =====");
    return start != std::string::npos && gcode.find(";===== melody end =====", start) != std::string::npos;
}

static std::string replace_vendor_melody(const std::string &gcode, bool finish, const std::string &replacement)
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
                    if (line == "M1006 W") return gcode.substr(0, sequence) + replacement + gcode.substr(next);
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

std::string without_vendor_melody(const std::string &gcode, bool finish)
{
    return replace_vendor_melody(gcode, finish, {});
}

std::string apply_print_finish_melody(const std::string &gcode, const PhaseMelodyContext &context)
{
    const std::string without_vendor = without_vendor_melody(gcode, true);
    if (has_creator_melody(gcode))
        return without_vendor;
    // With no choice for this stage, a printer's own finish tune stays as its default;
    // a preset without one gets the catalog's default finish cue.
    if (parse_phase_melodies(context.phase_melodies).count("print_finish") == 0 && without_vendor != gcode)
        return gcode;

    // Keep separately authored sound commands, and let them take precedence.
    std::istringstream input(without_vendor);
    std::string line, command;
    while (std::getline(input, line)) {
        std::istringstream fields(line.substr(0, line.find(';')));
        if (fields >> command && command == "M1006")
            return without_vendor;
    }

    const std::string cue = print_phase_cue(context, "print_finish");
    if (without_vendor != gcode)
        return replace_vendor_melody(gcode, true, cue);
    // A preset without a marked ending tune can play after the final print
    // moves finish, before any preset-specific shutdown commands.
    return cue.empty() ? gcode : "M400\n" + cue + gcode;
}

std::string apply_planned_pause_melody(const std::string &gcode, const PhaseMelodyContext &context)
{
    const std::string cue = print_phase_cue(context, "planned_pause");
    if (cue.empty())
        return gcode;

    for (size_t pos = 0; pos < gcode.size();) {
        const size_t end = gcode.find('\n', pos);
        const std::string line = gcode.substr(pos, end == std::string::npos ? end : end - pos);
        std::istringstream fields(line.substr(0, line.find(';')));
        std::string command, arg;
        if (fields >> command && command == "M400") {
            while (fields >> arg)
                if (arg == "U1")
                    return gcode.substr(0, pos) + "M400\n" + cue + gcode.substr(pos);
        }
        if (end == std::string::npos)
            break;
        pos = end + 1;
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
    return start_melody_gcode(is_phase_melody("start", melody_id) ? melody_id : "silent") + prepared;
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
    const LubricateMelody &melody = lubricate_melody(phase_melody_id({area.melody, true, {}}, "lubricate"));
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
