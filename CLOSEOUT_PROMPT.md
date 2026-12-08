# Bambu Studio continuation

Continue from main after 5616723da. Changes in this session:

- Send print job dialog: Options and Melodies tabs. Melodies holds the lubricate tune and one row
  per print phase (`phase_melodies`), each with Default, Silent or any tune and a Preview on an
  idle printer. Choices are held until one Reslice in the "Changes will need reslice" bar; Send
  waits for it. Design: `design/send-dialog-2026-12/`.
- Queue: while the printer is busy and a door monitor is saved, a Queue button uploads the plate
  3MF with the dialog's print options to the monitor (`DoorChime/DoorMonitorQueue.cpp`); the
  monitor (version 1.4.0 or later) starts it when the printer is free.
- Print melodies: Twinkle, Twinkle, Little Star plays its full 42 notes; seven Christmas carols
  added; per-phase cues in the generated G-code.
- Device page: camera band and progress card rebuilt (no white tiles or grey pills, one live
  badge, labelled Play/Stop and Parts Skip, one "0%" label). Design:
  `design/graphite-shell/DeviceCamera.dc.html`.
- Top bar printer switcher selects the printer everywhere and reports connect failures without a
  modal.

Verified: the lubricate routine test (31 templates, 231 assertions) and the untranslated literals
check. Not verified: a native build of these changes (the continuous integration Windows build for
5616723da was still running at handoff), any pixels from the built application, melody playback
and Preview on a printer, and a Queue upload to a running monitor. Not built yet: the Open queue
action after queueing, and the board's red stage label and amber paused progress bar.

Two merged, clean helper worktrees remain under `.claude/worktrees/` (branches
`worktree-agent-a2c0fdd7f7cb7aa43` and `worktree-agent-a7a43063ee6bffbbd`, both ancestors of main);
remove them after the usual archive step.
