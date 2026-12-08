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
