# Bambu Studio continuation

Work on main. Pull first and push each verified milestone. The native print-melody catalog contains 283 scores across 18 stages. The current source integrates upstream v02.09.02.65 at b35a464a4. Run the native lubrication fixture and print-dialog checks, and use the existing cube fixture to verify a single-song change through Reslice and reopening. The previous 95-tune build's H2C exports and native interaction are recorded in docs/evidence/seasonal-print-melodies. Physical playback remains tracked in issue 65. Keep new feature coverage evidence honest, including platform-dependent operations and pending real acceptance.

Earlier print setup and device work:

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
