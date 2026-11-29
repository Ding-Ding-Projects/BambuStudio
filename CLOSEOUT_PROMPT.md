# Bambu Studio continuation, 29 November 2026

Start from `main`. See the top section of HANDOFF.md.

Published: `md3-v340` from `3c2aab55d` (run 46229314599), the latest normal release. It contains the
default model file associations, the door monitor password button, the cool down hand-over to the
door monitor and the new Device page card layout. The site deploy after it succeeded.
Printer Door Monitor `main` is at `e70d267`; its image `1.2.0` is published.

Checked: the release read-back (assets, tag, target, not draft or prerelease). The Node suite gave
987 passed, 42 failed and 1 skipped of 1030 before this release, with none of the 42 passing on
`6be454d35`.

Not done: installing or running the published build, opening a model file from Explorer, a 1.2.0
monitor container check, printer checks, design boards for the Device page changes, and the 42
older test failures.

Before pushing any branch, check the push filters of every workflow; a push to `main` without a skip
marker builds and publishes. Keep issue 61 open as the owner asked.
