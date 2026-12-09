#ifndef slic3r_GCode_PrintMelodyCatalog_hpp_
#define slic3r_GCode_PrintMelodyCatalog_hpp_

#include <map>
#include <string>
#include <vector>

namespace Slic3r {

struct LubricateNote
{
    int midi; // 0 is a rest
    int ticks; // hundredths of a second
};

struct LubricateMelody
{
    const char      *id;   // stable preset ID
    const char      *name; // English display name, translated by the GUI
    const char      *phase_id; // exactly one owner for every audible score
    const char      *theme_id; // classic, spring, summer, autumn or winter
    std::vector<LubricateNote> notes;
    bool             theme_pick = false; // the stage's recommended cue in this seasonal set
    bool             childrens_song = false;
    std::vector<const char *> alternate_names{}; // searchable titles for the same tune
};

// The melody library, the default (truck backing up) first.
const std::vector<LubricateMelody> &lubricate_melodies();
// Look up a score for playback. Unknown IDs have no sound.
const LubricateMelody &lubricate_melody(const std::string &id);

struct MelodyTheme
{
    const char *id;
    const char *name;
};
const std::vector<MelodyTheme> &melody_themes();
// A seasonal set can be edited like any other set of stage assignments.
std::map<std::string, std::string> melody_theme_choices(const std::string &theme_id);
bool is_phase_melody(const std::string &phase_id, const std::string &melody_id);

// A print phase that can have its own melody, chosen in the print dialog.
struct PrintPhase
{
    const char      *id;             // key in the `phase_melodies` option
    const char      *name;           // English display name, translated by the GUI
    const char      *default_melody; // usual stage cue when no eligible choice is saved
    std::vector<int> claims;         // `M1002 gcode_claim_action` stage numbers that begin the phase
};
const std::vector<PrintPhase> &print_phases();

// Store only playable assignments or explicit silence; ignore obsolete or mismatched pairs.
std::map<std::string, std::string> parse_phase_melodies(const std::string &text);
std::string serialize_phase_melodies(const std::map<std::string, std::string> &choices);

struct PhaseMelodyContext
{
    std::string lubricate_melody; // the `lubricate_melody` option
    bool        lubricate_mode = false;
    std::string phase_melodies;   // the `phase_melodies` option
};
// The effective score for an explicit selection or the stage default.
std::string phase_melody_id(const PhaseMelodyContext &context, const std::string &phase_id);

std::map<std::string, std::string> resolved_phase_melodies(const PhaseMelodyContext &context);

} // namespace Slic3r

#endif // slic3r_GCode_PrintMelodyCatalog_hpp_
