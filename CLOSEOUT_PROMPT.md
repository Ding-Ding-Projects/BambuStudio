# Bambu Studio continuation, 28 November 2026

Start from `main`. See the top section of HANDOFF.md.

Done: model files are associated by default; the door monitor password can be set from the Door
chime card; the cool down can run in the door monitor; the option cards sit under the printing task.
Printer Door Monitor `main` is at `2962e4c` (1.2.0). The Node suite gives 987 passed, 42 failed and
1 skipped of 1030; none of the 42 passes on the released `6be454d35`. Changed C++ files compile.

Release: `md3-v339` is published from `5353f3461`, which does not contain the changes above.
Publishing the newer work needs another run of the "Windows build and release" workflow on `main`
with `publish_release`. The site deploy workflow waits 30 seconds before deploying, after three
failed attempts to find the artifact it had just uploaded; check its latest run.

Not done: packaged build and runtime checks of the new work, a 1.2.0 container check, printer
checks, design boards for the Device page changes, and the 42 older test failures.

Before pushing any branch, check the push filters of every workflow. Keep issue 61 open as the
owner asked.
