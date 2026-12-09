# Printer melodies

## Select a built-in stage tune

Open **Send print job → Melodies** to browse 283 scores for 18 stages. The **Children's songs** filter finds familiar songs by title or alternate name. Select one row, then choose **Use for** the named stage, double-click it, or press Enter on the focused result. **Reslice** applies the pending assignments together.

[Complete stage catalog](../windows/print-stage-melody-catalog.md) · [Seasonal recommendations and playback behavior](../windows/lubricate-mode.md) · [Upstream 02.09.02.65 release](https://github.com/bambulab/BambuStudio/releases/tag/v02.09.02.65)

## Compose a custom melody

**Tools ▸ Melody creator…** composes a tune the printer plays, previews it on this computer, plays it on the connected printer, copies its G-code, puts it into the printer preset's start or end G-code and keeps it as a file. Bambu Lab printers play their start and finish jingles the same way, so the stock tunes are included as presets to start from.

## How a printer plays a melody

The stock start and end G-code templates play their jingles with lines such as

```
M17
M400 S1
M1006 S1
M1006 A0 B10 L100 C37 D10 M60 E37 F10 N60
M1006 A46 B10 L100 C43 D10 M70 E39 F10 N100
M1006 W
M18
```

Read against the stock tunes, every `M1006` line is one time step with three voices: `A`, `B` and `L` are the note, the duration in ticks and the volume (0 to 100) of the first voice, `C`, `D` and `M` of the second and `E`, `F` and `N` of the third. A note of 0 keeps that voice silent. `M1006 S1` starts a sequence and `M1006 W` waits for it to finish; the motors are enabled before (`M17`) and released after (`M18`), which suggests the sound comes from the motors. The creator stores ordinary MIDI pitches and translates them at the G-code boundary. For example, middle C (MIDI 60) is encoded as 37. The A1 converter uses ten milliseconds per duration unit, with independent durations for the three voices. The default preview follows that timing. A saved custom preview speed still applies locally. Firmware timing on other models may vary. [Converter decoding and calibration](https://github.com/savecharlie/a1-jukebox/blob/9ccf08892dfb9df1e166c4f66155fbb94a31a685/m1006.py).

## The dialog

- **Name** and **Tick length (ms, preview only)**. The tick length is remembered between sessions.
- **Start from**: an empty melody, the stock Bambu Lab X1, A1, A1 mini and H2D start and finish tunes, or a C major scale.
- **Steps**: one row per time step with a note, a duration and a volume for each of the three voices. A note is written as a letter, an optional `#` or `b` and an octave, such as `C4` or `F#3`; an empty note is silence. A value that cannot be read is refused with the reason and the cell returns to its previous value.
- **Add step**, **Duplicate**, **Move up**, **Move down** and **Delete step** act on the selected row.
- **Quick notation** replaces every step with a single-voice tune typed as notes with an optional `/ticks` and `r` for a rest, for example `c4 e4/5 g4/20 r c5`.
- The status line shows the number of steps and the length at the current tick length, or the first problem with the melody.

Footer actions:

- **Preview** plays the melody on this computer with square waves. The timbre is not the printer's; it only shows the shape of the tune.
- **Printer** lists your printers with their state (Connected, Printing or Offline) and starts on the printer selected on the Device page. Choosing another one selects it on the Device page too, so it may take a moment to connect. The list refreshes each time it is opened.
- **Play on printer** sends the melody to the chosen printer through the same route the Device page uses for its own commands. Only the commands are sent: the marker and name comment lines that the start and end G-code keep are left out, because every other live command the application sends carries none. It is refused while no printer is chosen, the printer is not connected or it is printing, and a notification confirms the send. Whether a given printer model and firmware plays M1006 sent this way has not been observed from this build.
- **Copy G-code** puts the block on the clipboard.
- **Add to start G-code** and **Add to end G-code** write the block, inside `;===== melody start =====` and `;===== melody end =====` markers, into the printer preset's start or end G-code. An earlier melody block is replaced, otherwise the block is appended. The usual custom G-code validation runs first, and the preset must be saved to keep the change.
- **Save** and **Open** keep melodies as JSON files, by default under the application data directory's `melodies` folder; the last folder is remembered.

Printer output supports C1 through B6. Existing melodies outside that range can be opened, edited, saved and previewed locally. A melody has at most 256 steps, MIDI pitches up to 127, durations up to 255 ticks and volumes up to 100.

## Express print mode

[Express print mode](../windows/express-print-mode.md) skips the stock start sound. A melody added through the creator sits in its own marker block and is never skipped, because the user put it there.

## Files and tests

- `src/slic3r/GUI/Melody/MelodyModel.hpp`: the model, free of wxWidgets: the G-code block, the importer for the stock tunes and any M1006 block, note names, the quick notation, the JSON file format, the WAV renderer and the presets.
- `src/slic3r/GUI/Melody/MelodyCreatorDialog.cpp`: the Material dialog.
- `tests/melody_model_test.cpp` (229 assertions, run by `tests/melody_model.test.mjs`) and `ui-md3/tests/melody-creator-localization.test.mjs` (catalog registration, English and Cantonese entries, placeholders, preset titles, the printing guard and the File menu item).

Verified on this change: the g++ syntax check of the dialog and the main frame on Linux, the two tests above, the dialog header include check and the Cantonese catalog check. Not verified: an MSVC build, the dialog in the running application, the preview on Windows and a melody played on a physical printer. Whether the inferred parameter meaning is right can only be heard on a printer.
