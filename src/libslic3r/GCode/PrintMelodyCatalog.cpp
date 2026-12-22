#include "PrintMelodyCatalog.hpp"

#include <algorithm>
#include <sstream>

namespace Slic3r {

// Extract display names for gettext; the dialog translates them at display time.
#define L(s) (s)

const std::vector<LubricateMelody> &lubricate_melodies()
{
    // Explicit MIDI pitches and centisecond durations retain the score across both print paths.
    static const std::vector<LubricateMelody> melodies{
        // The beeper of a reversing truck: beep, pause, beep.
        {"truck_backup", L("Truck backing up"), "lubricate", "classic", {{71, 30}, {0, 45}, {71, 30}, {0, 45}, {71, 30}, {0, 45}, {71, 30}, {0, 45}}},
        {"two_tone_siren", L("Two-tone siren"), "lubricate", "classic", {{69, 30}, {64, 30}, {69, 30}, {64, 30}, {69, 30}, {64, 30}}},
        {"rising_chirp", L("Rising chirp"), "start", "classic", {{60, 12}, {64, 12}, {67, 12}, {72, 24}, {0, 18}, {60, 12}, {64, 12}, {67, 12}, {72, 24}}},
        // Beethoven, Symphony No. 9 (public domain).
        {"ode_to_joy", L("Ode to Joy"), "bed_leveling", "classic", {{64, 40}, {64, 40}, {65, 40}, {67, 40}, {67, 40}, {65, 40}, {64, 40}, {62, 40}, {60, 40}, {60, 40}, {62, 40}, {64, 40}, {64, 60}, {62, 20}, {62, 80}}},
        // Traditional (public domain).
        // The whole song: both verses of the refrain and the middle phrase twice.
        {"twinkle", L("Twinkle, Twinkle, Little Star"), "start", "classic", {{60, 40}, {60, 40}, {67, 40}, {67, 40}, {69, 40}, {69, 40}, {67, 80},
          {65, 40}, {65, 40}, {64, 40}, {64, 40}, {62, 40}, {62, 40}, {60, 80},
          {67, 40}, {67, 40}, {65, 40}, {65, 40}, {64, 40}, {64, 40}, {62, 80},
          {67, 40}, {67, 40}, {65, 40}, {65, 40}, {64, 40}, {64, 40}, {62, 80},
          {60, 40}, {60, 40}, {67, 40}, {67, 40}, {69, 40}, {69, 40}, {67, 80},
          {65, 40}, {65, 40}, {64, 40}, {64, 40}, {62, 40}, {62, 40}, {60, 80}},
          false, true, {L("The Alphabet Song"), L("ABC Song"), L("Baa, Baa, Black Sheep")}},
        // Christmas carols, traditional (public domain).
        {"jingle_bells", L("Jingle Bells"), "filament", "winter", {{64, 25}, {64, 25}, {64, 50}, {64, 25}, {64, 25}, {64, 50}, {64, 25}, {67, 25}, {60, 37}, {62, 12}, {64, 100}, {65, 25}, {65, 25}, {65, 37}, {65, 12}, {65, 25}, {64, 25}, {64, 25}, {64, 12}, {64, 12}, {64, 25}, {62, 25}, {62, 25}, {64, 25}, {62, 50}, {67, 50}, {64, 25}, {64, 25}, {64, 50}, {64, 25}, {64, 25}, {64, 50}, {64, 25}, {67, 25}, {60, 37}, {62, 12}, {64, 100}, {65, 25}, {65, 25}, {65, 37}, {65, 12}, {65, 25}, {64, 25}, {64, 25}, {64, 12}, {64, 12}, {67, 25}, {67, 25}, {65, 25}, {62, 25}, {60, 100}}, false, true, {}},
        {"merry_christmas", L("We Wish You a Merry Christmas"), "print_begin", "winter", {{62, 30}, {67, 30}, {67, 15}, {69, 15}, {67, 15}, {66, 15}, {64, 30}, {60, 30}, {64, 30}, {69, 30}, {69, 15}, {71, 15}, {69, 15}, {67, 15}, {66, 30}, {62, 30}, {66, 30}, {71, 30}, {71, 15}, {72, 15}, {71, 15}, {69, 15}, {67, 30}, {64, 30}, {62, 15}, {62, 15}, {64, 30}, {69, 30}, {66, 30}, {67, 60}}},
        {"deck_the_halls", L("Deck the Halls"), "lubricate", "winter", {{67, 37}, {65, 12}, {64, 25}, {62, 25}, {60, 25}, {62, 25}, {64, 25}, {60, 25}, {62, 12}, {64, 12}, {65, 12}, {62, 12}, {64, 37}, {62, 12}, {60, 25}, {59, 25}, {60, 50}, {67, 37}, {65, 12}, {64, 25}, {62, 25}, {60, 25}, {62, 25}, {64, 25}, {60, 25}, {62, 12}, {64, 12}, {65, 12}, {62, 12}, {64, 37}, {62, 12}, {60, 25}, {59, 25}, {60, 50}}},
        {"silent_night", L("Silent Night"), "chamber_heating", "winter", {{67, 45}, {69, 15}, {67, 30}, {64, 90}, {67, 45}, {69, 15}, {67, 30}, {64, 90}, {74, 60}, {74, 30}, {71, 90}, {72, 60}, {72, 30}, {67, 90}, {69, 60}, {69, 30}, {72, 45}, {71, 15}, {69, 30}, {67, 45}, {69, 15}, {67, 30}, {64, 90}, {69, 60}, {69, 30}, {72, 45}, {71, 15}, {69, 30}, {67, 45}, {69, 15}, {67, 30}, {64, 90}, {74, 60}, {74, 30}, {77, 45}, {74, 15}, {71, 30}, {72, 90}, {76, 90}, {72, 45}, {67, 15}, {64, 30}, {67, 45}, {65, 15}, {62, 30}, {60, 120}}},
        {"joy_to_the_world", L("Joy to the World"), "start", "winter", {{72, 50}, {71, 37}, {69, 12}, {67, 75}, {65, 25}, {64, 50}, {62, 50}, {60, 75}, {67, 25}, {69, 75}, {69, 25}, {71, 75}, {71, 25}, {72, 100}}},
        {"o_christmas_tree", L("O Christmas Tree"), "bed_heating", "winter", {{62, 25}, {67, 37}, {67, 12}, {67, 50}, {69, 25}, {71, 37}, {71, 12}, {71, 50}, {71, 25}, {69, 25}, {71, 25}, {72, 50}, {66, 50}, {69, 50}, {67, 50}}},
        {"good_king_wenceslas", L("Good King Wenceslas"), "homing", "winter", {{67, 25}, {67, 25}, {67, 25}, {69, 25}, {67, 25}, {67, 25}, {62, 50}, {64, 25}, {62, 25}, {64, 25}, {66, 25}, {67, 50}, {67, 50}}},
        // Beethoven, Bagatelle No. 25 (public domain).
        {"fur_elise", L("Fur Elise"), "nozzle_calibration", "classic", {{76, 20}, {75, 20}, {76, 20}, {75, 20}, {76, 20}, {71, 20}, {74, 20}, {72, 20}, {69, 60}}},
        // The Westminster Quarters (public domain), the whole chime of the full hour: its
        // four phrases in order, in C. The closing rest lets the last bell ring and makes
        // twenty events, so tune_block() plays the chime through once instead of twice.
        {"westminster", L("Westminster chimes"), "homing", "classic", {
            {60, 55}, {64, 55}, {62, 55}, {55, 110}, {0, 55},
            {60, 55}, {62, 55}, {64, 55}, {60, 110}, {0, 55},
            {64, 55}, {60, 55}, {62, 55}, {55, 110}, {0, 55},
            {55, 55}, {62, 55}, {64, 55}, {60, 110}, {0, 55}}},
        // Only the last two phrases, played twice like every short tune.
        {"westminster_short", L("Westminster chimes (Short Version)"), "homing", "classic", {{64, 55}, {60, 55}, {62, 55}, {55, 110}, {0, 55}, {55, 55}, {62, 55}, {64, 55}, {60, 110}}},
        {"copper_sunrise", L("Copper sunrise"), "start", "classic", {{60, 24}, {64, 36}, {67, 18}, {71, 42}, {72, 24}, {67, 36}, {64, 18}, {62, 72}}},
        {"lantern_walk", L("Lantern walk"), "detection", "classic", {{62, 36}, {65, 18}, {69, 42}, {65, 24}, {67, 36}, {64, 18}, {62, 42}, {57, 72}}},
        {"glass_elevator", L("Glass elevator"), "hotend_heating", "classic", {{64, 18}, {67, 42}, {71, 24}, {74, 36}, {71, 18}, {76, 42}, {74, 24}, {67, 72}}},
        {"river_ferry", L("River ferry"), "bed_leveling", "classic", {{55, 42}, {62, 24}, {59, 36}, {64, 18}, {62, 42}, {57, 24}, {59, 36}, {55, 72}}},
        {"paper_kite", L("Paper kite"), "print_begin", "classic", {{67, 24}, {69, 36}, {72, 18}, {76, 42}, {74, 24}, {71, 36}, {69, 18}, {67, 72}}},
        {"midnight_shuttle", L("Midnight shuttle"), "lubricate", "classic", {{57, 36}, {60, 18}, {64, 42}, {63, 24}, {64, 36}, {67, 18}, {60, 42}, {57, 72}}},
        {"brass_buttons", L("Brass buttons"), "nozzle_cleaning", "classic", {{65, 18}, {65, 42}, {60, 24}, {67, 36}, {69, 18}, {67, 42}, {64, 24}, {65, 72}}},
        {"orbit_bells", L("Orbit bells"), "detection", "classic", {{72, 42}, {67, 24}, {74, 36}, {69, 18}, {76, 42}, {71, 24}, {79, 36}, {72, 72}}},
        {"pocket_waltz", L("Pocket waltz"), "flow_calibration", "classic", {{60, 24}, {67, 36}, {64, 18}, {62, 42}, {69, 24}, {65, 36}, {64, 18}, {60, 42}, {67, 72}}},
        {"rain_on_glass", L("Rain on glass"), "bed_leveling", "classic", {{76, 36}, {72, 18}, {69, 42}, {74, 24}, {71, 36}, {67, 18}, {64, 42}, {69, 72}}},
        {"marble_steps", L("Marble steps"), "nozzle_calibration", "classic", {{55, 18}, {59, 42}, {62, 24}, {60, 36}, {64, 18}, {67, 42}, {65, 24}, {62, 72}}},
        {"harbor_lights", L("Harbor lights"), "homing", "classic", {{62, 42}, {69, 24}, {67, 36}, {65, 18}, {62, 42}, {64, 24}, {60, 36}, {57, 72}}},
        {"sunlit_arcade", L("Sunlit arcade"), "hotend_heating", "classic", {{64, 24}, {71, 36}, {76, 18}, {74, 42}, {67, 24}, {72, 36}, {71, 18}, {64, 72}}},
        {"painted_wheel", L("Painted wheel"), "filament", "classic", {{69, 36}, {72, 18}, {76, 42}, {72, 24}, {74, 36}, {69, 18}, {65, 42}, {67, 72}}},
        {"clockwork_swing", L("Clockwork swing"), "vibration", "classic", {{60, 18}, {63, 42}, {67, 24}, {70, 36}, {69, 18}, {65, 42}, {63, 24}, {60, 72}}},
        {"blue_comet", L("Blue comet"), "vibration", "classic", {{71, 42}, {74, 24}, {78, 36}, {81, 18}, {78, 42}, {76, 24}, {73, 36}, {71, 72}}},
        {"garden_gate", L("Garden gate"), "print_begin", "classic", {{65, 24}, {69, 36}, {72, 18}, {69, 42}, {67, 24}, {62, 36}, {64, 18}, {65, 72}}},
        {"snow_lantern", L("Snow lantern"), "nozzle_cleaning", "winter", {{74, 36}, {69, 18}, {65, 42}, {67, 24}, {72, 36}, {71, 18}, {67, 42}, {62, 72}}},
        {"beacon_call", L("Beacon call"), "nozzle_calibration", "classic", {{67, 18}, {72, 42}, {67, 24}, {74, 36}, {67, 18}, {76, 42}, {74, 24}, {72, 72}}},
        {"ribbon_reel", L("Ribbon reel"), "flow_calibration", "classic", {{62, 42}, {65, 24}, {67, 36}, {69, 18}, {72, 42}, {69, 24}, {67, 36}, {65, 18}, {62, 72}}},
        {"cinder_glow", L("Cinder glow"), "bed_heating", "classic", {{55, 24}, {58, 36}, {62, 18}, {65, 42}, {63, 24}, {62, 36}, {58, 18}, {55, 72}}},
        {"cloud_staircase", L("Cloud staircase"), "chamber_heating", "classic", {{60, 36}, {62, 18}, {65, 42}, {69, 24}, {67, 36}, {71, 18}, {74, 42}, {72, 72}}},
        {"amber_oven", L("Amber oven"), "bed_heating", "classic", {{60, 18}, {64, 42}, {67, 24}, {72, 36}, {71, 18}, {67, 42}, {64, 24}, {60, 72}}},
        {"chamber_bloom", L("Chamber bloom"), "chamber_heating", "classic", {{55, 42}, {62, 24}, {67, 36}, {69, 18}, {74, 42}, {69, 24}, {67, 36}, {62, 72}}},
        {"spool_dance", L("Spool dance"), "filament", "classic", {{72, 24}, {67, 36}, {69, 18}, {64, 42}, {67, 24}, {62, 36}, {64, 18}, {60, 72}}},

        // start: spring, summer, autumn and winter.
        {"dawn_chorus", L("Dawn chorus"), "start", "spring", {{67, 12}, {72, 12}, {76, 18}, {74, 8}, {72, 24}}, true},
        {"boardwalk_fanfare", L("Boardwalk fanfare"), "start", "summer", {{60, 10}, {67, 10}, {69, 18}, {67, 8}, {72, 28}}, true},
        {"orchard_overture", L("Orchard overture"), "start", "autumn", {{64, 16}, {67, 8}, {71, 16}, {69, 12}, {76, 24}}, true},
        {"solstice_bells", L("Solstice bells"), "start", "winter", {{74, 10}, {69, 14}, {74, 10}, {77, 14}, {76, 12}, {74, 28}}, true},

        // lubricate: spring, summer, autumn and winter.
        {"rainwheel", L("Rainwheel"), "lubricate", "spring", {{62, 12}, {0, 8}, {62, 12}, {57, 18}, {64, 12}, {62, 18}}, true},
        {"pedal_boat", L("Pedal boat"), "lubricate", "summer", {{55, 14}, {62, 8}, {62, 8}, {59, 14}, {0, 6}, {55, 18}}, true},
        {"cider_press", L("Cider press"), "lubricate", "autumn", {{64, 10}, {64, 10}, {67, 18}, {0, 8}, {59, 14}, {64, 22}}, true},
        {"sled_runners", L("Sled runners"), "lubricate", "winter", {{57, 16}, {64, 8}, {57, 16}, {0, 8}, {60, 10}, {59, 10}, {57, 18}}, true},

        // homing: spring, summer, autumn and winter.
        {"swallow_returns", L("Swallow returns"), "homing", "spring", {{69, 12}, {67, 8}, {64, 12}, {62, 8}, {60, 24}}, true},
        {"porch_swing", L("Porch swing"), "homing", "summer", {{65, 18}, {69, 8}, {72, 12}, {69, 8}, {65, 22}}, true},
        {"homeward_geese", L("Homeward geese"), "homing", "autumn", {{67, 14}, {71, 10}, {67, 14}, {64, 10}, {62, 24}}, true},
        {"hearth_call", L("Hearth call"), "homing", "winter", {{64, 18}, {59, 8}, {64, 10}, {67, 10}, {64, 20}}, true},

        // detection: spring, summer, autumn and winter.
        {"dewdrop_echo", L("Dewdrop echo"), "detection", "spring", {{72, 8}, {0, 8}, {67, 12}, {74, 8}, {0, 8}, {69, 18}}, true},
        {"firefly_signal", L("Firefly signal"), "detection", "summer", {{71, 8}, {0, 6}, {71, 8}, {76, 12}, {0, 6}, {67, 16}}, true},
        {"acorn_tap", L("Acorn tap"), "detection", "autumn", {{62, 8}, {69, 12}, {0, 8}, {65, 8}, {69, 18}}, true},
        {"tracks_in_snow", L("Tracks in snow"), "detection", "winter", {{77, 8}, {74, 8}, {0, 10}, {69, 12}, {72, 8}, {69, 18}}, true},

        // bed heating: spring, summer, autumn and winter.
        {"sunlit_greenhouse", L("Sunlit greenhouse"), "bed_heating", "spring", {{60, 14}, {64, 10}, {65, 12}, {69, 14}, {67, 22}}, true},
        {"sunbaked_tile", L("Sunbaked tile"), "bed_heating", "summer", {{62, 12}, {65, 16}, {69, 8}, {72, 14}, {69, 22}}, true},
        {"ember_quilt", L("Ember quilt"), "bed_heating", "autumn", {{57, 18}, {62, 10}, {60, 8}, {64, 12}, {69, 14}, {67, 8}, {64, 20}}, true},
        {"fireside_kettle", L("Fireside kettle"), "bed_heating", "winter", {{55, 12}, {59, 12}, {62, 16}, {64, 10}, {67, 26}}, true},

        // hotend heating: spring, summer, autumn and winter.
        {"pollen_spark", L("Pollen spark"), "hotend_heating", "spring", {{64, 8}, {67, 8}, {69, 8}, {71, 10}, {76, 18}}, true},
        {"sunbeam_whistle", L("Sunbeam whistle"), "hotend_heating", "summer", {{67, 8}, {69, 8}, {71, 8}, {74, 12}, {76, 16}, {74, 8}}, true},
        {"chestnut_crackle", L("Chestnut crackle"), "hotend_heating", "autumn", {{60, 8}, {67, 8}, {0, 6}, {59, 8}, {65, 10}, {69, 18}}, true},
        {"icicle_spark", L("Icicle spark"), "hotend_heating", "winter", {{69, 8}, {72, 8}, {76, 12}, {74, 8}, {79, 18}}, true},

        // chamber heating: spring, summer, autumn and winter.
        {"warm_conservatory", L("Warm conservatory"), "chamber_heating", "spring", {{53, 18}, {60, 12}, {65, 14}, {69, 18}, {67, 20}}, true},
        {"glasshouse_noon", L("Glasshouse noon"), "chamber_heating", "summer", {{55, 16}, {62, 16}, {59, 10}, {64, 16}, {67, 24}}, true},
        {"harvest_hearth", L("Harvest hearth"), "chamber_heating", "autumn", {{62, 16}, {65, 12}, {69, 18}, {67, 10}, {65, 12}, {62, 20}}, true},
        {"cabin_glow", L("Cabin glow"), "chamber_heating", "winter", {{60, 18}, {55, 12}, {60, 12}, {64, 18}, {67, 24}}, true},

        // filament: spring, summer, autumn and winter.
        {"maypole_ribbon", L("Maypole ribbon"), "filament", "spring", {{67, 8}, {64, 8}, {65, 8}, {67, 12}, {72, 16}}, true},
        {"beach_ball_bounce", L("Beach ball bounce"), "filament", "summer", {{72, 8}, {67, 10}, {72, 8}, {69, 10}, {65, 16}}, true},
        {"harvest_reel", L("Harvest reel"), "filament", "autumn", {{62, 8}, {65, 8}, {69, 10}, {65, 8}, {67, 10}, {62, 18}}, true},
        {"mitten_stitch", L("Mitten stitch"), "filament", "winter", {{71, 8}, {67, 8}, {69, 10}, {64, 8}, {67, 14}}, true},

        // nozzle calibration: spring, summer, autumn and winter.
        {"compass_rose", L("Compass rose"), "nozzle_calibration", "spring", {{72, 8}, {71, 8}, {72, 12}, {67, 10}, {72, 16}}, true},
        {"sundial_notch", L("Sundial notch"), "nozzle_calibration", "summer", {{64, 10}, {69, 8}, {71, 8}, {69, 12}, {76, 18}}, true},
        {"equinox_needle", L("Equinox needle"), "nozzle_calibration", "autumn", {{65, 8}, {64, 10}, {65, 8}, {69, 10}, {62, 18}}, true},
        {"north_star_fix", L("North star fix"), "nozzle_calibration", "winter", {{67, 10}, {74, 8}, {72, 8}, {74, 12}, {79, 16}}, true},

        // flow calibration: spring, summer, autumn and winter.
        {"brook_measure", L("Brook measure"), "flow_calibration", "spring", {{62, 8}, {64, 8}, {65, 12}, {69, 8}, {67, 8}, {65, 18}}, true},
        {"tide_gauge", L("Tide gauge"), "flow_calibration", "summer", {{57, 10}, {60, 8}, {62, 8}, {64, 14}, {62, 8}, {57, 16}}, true},
        {"millstream_meter", L("Millstream meter"), "flow_calibration", "autumn", {{55, 12}, {59, 8}, {62, 10}, {59, 8}, {57, 8}, {62, 16}}, true},
        {"thawing_stream", L("Thawing stream"), "flow_calibration", "winter", {{64, 8}, {59, 10}, {62, 8}, {65, 10}, {67, 8}, {62, 18}}, true},

        // nozzle cleaning: spring, summer, autumn and winter.
        {"april_shower", L("April shower"), "nozzle_cleaning", "spring", {{76, 8}, {74, 8}, {72, 8}, {0, 6}, {69, 10}, {67, 14}}, true},
        {"foam_brush", L("Foam brush"), "nozzle_cleaning", "summer", {{69, 8}, {65, 8}, {69, 8}, {72, 12}, {67, 16}}, true},
        {"broom_dance", L("Broom dance"), "nozzle_cleaning", "autumn", {{67, 8}, {64, 10}, {0, 6}, {67, 8}, {62, 10}, {60, 16}}, true},
        {"frost_sweep", L("Frost sweep"), "nozzle_cleaning", "winter", {{74, 10}, {69, 8}, {76, 8}, {71, 10}, {67, 18}}, true},

        // bed leveling: spring, summer, autumn and winter.
        {"meadow_terraces", L("Meadow terraces"), "bed_leveling", "spring", {{60, 12}, {64, 8}, {62, 12}, {65, 8}, {64, 12}, {60, 18}}, true},
        {"sandbar_steps", L("Sandbar steps"), "bed_leveling", "summer", {{67, 10}, {62, 8}, {65, 12}, {60, 8}, {64, 12}, {62, 18}}, true},
        {"terraced_harvest", L("Terraced harvest"), "bed_leveling", "autumn", {{64, 12}, {67, 8}, {65, 10}, {69, 8}, {67, 12}, {64, 20}}, true},
        {"frozen_lake", L("Frozen lake"), "bed_leveling", "winter", {{65, 16}, {60, 8}, {62, 12}, {57, 8}, {60, 12}, {65, 18}}, true},

        // vibration: spring, summer, autumn and winter.
        {"woodpecker_roll", L("Woodpecker roll"), "vibration", "spring", {{62, 6}, {62, 6}, {62, 8}, {67, 12}, {0, 6}, {65, 16}}, true},
        {"cicada_trill", L("Cicada trill"), "vibration", "summer", {{71, 6}, {72, 6}, {71, 6}, {72, 6}, {67, 12}, {71, 18}}, true},
        {"rattling_reeds", L("Rattling reeds"), "vibration", "autumn", {{57, 6}, {64, 6}, {57, 8}, {64, 8}, {67, 12}, {64, 16}}, true},
        {"skater_tremolo", L("Skater tremolo"), "vibration", "winter", {{65, 6}, {69, 6}, {65, 6}, {69, 6}, {72, 10}, {69, 8}, {65, 16}}, true},

        // print begin: spring, summer, autumn and winter.
        {"first_blossom", L("First blossom"), "print_begin", "spring", {{60, 12}, {67, 16}, {64, 8}, {65, 10}, {67, 10}, {72, 24}}, true},
        {"kite_launch", L("Kite launch"), "print_begin", "summer", {{62, 8}, {69, 12}, {65, 8}, {69, 12}, {74, 20}}, true},
        {"golden_furrow", L("Golden furrow"), "print_begin", "autumn", {{55, 12}, {62, 8}, {67, 12}, {71, 8}, {69, 12}, {67, 20}}, true},
        {"first_snowfall", L("First snowfall"), "print_begin", "winter", {{76, 10}, {71, 12}, {67, 8}, {69, 8}, {74, 18}, {67, 20}}, true},

#include "AdditionalStageScores.inc"
#include "ChildrenSongScores.inc"
#include "ExtraStageScores.inc"
#include "PrimeLineScores.inc"
#include "SeasonalCollectionScores.inc"

        {"silent", L("Silent"), "", "", {}},
    };
    return melodies;
}

const std::vector<PrintPhase> &print_phases()
{
    // Claim codes are the stage numbers the Bambu Lab start G-code announces with
    // `M1002 gcode_claim_action : N` before each preparation step.
    static const std::vector<PrintPhase> phases{
        {"start", L("Print start"), "copper_sunrise", {}},
        {"lubricate", L("Lubricate mode"), "truck_backup", {}},
        // Every stage has its own cue by default. Choosing Silent for a stage, or
        // Silent as the lubricate melody (the master mute), still turns it off.
        {"homing", L("Homing"), "westminster", {13}},
        {"detection", L("Bed and hotend detection"), "lantern_walk", {11, 72, 73, 74, 75}},
        {"bed_heating", L("Bed heating"), "amber_oven", {2}},
        {"hotend_heating", L("Hotend heating"), "glass_elevator", {7}},
        {"chamber_heating", L("Chamber heating"), "chamber_bloom", {}},
        {"filament", L("Filament load and ink dispense"), "spool_dance", {4}},
        {"nozzle_calibration", L("Nozzle offset calibration"), "beacon_call", {39, 54}},
        {"flow_calibration", L("Dynamic flow calibration"), "pocket_waltz", {8}},
        {"nozzle_cleaning", L("Nozzle cleaning"), "brass_buttons", {14, 49}},
        {"bed_leveling", L("Bed leveling"), "river_ferry", {1}},
        {"vibration", L("Vibration and motor noise calibration"), "clockwork_swing", {3, 25}},
        // Found by the nozzle load or purge line marker in the start G-code, not a claim number.
        {"prime_line", L("Prime line"), "prime_line_draw", {}},
        {"print_begin", L("First layer begins"), "paper_kite", {0}},
#include "AdditionalPrintStages.inc"
    };
    return phases;
}

const std::vector<MelodyTheme> &melody_themes()
{
    static const std::vector<MelodyTheme> themes{
        {"spring", L("Spring")}, {"summer", L("Summer")}, {"autumn", L("Autumn")}, {"winter", L("Winter")}
    };
    return themes;
}

#undef L

std::map<std::string, std::string> melody_theme_choices(const std::string &theme_id)
{
    std::map<std::string, std::string> choices;
    for (const auto &score : lubricate_melodies())
        if (score.theme_pick && theme_id == score.theme_id)
            choices.emplace(score.phase_id, score.id);
    return choices;
}

namespace {

const PrintPhase *find_phase(const std::string &id)
{
    const auto &phases = print_phases();
    const auto it = std::find_if(phases.begin(), phases.end(), [&](const PrintPhase &p) { return id == p.id; });
    return it == phases.end() ? nullptr : &*it;
}

const LubricateMelody *find_score(const std::string &id)
{
    const auto &scores = lubricate_melodies();
    const auto it = std::find_if(scores.begin(), scores.end(), [&](const LubricateMelody &s) { return id == s.id; });
    return it == scores.end() ? nullptr : &*it;
}

std::string resolve_score(const PrintPhase &phase, const PhaseMelodyContext &context,
                          const std::map<std::string, std::string> &choices)
{
    const auto it = choices.find(phase.id);
    if (it != choices.end()) return it->second;

    // Existing presets used the lubrication setting as a master mute and
    // played it at startup when maintenance was off. Keep compatible choices.
    const std::string stage = phase.id;
    if (context.lubricate_melody == "silent" || (stage == "start" && context.lubricate_mode))
        return "silent";
    if ((stage == "start" || stage == "lubricate") && is_phase_melody(stage, context.lubricate_melody))
        return context.lubricate_melody;
    return phase.default_melody;
}

} // namespace

const LubricateMelody &lubricate_melody(const std::string &id)
{
    if (const auto *score = find_score(id))
        return *score;
    return *find_score("silent");
}

bool is_phase_melody(const std::string &phase_id, const std::string &melody_id)
{
    if (melody_id == "silent") return find_phase(phase_id) != nullptr;
    const auto *score = find_score(melody_id);
    return score && phase_id == score->phase_id;
}

std::map<std::string, std::string> parse_phase_melodies(const std::string &text)
{
    std::map<std::string, std::string> choices;
    std::istringstream in(text);
    std::string pair;
    while (std::getline(in, pair, ';')) {
        const auto eq = pair.find('=');
        if (eq == std::string::npos) continue;
        const std::string phase = pair.substr(0, eq);
        const std::string score = pair.substr(eq + 1);
        if (is_phase_melody(phase, score))
            choices[phase] = score;
    }
    return choices;
}

std::string serialize_phase_melodies(const std::map<std::string, std::string> &choices)
{
    std::string text;
    for (const auto &phase : print_phases()) {
        const auto it = choices.find(phase.id);
        if (it == choices.end() || !is_phase_melody(phase.id, it->second)) continue;
        if (!text.empty()) text += ';';
        text += std::string(phase.id) + "=" + it->second;
    }
    return text;
}

std::string phase_melody_id(const PhaseMelodyContext &context, const std::string &phase_id)
{
    const auto *phase = find_phase(phase_id);
    return phase ? resolve_score(*phase, context, parse_phase_melodies(context.phase_melodies)) : "silent";
}

std::map<std::string, std::string> resolved_phase_melodies(const PhaseMelodyContext &context)
{
    const auto choices = parse_phase_melodies(context.phase_melodies);
    std::map<std::string, std::string> resolved;
    for (const auto &phase : print_phases())
        resolved.emplace(phase.id, resolve_score(phase, context, choices));
    return resolved;
}

} // namespace Slic3r
