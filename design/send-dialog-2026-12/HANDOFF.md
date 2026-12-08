# Send print job: queue, melodies and one reslice

Design for three changes to the Send print job dialog (`src/slic3r/GUI/SelectMachine.cpp`).

- `boards/SendDialog.dc.html` (1440 x 1080, page "Send print job"): three dialogs side by side.
  - Printer busy: the info card explains the queue, Send now is disabled and a filled **Queue**
    button hands the job to the Printer Door Monitor, which sends it when the printer is idle and
    retries after a failure.
  - Melodies tab: every print phase (print start, lubricate mode, heating, filament load and ink
    dispense, homing, detection, nozzle offset and dynamic flow calibration, nozzle cleaning, bed
    leveling, vibration calibration, first layer) with its melody and a preview button. Changed
    rows carry a dot and the tab a count. Changing a melody does not reslice; a "Changes will need
    reslice" toast offers one **Reslice** button, and Send waits until the plate is resliced.
  - Queued: a snackbar with **Open queue**.
- Tweaks: `accent` (default `#1b6b52`), `motion` (default on), `dark` (default off).
- Motion: dialogs rise in with a stagger, rows slide in, the tab count and change dots pop, the
  Queue button glows while the printer is busy, the toast and snackbar slide up. The `motion`
  Tweak and reduced motion stop all of it.
- `frames/`: light and dark renders with motion off.
- A sticky note beside the board says what to try.

## Built, 8 December 2026

- The Melodies and Options tabs are a `TabCtrl` above two cards; the Job content (printer,
  plate, filament mapping) stays above the tabs instead of becoming a third tab, so the existing
  mapping layout is unchanged.
- Melody choices are held in the dialog; the "Changes will need reslice" bar sits under the
  scroll area so it stays in view, and its **Reslice** applies every change with one slice.
- **Queue** (`DoorChime/DoorMonitorQueue.cpp`) shows only while the printer is busy and a door
  monitor is saved. After a successful upload the dialog closes and a notification gives the
  place in line; the board's **Open queue** snackbar action is not built yet.
- Not built locally (no build tree here); compiled only by the continuous integration build.
