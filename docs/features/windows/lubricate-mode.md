# Lubricate mode and print melodies

Lubricate mode moves the bed and toolhead through their full travel to spread fresh grease. It runs
before a print when enabled, or on demand from the Device page. The lubrication cue plays before
each travel cycle. Print start and bed heating each have their own cue.

The Bambu Lab H2C is the printer this was written for, and every example below uses its start
G-code.

## The routine

`lubricate_routine_gcode()` in `src/libslic3r/GCode/LubricateRoutine.cpp` writes the moves from the
printer's printable area and printable height, with a 5 mm margin on every side:

1. `G90`, then the bed to Z 5 mm.
2. Two cycles. Each cycle plays the whole melody once while the machine stands still (one
   `M1006 S1`, every note, one `M1006 W`, the same shape as the start tune in the Bambu Lab
   profiles), then moves the bed all the way down and back up at F1200 in two single moves.
3. The toolhead along the full length of X, the full length of Y and both diagonals at F12000,
   then `M400`.
4. The printer's own homing again. On the H2C that is the whole `M1009 Q1 L1` ... `M1009 Q1 L0`
   window from the start G-code, so the bed is lowered and the toolhead parked over the bed
   before Z homes, exactly as at the start.

On printers with two toolheads (H2D, H2C) the X and Y range is limited to the area every toolhead
can reach (`extruder_printable_area`), so neither toolhead runs into its travel limit. On the H2C
that keeps X between 30 and 320 mm.

## Melodies for each print phase

After slicing a plate, open **Send print job → Melodies**. The catalog has 313 audible tunes for 19 stages, and every stage plays a tune by default. Every tune belongs to one stage. Spring lubrication offers **Rainwheel**, while Spring bed heating offers **Sunlit greenhouse**.

1. Choose a stage or theme, select **Children's songs**, or search by title. Searching **ABC Song** finds **Twinkle, Twinkle, Little Star**. **Are You Sleeping?** finds **Frère Jacques**.
2. Click a result to select it. The radio indicator and the current assignment show what you are changing. Choose **Use for** the named stage, double-click the row, or press Enter on a focused result to stage your choice.
3. To apply a whole season, choose Spring, Summer, Autumn or Winter and use **Apply** for all 19 stages. Adjust individual rows or choose **Silent** before reslicing.
4. Press **Reslice** once. The process preset stores the assignments and print setup reopens for review. Press **Send** only when ready. Closing before reslicing discards pending edits. The separate **Preview** action needs a connected, idle printer.

## Melody catalog by stage

[Find all 313 tunes by stage and collection](print-stage-melody-catalog.md) · [Listen to the browser demo](https://ding-ding-projects.github.io/BambuStudio/?article=device-printer-melody#docs)

These are the recommended seasonal sets. The catalog also includes 164 original alternatives and 28 newly scored children's songs, including **Mary Had a Little Lamb**, **Old MacDonald Had a Farm**, **Hot Cross Buns** and **Row, Row, Row Your Boat**.

| Stage | Spring | Summer | Autumn | Winter |
| --- | --- | --- | --- | --- |
| Print start | Dawn chorus | Boardwalk fanfare | Orchard overture | Solstice bells |
| Lubricate mode | Rainwheel | Pedal boat | Cider press | Sled runners |
| Homing | Swallow returns | Porch swing | Homeward geese | Hearth call |
| Bed and hotend detection | Dewdrop echo | Firefly signal | Acorn tap | Tracks in snow |
| Bed heating | Sunlit greenhouse | Sunbaked tile | Ember quilt | Fireside kettle |
| Hotend heating | Pollen spark | Sunbeam whistle | Chestnut crackle | Icicle spark |
| Chamber heating | Warm conservatory | Glasshouse noon | Harvest hearth | Cabin glow |
| Filament load and ink dispense | Maypole ribbon | Beach ball bounce | Harvest reel | Mitten stitch |
| Nozzle offset calibration | Compass rose | Sundial notch | Equinox needle | North star fix |
| Dynamic flow calibration | Brook measure | Tide gauge | Millstream meter | Thawing stream |
| Nozzle cleaning | April shower | Foam brush | Broom dance | Frost sweep |
| Bed leveling | Meadow terraces | Sandbar steps | Terraced harvest | Frozen lake |
| Vibration and motor noise calibration | Woodpecker roll | Cicada trill | Rattling reeds | Skater tremolo |
| Prime line | Seedling row | Sidewalk chalk | Leaf rake | Ski trail |
| First layer begins | First blossom | Kite launch | Golden furrow | First snowfall |
| First layer complete | First Sprout | First Sunbeam | Acorn Landing | First Frost |
| Planned pause | Wren Call | A Moment in the Shade | Amber Pause | Snowdrift |
| Material change | Petal Exchange | Cross Breeze | Russet Turn | Ice Crystal |
| Print finished | Full Bloom | Sunset Glow | Harvest Home | Winter Starlight |

## More points in a print

- **First layer complete** plays at the transition to the next printable height. A one-layer job has no such transition.
- **Planned pause** plays before a slicer-scheduled pause that emits the supported pause command.
- **Material change** has its own cue for a mid-print AMS tool selection. Initial filament loading has a separate assignment.
- **Homing** plays before every `G28` homing move in the start G-code, not only the first. Its default is **Westminster chimes**, the whole chime of the full hour played once through (about 13 seconds). **Westminster chimes (Short Version)** keeps the last two phrases, played twice. On the H2C the tune comes before the `M1009` pair around the Z home, and a home inside an `M622`/`M623` conditional plays its tune only when that home runs.
- **Prime line** plays once, when the start G-code begins drawing the nozzle load or purge line before the first layer.
- **Print finished** uses the printer's own finish tune by default. On a printer preset without one, it plays **Final Bar**. A catalog selection can replace a recognized factory finish sequence. Custom-authored sound takes precedence.

## At the start of every print

The option is `lubricate_mode` on the process settings **Others** page, in the **Special mode**
group, under **Express print mode**. It is on by default and saved with the process preset. The
**Send print job** dialog shows it too, on its **Melodies** tab, as **Lubricate before printing**
above the melody list. A change there is held until **Reslice** in the "Changes will need reslice"
bar writes the process preset and slices the plate again once, and Send waits until then, so the
G-code sent to the printer always matches the switch. A plate sliced before it was turned on has no
routine until it is sliced again, and a file sliced in another slicer or started from the
printer screen never has one.

With it on, `insert_lubricate_routine()` places the routine straight after the last full homing
line of the start G-code: a `G28` line, never a `G28.<n>` calibration command and never one inside
an `M622`/`M623` firmware conditional. On the H2C that is `G28 Z P0 T250`, after the first homing
pass, so the routine runs on a homed machine. The H2C homes Z inside `M1009 Q1 L1` and
`M1009 Q1 L0`, a pair the printer maker does not document, so the routine waits until after the
closing line and homes again inside the same pair, as the start G-code does. A start G-code with no plain `G28` (the P2S and the
X2D) gets `G28 ; home before lubricate mode` in front of the routine.

## Playback and older presets

Short cues repeat twice per sequence. Scores of 20 notes or more play once. A rest keeps its scored duration. Lubrication plays before each of its two cycles. On compatible printers, heater cues follow the first positive heating command or matching stage marker. Mid-print AMS changes use the separate material-change cue.

Existing presets keep stage assignments when the tune belongs to that stage. Unknown IDs and tunes assigned to another stage use the stage default. For example, an older preset that assigned **Amber oven** to both lubrication and bed heating keeps **Amber oven** for bed heating. Lubrication returns to its own default, normally **Truck backing up**. **Silent** can be used for any number of stages. A legacy silent preset keeps unassigned stages quiet.

With the usual defaults, lubrication uses **Truck backing up** and bed heating uses **Amber oven**. When lubrication is enabled, print start defaults to silence. When it is disabled, print start uses its own score, normally **Copper sunrise**. An explicitly composed start sequence takes precedence. A composed finish sequence continues to control the finish sound independently.

## From the Device page

The **Lubricate** button sits under the jog grid on the Device page. It asks first, because full
travel hits anything left on the plate, then sends `G28` and the routine to the printer, using the
printable area and height of the printer preset and the melody of the process preset. It is
disabled with the jog controls and does nothing while the printer is busy.

## Verification

Checked: a standalone test of the routine and the insertion rules, a survey of every Bambu Lab
start G-code template, the slice of a cube for the H2C in the built application (the routine lands
after `G28 Z P0 T250` with one note before each bed segment), and captures of the option, the
Device page button and the print dialog list in
[design/lubricate-2026-11/captures](../../../design/lubricate-2026-11/captures/README.md). The
2026-11-23 rewrite was checked by compiling the routine on its own and reading its output for the
H2C start G-code. Not checked: a run of the rewrite on a physical printer.

## Related

- [Express print mode](express-print-mode.md): the other Special mode option, and the switch the
  melody list copies in the print dialog.
- [Printer melodies](../device/printer-melody.md): compose a tune of your own and play it on the
  printer.
