# Roadmap

## Native printer workflow and cross-edition checks

- [ ] Verify the full Windows package after the Remote Quick pack compile fix in `79d650ae3`.
- [ ] Complete the native Quick add dialog and protected device store from the two preserved [work branches](https://github.com/Ding-Ding-Projects/BambuStudio/issues/66). Verify save-only behavior, migration, rollback, explicit connection, draft retention and localization.
- [ ] Compare H2C placement, plate actions, tabs, Discover, network module verification, safe export, the icon and profile-specific preparation modes with the Glass workflows. Verify the built native application independently.

## Viewport responsiveness

- [ ] Measure orbit, zoom and model editing in the built application against the official release. A source change skips unchanged project-tab layout and persistence during idle processing; a hosted native build and cube-rendering check succeeded. Matched input timings and a comparison with the official build remain pending.

## Expanded catalog, source update and runtime acceptance

- [x] Integrate upstream 02.09.02.65 and preserve the fork's native workflows.
- [x] Score 283 audible choices for 18 stages and verify stage ownership, alternate names and seasonal recommendations in the native fixture.
- [x] Add native individual selection, a children's filter, keyboard activation and a stage-scoped assignment action. MSVC accepted the changed sources.
- [x] Derive the complete browser listening catalog from those native scores and provide stage and collection filters.
- [x] Verify the redesigned picker and individual assignment through reslice and reopening in the Windows build from `c8de99a39`. The older 95-tune verification remains historical evidence.
- [ ] Measure orbit, zoom and general interaction against the official Windows build and verify focused performance changes.
- [ ] Implement and verify the seven newly applicable production tools and controls tracked in required-feature coverage. The path-drop control is an unintegrated draft. A tested installer-release preflight is present but inactive; asset validation is drafted and stops before upload; provenance, publication and readback remain unimplemented.

## Seasonal print melodies

- [x] Give each of the 95 catalog tunes one print stage and verify four complete seasonal sets against the emitted buzzer commands.
- [x] Verify that moving a score into another key, retiming it, or inserting rests cannot give its note sequence to a second stage.
- [x] Check that saved cross-stage assignments fall back to the owning stage's default and that explicit silence survives.
- [x] Export an H2C cube with every season in the Windows build and verify the Spring stage selections survive one reslice in native print setup.
- [ ] Listen to the seasonal lubrication and bed-heating cues on a physical printer.

## Desktop feature integration

- [x] Record the desktop account-setup waiver and validate the 128-entry applicability inventory.
- [ ] Verify installed update, custom start audio on hardware, tool dialogs, profile history, and browser transfer on a supported installation.
- [ ] Complete custom logo import and cropping, unlock challenges, and live server backup verification on all four targets.

## File associations, monitor password and cool down, 28 November 2026

- [x] Associate .3mf, .stl, .step and .stp with an installed copy by default.
- [x] Let the door monitor password be chosen from the Door chime card and the hosting computer.
- [x] Hand the cool down to the door monitor at setup.
- [x] Move the option cards to the wide column of the Device page.
- [x] Link, package and publish all four ([md3-v340](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v340)).
- [ ] Verify all four in a packaged build, with a running 1.2.0 monitor and a real printer.
- [ ] Add design boards for the Device page changes.

## Native integration and verification, 27 November 2026

- [x] Merge every local work branch into `main`, push it and remove the branches and worktrees it contains.
- [x] Repair the Node contract entries that fail on the integrated source and pass on `md3-v338`.
- [ ] Build, link and publish the combined source.
- [ ] Examine the 42 Node contract entries that fail both on the integrated source and on `md3-v338`.
- [x] Verify the MCP/CLI payload in `md3-v338` against the released SBOM and close #53 under its accepted device scope.
- [ ] Verify the combined v02.09.02.62 native build, launch and representative slice.
- [ ] Exercise ordinary slicing, reslice-required and in-dialog reslicing with the exact selected models and emitted toolpaths, including cancellation, sequential printing and reduced motion.
- [ ] Verify corrected melody playback in the built preview and in a newly exported print archive. Record physical playback separately.
- [ ] Complete and verify the documented server-manager workflows for both editions across local process, local container, SSH process and SSH container targets.
- [ ] Finish the remaining acceptance checks on #16, #36, #41, #43, #45, #51, #56, #60 and #61, and close each after its evidence is verified.

## Cool down after a print, 25 November 2026

- [x] Add a Cool down card to the Device page with one switch, off by default.
- [x] Turn the part, auxiliary and chamber fans to full when the selected printer's print ends, and off once the bed and chamber are at or under 40 °C or after five minutes.
- [x] Leave the fans to a new print, stop them when the switch is turned off, and skip them when the printer is already cool.
- [x] Write the article and its Cantonese twin, translate every string, and capture the card from the built app.
- [ ] Watch a real print end with the option on: fans at full, the cooling line counting down, fans off at 40 °C or five minutes.
- [ ] Confirm `M106 P1`, `P2` and `P3` as live commands on an H2C, whose fans are otherwise set through the air duct controls.

## Version 325 verification

- [x] Build, package and verify the installed startup of 2.9.2029.
- [x] Open the device chooser in Prepare, slice a cube into print setup and return to confirmation after changing its melody.
- [ ] Exercise a live nozzle reassignment and an H2C rack maintenance cycle.

## H2C rack cold pull

- [ ] Verify the guided queue with a populated H2C rack, including a mounted hotend, a cancelled pull and a disconnect.
- [ ] Enable remote initiation of the firmware cold-pull routine if an H2C-supported command becomes available.

## Printer switching and print setup, 22 November 2026

- [x] Verify md3-v324 opens Home through its installed desktop shortcut target on Windows.
- [ ] Verify switching physical printers from Prepare and Preview with connected devices.
- [ ] Verify changing a nozzle assignment or print melody slices the plate again and returns to print confirmation on a connected device.

## One-click door monitor setup, 12 November 2026

- [x] Set up the door monitor from the Door chime card in one click, on this computer or over SSH.
- [x] Hand it the selected printer and the chosen chimes, and open it signed in.
- [x] Start it with the chimes set even when no printer is connected yet.
- [x] Translate the new strings and record the setup in the door chime article.
- [ ] Run the setup with a real H2C selected and hear a monitor chime when the door moves.

## Lubricate mode at print start, 11 November 2026

- [x] Turn lubricate mode on by default and show its switch in the print dialog.
- [x] Run the H2C routine outside its `M1009` homing window and home again inside the same window.
- [x] Test the insertion over all 30 Bambu Lab start templates.
- [ ] Watch a real H2C print start with the routine and confirm the moves and beeps.

## Door chimes, 11 November 2026

- [x] Play a chime on the printer when its door opens and another when it closes, off by default.
- [x] Offer seven open chimes and seven close chimes plus Silent, with a Preview on the printer for each pick.
- [x] Put the switch, the quick picks and Preview on a Device page card, with a line saying whether a chime can play now.
- [x] Keep chimes away from running, paused, preparing and slicing prints.
- [x] Write the article and its Cantonese twin, translate every string, and capture the card from the built app.
- [ ] Hear the chimes on a real H2C and confirm the door edges arrive when the door moves.

## Quick printer switcher and Graphite polish, 23 November 2026

- [x] Draw the quick printer switcher board and split the design canvas into one page per feature category, each board with a sticky note and accent and motion tweaks.
- [x] Use the 28 px card corner on the Device page and sentence-case 13 px section labels.
- [ ] Build the title bar printer chip that opens the searchable printer list on every page without leaving it, then verify it in the built application with a printer connected.
- [ ] Move the local tools out of the bottom of **File** into their own **Local tools** title bar menu, opened by **Every feature**, with menu labels that follow a loaded personal wording file; verify in the built application.
- [x] Review the rest of the title bar menus for findability: File, Edit, View, Objects and Calibration are short and stay as they are; Help is grouped under Learn, Set up, Get help, and Updates and about; items ending in an ellipsis show their Cantonese again.
- [x] Stage the bundled fonts outside the working directory when the data folder is not chosen yet (they used to land as `fonts/` wherever the app started).
- [x] Show a dialog, not a Prepare-only toast, when **Cold pull all rack hotends** is chosen without a connected H2C.
- [x] Show Cantonese for the bilingual menu items whose English comes from the override catalog (AI ink scanner, Check for Updates, About Bambu Studio) and for labels with a mnemonic (Show &Overhang): settings applied again in the same language no longer clear the bilingual registry, and personal wording applies to labels ending in an ellipsis.
- [x] Record that the native wxWidgets text boxes skip the TinyMCE rich text editor, with the reason, in `docs/features/design-system/graphite-shell.md`.
- [x] Decided with the owner: the rack cold pull is only ever started by hand, as its own maintenance cycle, never part of a print; it keeps using the touchscreen cold pull routine, and the guide is also in **Local tools > Cold pull all rack hotends**.
- [x] Group the **Local tools** menu under Printer, Files and models, Windows and games, and Safety and settings, with Cantonese headings; seen in the running application through the layout probe's `menu-popup` command.
- [x] Update the installed copy to md3-v327 (2.9.2040) through its own updater, keeping 2.9.2029 for rollback; the updated copy was not launched.

## Lubricate mode and print melodies, 10 November 2026

- [x] Add lubricate mode at the start of every print and as a Device page button, with the routine placed after the last full homing command.
- [x] Add the print dialog melody list with search, regex and the shared builder, and play the chosen melody at every start in every mode.
- [x] Make the Bambu Lab H2C the main target and check its start G-code with a sliced cube.
- [x] Draw the design boards and capture the new features from the built app.
- [x] Write the article and its Cantonese twin, and translate every new string.
- [x] Rewrite the routine after an owner report from a real H2C (random beeps, stop-start bed): whole tune per cycle in the profile note range, one smooth move per stroke, both-toolhead reach, full lower-bed and park window before homing again (23 November 2026).
- [ ] Run the rewritten lubricate mode and each melody on a real H2C and confirm the tune and the moves.
- [ ] Capture the Lubricate confirmation and the button while printing with a printer connected.
- [x] Reflow the Device page so it no longer scrolls sideways at 1200x800.
- [x] Capture the Cantonese light theme layouts of the Device button, the melody list and the regex builder.
- [x] Capture the bilingual print dialog melody list, with both names on every row.

## Local tools and the last unbuilt features, 8 November 2026

- [x] Build the Every feature page, Preferences provenance and its remake (section reset, import, undo, related settings, playground, section counts), job names in your own wording, the Base64 toolkit, the practical setup wizard, extensions with the check before a print is sent, live charts, element locks, attention modes, the drawing board, live menu controls, virtual disks and Minecraft servers, each with an article, a Cantonese twin, a board and checks.
- [x] Fix the MSVC C2872 failure in the Minecraft servers page and guard against namespace-named members there.
- [x] Confirm the hosted Windows builds of a1043de, 47a2298 and a5d148a.
- [ ] Confirm the queued release publications.
- [x] Run every declared extension hook: model.imported after a load and print.finished after a print ends.
- [ ] Take native screenshots of the Minecraft servers page, the before-send window and the Preferences additions from a published release.
- [ ] Build what the articles list under "Not done yet", including the twelve regrouped Preferences sections, Docker, SSH and Bedrock servers, and per-extension settings.

## Installed wording acceptance, 7 November 2026

- [x] Exercise actual native-picker import, isolated cache equality, restart retention, invalid-input preservation, neutral replacement and Clear/original-status behavior in installed 2.9.1936.
- [ ] Prove visible mapped wording, clear-after-restart, sounds, original export/log text and complete display coverage. A withdrawn hidden-control substring comparison is not acceptance evidence.

## Settings consumer mapping, 7 November 2026

- [x] Independently review and preserve 21 groups, 23 feature mappings, 85 setting candidates and source-bound reset evidence without claiming runtime acceptance.
- [ ] Complete each actual consumer, persistence/reset/recovery workflow, nested panel and native acceptance tuple.

## Portable publication and native delivery, 7 November 2026

- [x] Prepare and independently review a dedicated source-bound portable publisher with normal releases, exact asset readback and best-effort diagnostics.
- [ ] Complete its first hosted publication and downloaded executable verification.
- [x] Reproduce the PowerShell parent module-path failure and repair the workflow build shell without weakening hash verification.
- [ ] Verify the repaired shell in the hosted portable producer.
- [x] Read back normal native release md3-v261, exact source f1526f802 and matching published Setup hash.
- [x] Update the matching existing installation to 2.9.1936, verify installed hashes and actual ready workspace, and preserve the prior rollback package.
- [ ] Complete transient installer audit and updater-banner sequencing proof.
- [ ] Complete newer startup/geometry runtime acceptance separately from the f152 release.

## External-editor picker name, 7 November 2026

- [x] Remove the duplicate accessible-name assignment and review the localized source label.
- [ ] Verify the corrected name with native assistive technology in the built Preferences dialog.

## Complete required-feature inventory, 7 November 2026

- [x] Preserve 117 identities, nine classes, 28 historical surfaces and 15 legacy crosswalks without inheriting implementation status; independently review format and ownership boundaries.
- [x] Reject nine deliberate omissions or false claims through the local inventory checker.
- [ ] Complete every individual-surface applicability record, nested-dialog inventory, Settings/onboarding consumer and actual runtime acceptance.
- [ ] Complete the 117-item implementation goal; an inventory is not delivered behavior.

## Portable hosting setup, 7 November 2026

- [x] Build the source-bound unsigned portable companion and inspect its embedded manifest and hosting inputs.
- [x] Verify existing-service inspection/start, automatic healthy result, verified identity and minimum-size keyboard access; preserve service state and close all owned processes normally.
- [ ] Verify fresh setup, missing prerequisites, cancellation, complete localization, measured layout matrix and remaining required-feature consumers.
- [ ] Publish the portable companion and verify the downloadable source-bound executable.

## Nonmodal automatic restoration, 7 November 2026

- [x] Separate automatic and manual loading contexts; verify detached admission, nonmodal orchestration and native-project classification with production-function fixtures and causal mutations.
- [x] Independently review the correction and translate the review notice in the 10,268-entry catalogue.
- [ ] Build and drive actual automatic restoration, deferred review, manual retry and unsaved-document protection with source/binary binding.
- [ ] Establish the original startup cause. A private copy passing the installed native `--info` reader does not prove the GUI path.

## Protected Preferences geometry, 7 November 2026

- [x] Add a content-free, fixed-role probe to the opt-in current-user automation pipe; verify production-module behavior, privacy/containment mutations and compilation against actual wx headers.
- [ ] Build and drive the probe at normal/minimum sizes with source/binary binding and unchanged capture-affinity readback.
- [ ] Keep typography, colors and full visual-matrix acceptance separate from geometry-only evidence.

## Same-folder Base64 files, 7 November 2026

- [x] Verify native core file naming, no-overwrite publication, inverse/write hashes and queued 16 MiB round trips with 363 assertions and two failing mutations.
- [x] Translate the 15 new labels, compile the 10,267-entry catalogue and regenerate the offline articles.
- [ ] Verify the implemented picker/drop targets, actual output selection and folder action in the built native interface and packaged worker.
- [ ] Implement and verify streaming, additional Base64 variants, previews and the remaining complete-toolkit controls.

## Candidate recovery acceptance, 7 November 2026

- [x] Verify synthetic invalid-3MF recovery on packaged source `6eb975873`, retaining the failed tab and opening Untitled, then restart without repeated automatic loading.
- [x] Verify normal closure of 16 owned processes and both candidate hidden runs/desktops.
- [x] Verify Preferences reopens at 1050 x 720 and 96 DPI; identify capture exclusion through read-only display-affinity value 17 without changing protection.
- [ ] Complete the Preferences visual matrix; black protected captures are not visual acceptance.
- [ ] Verify the newer isolated wording-cache implementation in a built candidate using neutral profiles.
- [x] Verify container 1.0.1 publication run 42418444721, its exact digest, isolated Compose startup and local/second-host LAN health.
- [x] Verify direct browser upload in six desktop/mobile language tuples and update the existing service while preserving authentication and queued models.
- [ ] Resolve the HTTP LAN COOP console warning before claiming a zero-console-error browser audit.
- [ ] Establish the user's actual startup cause if further diagnosis is needed; synthetic recovery does not identify it.

## Direct LAN sending, 7 November 2026

- [x] Remove sender-code authentication, input fields, credential-bearing invites and renewal controls; preserve station authentication and storage.
- [x] Verify direct uploads, station authorization and model/size/queue/rate limits with focused production-helper tests.
- [x] Publish container 1.0.1 and pin its verified digest; isolated Compose and LAN health passed.
- [x] Verify direct sending through the sender GUI and update the existing service.
- [ ] Build and verify native invite controls in all supported language modes.

## Local printer status API, 4 November 2026

Branch `ai/feature/20261104-door-status-api`. Details: [`docs/features/device/status-api.md`](docs/features/device/status-api.md).

- [x] Add a local, read-only status API that is off by default: `GET /api/v1/printers`, `GET /api/v1/printers/{dev_id}/door` and `GET /api/v1/health`, bound to 127.0.0.1 only, bearer token required (constant-time comparison), GET only, bounded request size and time, no CORS headers.
- [x] Keep the routing, authorization and JSON rules in a standard-library-only header (`StatusApiCore.hpp`) and feed it a mutex-protected snapshot taken on the GUI thread, so the server thread never reads a printer object.
- [x] Add the Preferences section (switch, port, masked token with Show, Copy and Regenerate) and the command palette entries; localize the strings with Cantonese entries and refresh coverage.
- [x] Document the API in English and Cantonese, add a category Postman collection and include it in the master collection; regenerate the documentation bundle.
- [x] Add `tests/status_api.test.mjs` with `tests/status_api_fixture.cpp`: behaviour of the real header plus source pins (passes with MSVC; `--negative` shows each removed guard is caught).
- [ ] Build the application with the new files and run it: the Boost.Beast listener, the wxTimer snapshot and the Preferences rows have not been compiled or driven. Native runtime is not verified.
- [ ] Check the door state against a real printer that reports door-open support (bit 23 of `home_flag` or `print.stat` is from community notes).
- [ ] Decide whether the token should move to protected storage (Windows data protection); today it is in the application settings file.

## Device live readings and printer options, 4 November 2026

Branch `ai/feature/20261104-device-live-states`. Details: [`docs/features/device/live-readings.md`](docs/features/device/live-readings.md).

- [x] Show the readings the application already parses but did not surface, as read-only chips under the Control heading: Wi-Fi signal (`wifi_signal`), air duct mode (`device.airduct.modeCur`), the configured open-door reaction (`xcam_door_open_check`) and the installed nozzle per extruder. Each chip is hidden when the printer does not report the value.
- [x] Localize the new strings, with Cantonese entries and refreshed coverage; document the feature in English and Cantonese.
- [x] Add `tests/device_live_readings.test.mjs`: compiles the real standard-library header and pins the wiring to the parsed fields (passes with g++; fails with `--negative`).
- [x] Offer Print Options whenever the printer reports support for any option the dialog can show, so a printer that reports only filament tangle, nozzle blob, foreign-object, displacement, air purification, snapshot or save-to-storage support still reaches them (applies to the H2C too).
- [x] Offer Safety Options for idle heating protection on models whose configuration does not enable the safety dialog (H2D, H2S, H2C), without duplicating the door-open check that Print Options already holds for them.
- [x] Show a live door open or closed reading as a beta chip, from bit 23 of `home_flag` or `print.stat` (community protocol notes). Not yet checked against a real printer.
- [ ] Show chamber fan speed: the value defaults to zero when unreported, so an unreported fan cannot be told from a stopped one. Needs a "reported" flag in `DevFan` first.
- [ ] Enable `support_safety_options` or `support_first_layer_inspect` for the H2 family only with evidence from a real printer; both are `false` in the shipped printer configurations and were left unchanged.
- [ ] Native build of this change: not run here, because a Release build was in progress in the main checkout.
- [ ] Verify the strip, the Print Options entry and the Safety Options entry on a real H2C and on one other model, and capture the strip in English and Cantonese.

## Upstream port, 20 October 2026

Branch `claude/bambu-express-print-mode-jkx766`.

- [x] Compare upstream `bambulab/BambuStudio` with this branch: tag `v02.08.04.61` and the recorded `master` tip `da8b44ee` are ancestors; three `master` commits are newer.
- [x] Port `88ec97c2` (preset setting-id type routing fix) and `79df7ae3` (build-fix includes); g++ syntax check of the four touched units passes on Linux.
- [ ] Port `47a13eeb` (Windows ARM64 and ARM64EC build support): deliberately not done. This fork ships x64 only and seven of its files conflict with the rewritten build; revisit only with an ARM64 build target.
- [x] Integrate the port into `main`: fast-forwarded from `a1831855` to `464c843e2` and read back on the remote; "Windows build and release" run 882 (`main`) and run 881 (branch) were in progress when this was written.
- [x] Read runs 881 and 882: both "Windows build and release" runs completed with success, and run 882 published `md3-v240` (package `2.8.4882`, target `464c843e2`) as a normal, non-draft release with `Setup.exe`, `RELEASES`, `BambuStudioMD3-2.8.4882-full.nupkg`, `Setup.exe.sha256` and `BambuStudioMD3.cdx.json`, read back from the releases API.
- [ ] Install `md3-v240` on the Windows host through its updater or installer and verify the installed version.
- [ ] Pre-existing red checks, unchanged by this port and red on the `main` baseline too: the Home Assistant UI boundedness CMake contract, `offline-render.test.mjs` (headless Chrome does not start in this container), two catalog checks that need `gh` GraphQL, the version-history, splash-date and narrow-literal contracts.

## Express print mode and Melody creator, 19 October 2026

Branch `claude/bambu-express-print-mode-jkx766`, commits `aa27ab45`, `de1c809f`, `4ae74103`, `c98e08f8`, `b3927730`, `bf640f14`.

- [x] Add the `express_print_mode` process option, persist it, invalidate only the G-code export on toggle, show it in the Special mode group, and use a 60 s preparation allowance in the time estimate.
- [x] Guard the unconditional preparation sections of all 29 Bambu Lab start G-code templates with a reviewed, idempotent script and a template contract that resolves every template in express and normal mode.
- [x] Mirror the option in the Send print job dialog, force the leveling, flow and offset rows off while it is on, send every preparation flag off, and follow it on the multi-machine page and the automation bridge; native readiness fixture and dialog wiring contract pass.
- [x] Add the Melody creator: the M1006 model (229 fixture assertions), the Material dialog, the File menu item, catalog registration with 79 English and Cantonese messages, and the localization contract.
- [x] Write both feature articles with Cantonese twins, index them, extend the print actions article, regenerate the offline bundle.
- [x] Rewrite the README as a tabbed page with both features first and the old status log archived verbatim.
- [x] Read the hosted Windows build verdict for the code commits: runs 873 (`aa27ab45`), 874 (`de1c809f`), 875 (`4ae74103`) and 876 (`c98e08f8`) of "Windows build and release" completed with success. Runs 877 (`b3927730`) and 878 (`bf640f14`) completed with success as well, so every commit on the branch has a green hosted build.
- [ ] Run the dialogs in the built application on a Windows host and capture them: the Express print mode row, the forced-off rows, Slice again after a toggle, the Melody creator with a preset loaded.
- [ ] Play an express start and a melody on a physical printer; confirm the M1006 parameter meaning and the tick length, and correct the article if they differ.
- [ ] Push the wiki pages (Express-Print-Mode, Melody-Creator, Home entry) that this session wrote but could not push: the wiki repository is outside the session's authorized set.
- [x] Integrate the branch into `main`: with the maintainer's permission, `main` was fast-forwarded from `6dc72bba` to `abc6b8ea` and read back on the remote. The two landing pushes carried a `[skip ci]` tip commit, so no release build ran for them; the correction `47997e75` ran "Windows build and release" run 880 with success and published release `md3-v239` (package `2.8.4880`) as a normal, non-draft release with `Setup.exe`, `RELEASES`, the full nupkg, the SHA-256 sidecar and the SBOM.
- [ ] Install `md3-v239` on the Windows host through its updater or installer and verify the installed version.

## Installer destination isolation, 9 October 2026

- [x] Move future Visual Studio bootstrap and PDF compiler defaults outside Squirrel's replaceable product directory.
- [x] Verify the bootstrap path regression passes, rejects the old path, and passes after restoration.
- [x] Migrate the affected machine through the Microsoft installer and install unchanged md3-v234 successfully.
- [x] Inspect the installed main window with an isolated profile and retain release-bound capture evidence.
- [x] Verify md3-v234 hosted interactive, control, and silent startup diagnostics remain visible and running.

## Dependency flag re-embedding, 7 October 2026

- [x] Deliver release path maps as C/C++ compile options so no dependency re-embeds a native backslash root from `CMAKE_C_FLAGS` or `CMAKE_CXX_FLAGS` (libpng `genout.cmake`).
- [x] Reproduce the hosted `Invalid character escape '\a'` with libpng's real template and prove the repair with a five-test configure contract.
- [ ] Confirm through a fresh hosted Windows dependency build that `dep_PNG` and every later dependency build under the Visual Studio generator.

## Redesign continuation merge, 7 October 2026

- [x] Prove every diverged redesign branch is contained in the preserved preparation tip `1fa14f33a` before merging.
- [x] Merge the preparation tip into main, resolving ten conflicts while keeping both sides' behavior and records.
- [x] Run the platform-neutral source, CMake and catalog contracts on both parents and the merged tree; the merge adds no failure of its own.
- [ ] Repair main's preserved unfinished security wiring (`MainFrame::open_service`, `GUI_App::school_credentials()`) so the merged tree can compile.
- [ ] Build the merged tree through both root entrypoints and verify its unsigned package bytes.
- [ ] Obtain native interaction and screenshot evidence for the merged redesign.

## Source consolidation, 6 October 2026

- [x] Integrate every reviewed local source continuation and prove its ancestry against pushed main.
- [x] Verify both triggered hosted workflows for d12a00862633e50865d908dab26908ef892f3a43.
- [x] Leave only the primary working directory registered, preserving dependency caches and exact archival tags.
- [x] Open issue 60 with unfinished implementation and acceptance ownership.
- [x] Verify a lossless deduplicated backup replacement and retire the three superseded archives after independent restoration proof.
- [ ] Resolve the two unregistered directory remnants without bypassing the rejected removal operation.
- [ ] Complete current native compilation and product acceptance in issue 60; hosted green status is narrower evidence.

# Current reliability repair

- [ ] Verify Prepare section transitions, wheel/keyboard/search reveal and final-row access in the hosted candidate.
- [ ] Verify native popup, canceled preset and interleaved filament-slot repairs in the hosted candidate.
- [ ] Verify full-width crash diagnostics and encrypted matching symbol delivery through a completed hosted run.
- [ ] Reproduce and eliminate the reported crash path, or retain the exact unresolved evidence.
- [ ] Integrate verified work into main, verify delivery and complete task-owned preservation and cleanup.

Source repairs and focused checks exist; these items remain unticked until their runtime and delivery requirements are satisfied.

# Roadmap

## Update check fix (issue #46), 6 October 2026

- [x] Source fix: the release check compares `published_at` with `SLIC3R_BUILD_TIME_UTC` through the header-only `AppUpdateCheckPolicy` instead of reading the build host's local-time stamp in the user's time zone, and an installed copy with "Update automatically" on asks Update.exe at every check, which compares package versions. A background update shows only the ready banner or one non-blocking failure notice per release; only a manual check opens the download dialog or the newest-version message ([App updates](docs/features/windows/app-updates.md)). `tests/app_update_check_policy_test.cpp` passes with g++ and clang++ under the `UTC`, `America/Toronto` and `Asia/Hong_Kong` time zones, and the updater and quiet-prompt contracts pass.
- [ ] Native compile of `GUI_App.cpp` with the policy: pending the hosted Windows build.
- [ ] Installed copies built before this fix keep the old comparison and must be reinstalled once from the latest `Setup.exe`; the release capture below confirms the corrected update and restart.

## Exact-main production and actual startup, 6 October 2026

- [x] Complete the exact root build retry at cc059003d with unchanged source and an immutable invocation receipt.
- [x] Preserve reviewed preparation at 1fa14f33a with 71 focused offline checks and all 55 declared states covered.
- [ ] Complete the running exact-main installer and independent package verification.
- [ ] Identify the failing startup initializer, then obtain a real shell and screenshots; two distinct attempts exited before inspection.
- [ ] Complete visual verification and default-branch delivery of the retained redesign.

## Exact-main production verification, 6 October 2026

- [x] Preserve independently reviewed inspection preparation and the six negative article/link checks on the redesign branch while the immutable main producer runs; no runtime acceptance is inferred.

- [x] Preserve the reviewed build repairs on main at `cc059003d362b87d53786152ee8c28621d9c2813` and verify the remote reference.
- [x] Preserve the separate redesign candidate and its successful root-build, root-installer and package-byte receipts without treating them as main acceptance.
- [ ] Finish the isolated exact-main root build started at `2026-10-06T13:55:51Z`; inspect the actual terminal source-identity result.
- [ ] Run the exact-main root installer entrypoint and independently verify its complete unsigned Squirrel output set and source provenance.
- [ ] Deliver the final exact-main evidence and continuation record with remote-reference proof.
- [ ] Complete the full native redesign and permitted built visual review, preserving all existing behavior. This remains separate from build-only acceptance.

Earlier delivery sections retain their dated evidence. A completed script check
does not establish production, runtime, installer-execution or release success.

## Independent preparation while production runs

- [x] Preserve the nine-boundary source-bound review queue and independently verify its live-regex restoration semantics.
- [x] Repair the actual Cantonese companion index and verify the positive case plus six missing-link/article negative cases.
- [x] Implement and independently review bounded plans, tuple comparison and private evidence consistency validation, with all 55 declared states covered.
- [x] Preserve the first visible startup failure and add independently reviewed target-exit observation before teardown; offline checks pass.
- [ ] Finish the exact `cc059003d` root build and installer with source-bound package verification.
- [ ] Diagnose startup using the observed target exit and execute the genuine built review matrix; visible inspection is authorized but the first target exited before inspection.

## Complete native interface refresh, 6 October 2026

- [x] Preserve explicit composition contracts for 28 surface groups and retain all 1,204 existing feature-obligation truth states.
- [x] Document reviewed appearance reversal without resetting user data or removing functional/build fixes.
- [ ] Finish source implementation across shared controls, Prepare, renderer, Monitor, Preferences/setup and readers, including independently reviewed repairs.
- [ ] Finish caller-owned fields, Print setup, device popups, live notifications, Workspace, calibration child pages, confirmations, shell tabs and embedded composition.
- [ ] Compile the exact combined native source and produce the genuine unsigned Squirrel installer through both root entrypoints.
- [ ] Verify package bytes, versions, source identity and hashes without executing an installer under the current scope.
- [ ] Obtain authorized native interaction, screenshots and the complete language/theme/viewport/scale matrix before claiming visible completion.
- [ ] Deliver completed changes to verified remote main and retain incomplete work safely.

## Current review and build receipts, 6 October 2026

- [x] Combine independently reviewed local inspection provenance and atomic containment repairs, pass 26 non-window checks and validate the actual immutable build receipt without launching.
- [ ] Complete genuine initial-shell inspection before expanding the nine built-review boundaries; the first authorized attempt produced no probe or screenshot.

- [x] Deliver the OCCT export repair and pass application configuration on the exact root retry at `05dd932d4`.
- [x] Deliver exact generated-route LF identity with eight disposable Git assertions at `d4d4bb13b`.
- [x] Record the `4147ca9ee` root build exit 1 and independently verify both subsequent nozzle compiler repairs, including real-header negative cases.
- [x] Complete exact `build.bat /s` with both nozzle repairs at `a28944e3c`: exit 0 at `2026-10-06T13:04:12Z`.
- [x] Match the generated 310-article documentation bundle and both compiled catalogs against current source.
- [x] Complete exact `build-installer.bat /s` at `a28944e3c`: exit 0 at `2026-10-06T13:18:59Z`.
- [x] Independently verify all 13,639 SBOM files, bundled articles/catalogs, package metadata and unsigned installer bytes.
- [ ] Complete real built language/theme/scale/focus/scroll evidence; current source checks do not establish it.

- [x] Record exact root exit 1 at `5e3f28274` and the OCCT generated-config escaping diagnostic at `2026-10-06T08:44:32Z`.
- [x] Deliver concurrent diagnostic capture and child-only MSBuild node lifetime repair to verified `main` at `8dc8bff80`.
- [x] Repair the OCCT source export without weakening compiler path mapping and prove configuration succeeds on the root retry.
- [ ] Complete shell focus/drag and confirmation repair reviews and native verification.
- [ ] Finish the new design articles' Cantonese companions, indexes and accurate change receipts.
- [x] Independently review and verify the catalog repair at `7a681fd0f`: eight focused tests and the terminology check pass without removing existing keys.
- [x] Reconcile the 50 documentation language findings and pass strict language integration after the independently tested PowerShell 5.1 empty-report repair.

## Build bootstrap repair, 6 October 2026

- [x] Route wx relocatable-prefix replay through the existing per-patch proof, with ten actual nested-Git/template fixture assertions and preserved conflicts.

- [x] Stream native repository-command stdout into the transcript without weakening failures, with four echo/exit/exception fixture assertions.

- [x] Make OpenCV partial patch sequences repeat-safe using forward/reverse proof, with nine Git/CMake fixture assertions.

- [x] Compare application cache prefixes as exact values and bind configuration reuse to source/toolchain/dependency content, with fourteen fixture/stub assertions.
- [x] Preserve/reset owned CMake discovery cache without wiping objects; prove two-prefix discovery with seven real configure-only assertions.

- [x] Validate Squirrel warm-cache bytes, including hidden files, against its pinned archive and preserve invalid prior caches, with twelve fixture-only assertions.
- [x] Validate exact RELEASES hashes/lengths and promote one coherent output set with recoverable prior outputs, with eleven fixture assertions.

- [x] Pin clean source before compilation, include nonignored untracked files, and reject source changes before packaging/build-only success, with eleven focused mocked-Git assertions.

- [x] Detect paired Strawberry tools instead of accepting unrelated pkg-config.
- [x] Preserve installed packages during bounded winget installation recovery.
- [x] Preserve exact producer exit codes and verify both entrypoints with a stub producer.
- [x] Run focused script regressions: nine bootstrap assertions and six forwarding assertions.
- [x] Bound nested dependency MSBuild/compiler concurrency, preserve its budget through OpenSSL include order, and verify twenty-one focused script-mode/stub assertions.
- [ ] Complete the reconciled native build and installer production; script checks do not prove these outcomes.


## Historical delivery pass, 5 October 2026

Current source: `600b38a7d1955c694433a8f1b8c5aa39e35d36bc`. Production configure has advanced beyond the earlier path-with-spaces blockers. The Cantonese catalogue production target completed with 7,991 entries and the offline documentation bundle completed. Native GUI compilation is currently running; no successful final native compile, package or release verdict is claimed. Intended release `md3-v228` and package `2.8.4814` remain pending, including exact target and downloadable-asset proof.

No test, lint or verification suites were deliberately launched. The inherited DeviceWeb production command did attempt its `tsc -b` type stage once and failed because ancestor-workspace TypeScript resolution interfered before bundling. The production route now disables ancestor workspace discovery and invokes local Vite directly. This pass therefore does not claim zero attempted checks or any passing type-check verdict. Runtime interaction, installer execution and screenshots were not performed. The maintainer's selected closure criteria remain implementation on main plus verified release delivery, not runtime acceptance.

- [x] Reconcile preserved continuation source and integrate bounded delivery repairs at the recorded receipts in HANDOFF.md.
- [x] Recover the native documentation browser, scheduled settings and bulk actions on the seven explicitly named collections.
- [x] Complete production catalogue generation (7,991 Cantonese entries) and offline documentation bundling.
- [ ] Obtain successful final native GUI compilation; production compile is running.
- [ ] Package the intended source as unsigned Squirrel `2.8.4814`.
- [ ] Push current final delivery records to main and prove the exact remote reference.
- [ ] Verify unique non-draft `md3-v228`, its intended source and all required downloadable assets before closing eligible issues.
- [x] Archive and verify the exact cleanup inventory, then remove only inactive, clean, ancestor-proven task-owned candidates. See the 6 October closeout report: 21 local branches, 17 remote branches and nine directories removed.
- [ ] Resolve the companion license/HACS decision separately; Bambu Studio issue #16 client delivery does not resolve it.

The scope and limits of the three recovered modules are recorded in HANDOFF.md and their feature articles. Historical runtime-acceptance checkboxes below retain their original meaning; delivery status does not silently tick runtime proof.

## Responsive workflows and local history (issue 56, 4 October 2026)

Historical preservation record: these source branches have since been reconciled into the combined revision above. The original runtime-acceptance checkboxes remain open because that evidence was not produced; they are distinct from the selected delivery closure criteria. See [the current continuation record](CLOSEOUT_PROMPT.md).

- [ ] Menu lifetimes and printer switching: preserve implementation, complete the named gaps and native acceptance checks.
- [ ] Independent settings drafts: preserve implementation, complete the named gaps and native acceptance checks.
- [ ] Prepare scroll ownership: preserve implementation, complete the named gaps and native acceptance checks.
- [ ] Readable date formatting: preserve implementation, complete the named gaps and native acceptance checks.
- [ ] Detached import and automatic simplification: preserve implementation, complete the named gaps and native acceptance checks.
- [ ] Quiet workflow defaults: preserve implementation, complete the named gaps and native acceptance checks.
- [ ] Camera continuity and digital view controls: preserve implementation, complete the named gaps and native acceptance checks.
- [ ] Unified local history and printer incidents: preserve implementation, complete the named gaps and native acceptance checks.
- [ ] Reconcile candidates, build the exact native application, verify all required visual/interaction tuples, and deliver the unsigned Squirrel release.
- [ ] Integrate completed work into main and remove only archived, fully merged, remotely proved task-owned candidates.

## MCP and CLI automation

- [x] Pass 24 hosted managed checks, including actual stdio/HTTP exchanges, at `cd13252c5` in run `37040835823`; this does not verify native runtime or physical printers.
- [ ] Bundle stdio and authenticated Streamable HTTP MCP with a shared CLI.
- [ ] Expose validated live-project and configured-printer operations through a same-user native bridge.
- [ ] Support isolated headless slicing, progress, cancellation, and export.
- [ ] Verify protocol, CLI, native bridge, slicing, and simulated-printer behavior on hosted Windows runners.
- [ ] Verify the exact installed release and record physical-printer limitations separately.
- [ ] Verify explicit native plate selection, model STL export, completed slice references, concurrent clients, and running-job cancellation.

## Native interface completeness and slicing actions

- [x] Compile the const state-color lookup repair through the actual production job `111252033608` in run `37139881377` at `75770f71`; packaging also passed. Complete workflow publication and installed behavior remain pending.
- [ ] Reconcile the independently advanced `main` at `0c967a557` without losing entrance motion or caption title following; verify the final combined source and stacked Plate Settings geometry. Three predicted conflict paths and acceptance scope are recorded in `docs/features/automation/integration-readiness.md`.
- [x] Check the requested upstream updates: fetched default `master` tip `da8b44ee34dd349f2ae0df3f1cbae366df482354` is already an ancestor of both integration source `667ae19a1` and remote main `0c967a557`, with zero missing commits. No product merge was necessary.
- [x] Classify native desktop lookup results without weakening ownership acceptance: hosted contracts `37139896660` passed and authenticated diagnostic `37139898854` at `75770f71` observed null `GetThreadDesktop` with native code 0, verified exact thread ownership and teardown, and no continuation. Product startup remains unverified.

- [x] Pass 25 pure temporal-observation contracts at `414e7d81` in hosted run `37103221335`, with exact result and five source hashes verified; rendered animation remains excluded.
- [ ] Resolve startup ownership/timing observation after strict symbols succeeded in run `37102257995`; prioritize green combined verification before further feature work.

- [x] Verify standalone 150%/144 DPI provisioning and original display restoration in run `37096062899` at `54ff825c0`; 13 lifecycle cases passed. Product rendering remains unverified.
- [x] Pass 46 canvas checks, 68 preview geometry/timing checks, 55 source tests and eight slicing contracts at `4436c7f91` on hosted run `37056354867`; this does not establish native-service or rendered correctness.
- [ ] Repair the static wxWidgets focused-target link configuration and ambiguous preview `ImGuiWrapper::begin` call, then verify the combined candidate.
- [x] Pass complete focused run `37085341046` at `6bc6656ef`, including native services, seven cancellation-observation tests and three fixture-path tests; installed behavior remains unverified.
- [x] Privately review 84 encrypted Settings controls from `37085955337` and identify the exact scale selector; this establishes discovery only.
- [x] Observe one active hosted monitor and 13 supported modes up to 1920x1080 in read-only run `37089435143`; this proves capabilities only.
- [x] Verify fixed 1920x1080 provisioning, 125%/120 DPI selection, original 1024x768 and 100%/96 DPI restoration, and contained termination in standalone run `37091384649`; hosted contracts passed 7/7.
- [x] Verify literal source-executable resolution and nested containment in run `37093959893`: 10/10 cases passed in 12982 ms, including four malformed path rejections and an actual checkout-SHA match. Settings was untouched.
- [x] Pass 11/11 hosted lifecycle cases in 13615 ms at `b282a05c14c54c8063f31f38b2605bbd8b9206b6` in run `37094628859`, including diagnostic control geometry, with verified cleanup and no Settings mutation; this is not product UI evidence.
- [x] Pass 18 cancellation-observation contract cases in hosted run `37095515540` at `18d6f1c3f60ec8d34d70829d3ca7e056edf244fa`, including deliberate production epoch-validation mutation; installed cancellation remains unverified.
- [x] Verify standalone150%/144 DPI at1920x1080 in run `37096062899` and200%/192 DPI at1600x1200 in run `37096376814`, with original display restoration; lifecycle13/13 and14/14 passed. Private preselection images confirm offered options, not product rendering.
- [x] Pass nine minimum-observation contracts and fourteen lifecycle cases at `e23e708d6`, then seven Python and four native desktop-rejection cases at `23cf74f62`; exact receipts are retained, product behavior remains unverified.
- [ ] Capture the observed native minimum frame/client tuple and separately verify interactive minimum tracking.

- [ ] Add local personal-vocabulary JSON import, replace and clear with bounded validation, local persistence and original-wording restoration.
- [ ] Provide search and an anchored regex builder in every reachable context menu, nested menu and chooser.
- [ ] Repair empty search states, per-control query isolation, keyboard focus and Escape handling.
- [ ] Verify hidden and clipped text at normal/minimum dimensions across language, theme and display-scale combinations.
- [ ] Diagnose unintended slicing cancellation while preserving explicit cancellation and stale-result protection.
- [ ] Add Slice and Print and Slice and Send beside Print, bound to a successful current plate result.
- [ ] Complete independent Astra review and hosted native interaction evidence.

## Native motion and responsiveness

- [x] Pass fourteen real wx animation event-loop cases with 95 assertions and the specific compiled Stop mutation in hosted run `37100814236` at `a266dbbf5`; preference acquisition is injected and product pixels remain excluded.

- [ ] Extend shared native transitions with real elapsed-time animation and reduced-motion support; policy/lifetime foundation c309da8a is source-reviewed and integrated, hosted verification pending.
- [ ] Animate native control states and tab indicators, panels/dialogs/tooltips, root/nested/canvas menus, notifications and progress; preserve immediate semantics and reduced-motion behavior.
- [ ] Move practical blocking I/O from UI handlers into lifetime-safe background operations.
- [ ] Complete independent defect review and hosted regression evidence for motion and asynchronous paths.
- [ ] Verify the final integrated `main` revision with green hosted checks.


## Official-source reapplication

- [x] Prove the diagnostic candidate reached remote `main` at `acd4c0489fc2952e62b27315cd93502484fe6ca2` and the hook-copying repair reached remote `main` at `73d50e270fa10da2015f17240c652e7cf872cd4b`.
- [x] Pass 10 hosted diagnostic contracts and 36 driver checks, including parsing and manifest negative cases, in run `36349497764` at `acd4c0489`.
- [x] Record four natural startup exits `0x80070057` with verified teardown and zero screenshots in run `36348272737`; this observes the failure but does not establish its cause or a file-opening fix.
- [x] Integrate the fresh official-source candidate, bounded model observation, and exact 3MF model-state probe on `main` at `e2c7d6ab6d55354b48504618c1486285c043d63a`.
- [x] Diagnose the installed `md3-v125` startup attempt at `0ff1ffdbd`: run `36345897684` recorded natural exit `0x80070057` after 20 seconds with validated holder and desktop identity and teardown. No image or matching diagnostic record was produced; cause remains open below.
- [x] Start from official `v02.08.04.57` (`f977235e6d736c4c0b650520ac5a5b72cbfe9244`) and preserve the separate baseline diagnostic change.
- [x] Record selected fork source paths, source blob IDs, official blob IDs, and review states in `docs/reapplication/source-manifest.csv`.
- [x] Reapply native controls, workspace and history, print and device flows, Model Creator, localization, website source, and supported Windows packaging source in separate commits.
- [x] Review the project-tab opening adapter for rejected loads, snapshot failures, rollback save targets, and internal Recent Projects entries.
- [x] Complete the scoped independent source review of the project-loading adapter at `e5fe62a1ed4f6516b79d5f755f89f62dd1e94977`; runtime verification remains open below.
- [x] Build the exact official-source candidate and fix verified build failures without dropping requested controls or menus. Build BambuStudio passed in run [36383765054](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36383765054) at `fda9ba2840c35f3aef500ab0810db9463fe0c0bf` (and earlier in run 36380880339 at `e3686f59c`), after the link fix in `ee8ab3eb1`.
- [x] Verify the hook-copying repair against the `CMakeLists.txt:224` configuration failure: run `36350056149` at `73d50e270` passed configuration and reached native compilation.
- [x] Resolve the repeated MSVC `C1041` PDB access failure in runs `36350056149` and `36350518177`; `/FS` was already present. `6bb896464` compiles without `/Zi` when `SLIC3R_MSVC_PDB` is off; native compile and package proof followed in run 36383765054 (release `md3-v135`).
- [x] Obtain the terminal verdict for production `main` run `36346636917` at `e2c7d6ab6d55354b48504618c1486285c043d63a`: failed at Build BambuStudio, publication skipped. Run `36345306787` (`a64ecc92d`) also failed at Build BambuStudio. Run `36345894046` failed at `Build slicer Win`, and its release publication was skipped.
- [ ] Package and install the exact built candidate through the supported unsigned Squirrel.Windows route. Packaging is done: [`md3-v135`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v135) targets `fda9ba284` with `Setup.exe` (708,598,272 bytes), the full `.nupkg`, `RELEASES` and `Setup.exe.sha256`. An isolated install of that package has not been verified yet.
- [x] Complete source review and five hosted checks for the exact-PID debugger route at `548ab63d8`; run `36350457096` preserved two validated restricted entries and verified owned teardown, without claiming a working GUI.
- [ ] Obtain a usable startup stack: run `36350457096` could not attach because the process was exiting (`0xC000010A`), with no attach marker, stack, or image. Investigate natural exit `0x80070057` without inferring its source cause.
- [ ] The packaged payload starts. A direct launch of the `md3-v143` payload exits -1 after 0.2 s because `BambuStudio.dll` fails to load (`LoadLibrary` error 126): the Ninja build skipped the dependency DLL copy, so the payload held `BambuStudio.dll` alone. With the OpenCascade, FFmpeg, GMP and MPFR DLLs added beside it, the same payload starts on a hidden desktop. The build now copies them for Ninja too, ships the Visual C++ runtime beside the app, and packaging refuses a payload that misses a DLL ([Payload DLLs](docs/features/releases/windows-release-supply-chain.md)). Stays unticked until a release built from that change starts, and until the installed `0x80070057` exit is re-checked against it.
- [ ] Compare saved-3MF opening on the official baseline and candidate under isolated profiles, and prove both opening routes from native model state rather than process lifetime or a filename.
- [ ] Exercise the focused project-tab rollback cases in `docs/reapplication/loader-adapters.md`, including named, Untitled, clean, and discarded dirty documents.
- [ ] Verify the requested native controls, print and device flows, Model Creator, workspace/history, localization, and website behavior in their built surfaces.
- [ ] Capture fresh, privacy-reviewed evidence tied to the candidate source and installed package.
- [ ] Measure actual native 100%, 125%, 150%, and 200% DPI tuples rather than treating requested scale or browser zoom as native DPI proof.
- [ ] Publish the English, Cantonese, and bilingual feature guide in the existing tabbed Pages site only after applicable packaged behavior is verified; link the exact verified release and leave the detachable camera widget as future work.
- [x] Document that `md3-v129` targets earlier `c7cb11752a65810e4b02f4124b4c4b22c8438218` and contains package version `2.8.4128`; it does not verify the fresh official-source candidate.
- [ ] Update release documentation and publish only after the build, runtime, and distribution checks reach verified outcomes.

## Dependency security alerts (issue #47)

- [x] Triage the 17 open Dependabot alerts (9 high, 8 moderate): none of the flagged packages ships in the Windows app or on the Pages site, and no vulnerable code path is reachable ([Dependency security alerts](docs/features/releases/dependency-security-alerts.md)).
- [x] Raise the device page's `js-yaml` and `nanoid` security pins to 4.3.2 and 3.3.18 (`75fc64c69`, on `main`); verified locally with the pinned Node and pnpm: frozen install passes and the built page is byte-identical.
- [x] Raise the device page's `undici` pin from 7.29.0 to 7.29.1 (GHSA-3wwx-pv8p-q78v, auto-dismissed alert #24) in `9eb6ee5d2`; verified locally the same way.
- [x] Dismiss the 13 unreachable alerts as `not_used` and the 4 already-fixed ones as `inaccurate`, each with its reason on the alert.
- [x] Hosted build accepts the new lockfile: the `device_page_build` step of runs [36611172274](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36611172274) (`75fc64c69`) and [36614198573](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36614198573) (`46792f02a`) logged "Lockfile is up to date" and built the page. The second run failed later in an unrelated C++ file from `8c1e4a5ab`, which `784d86ff3` repaired.
- [x] Ship the pins: [`md3-v170`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v170) (from `784d86ff3`) and [`md3-v171`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v171) (from `85a1d9e86`) carry all three, and `md3-v171`'s CycloneDX inventory lists the 16 device page files with the same SHA-256 values as the build from before any pin moved.
- [x] `tests/buildSpoolFromTray.test.ts` passes again: `0a0bb64c1` imports `../../i18nResources.ts` with its extension (it failed from `68f42a887` on), and all five DeviceWeb tests pass.
- [x] Re-enable the repository's dependency graph, which reported "disabled" on 2026-09-29: switched back on with the maintainer's approval at 22:03 UTC through `PUT /repos/{owner}/{repo}/vulnerability-alerts`, which enables Dependabot alerts and the graph and nothing else. The SBOM export answers 200 again.
- [ ] The graph re-reads the device page's manifests: its snapshot still dated from 2026-08-11 after the switch, so the next push that changes those manifests should refresh it. Until then, check lockfile versions directly.
- [ ] Decide whether to remove the unused npm `package-lock.json` from the device page: with the graph back on, every new advisory for a package in it raises another alert (#25 to #27 arrived on 2026-09-29 and are dismissed).
- [ ] Move the device page to vitest 4.x when its local tests are next touched; that clears GHSA-82fw-gwwq-j7x9 at the source instead of by dismissal.

## Faster hosted Windows builds

- [x] Find where the time goes: in run [36631880242](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36631880242) (`bb78abee1`) the compile step took 72 of the build job's 80 minutes, and sccache cached 99 of 795 compile requests; the other 696 use the precompiled header (`/Fp` 693, `/Yc` 3), which it cannot cache.
- [x] Keep the per-configure build-time stamp out of `libslic3r_version.h`, which nearly every source and the precompiled header include: it moved to `libslic3r_build_time.h`, included by three sources. Compiled by run [36645906111](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36645906111) (`84b96e720`).
- [ ] Reuse the last `main` build tree from the draft release `build-cache-windows`, in parts of at most 1,500,000,000 bytes, so Ninja rebuilds only what changed ([Build cache](docs/features/releases/windows-release-supply-chain.md#build-cache)). A local run of both scripts passes 34 checks, a Ninja check confirms only changed files rebuild after the round trip, and every `gh release` command they use works on the draft. Unticked until the first hosted `main` build saves a set and the next build restores it.
- [x] Measure the first warm build against the 80-minute cold build and record both runs: run [36739933076](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36739933076) (`eff5fe381`) restored the tree of `84b96e720` (23 files changed since), compiled in 3 min 4 s with 10 compile requests, and its build job took 12 min 44 s, against 71 min 53 s, 795 requests and 80 min 16 s in run [36631880242](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36631880242). It published `md3-v176`.

## Executable path buffer in the file association code (issue #49)

- [x] `associate_files` and `disassociate_files` take the executable path from `current_executable_path()`, which grows its buffer until the path fits, instead of passing the byte size of a `wchar_t[MAX_PATH]` to `GetModuleFileNameW`; `is_associate_files` no longer looks the path up (`d49b4ea68`). Compiled by Build BambuStudio in run [36609309787](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36609309787) and shipped in [`md3-v168`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v168).
- [x] `ui-md3/tests/module-file-name-size.test.mjs` refuses a `sizeof` byte count as the size of any `GetModuleFileName` buffer under `src/slic3r/GUI`; it failed on the three old calls and passes since `d49b4ea68`.
- [ ] Associate and then disassociate `.3mf`, `.stl` and `.step` in a running `md3-v168` or later on a test machine, and read the registry values back.

## Preview overlays and sidebar defects (issue #51)

- [ ] Notifications, the slicing card and the error banner keep clear of the legend dock; the status chip starts right of the plate strip; the All Plates Stats tile draws an opaque glyph and label; the view-mode combo and the time estimation card span the dock; the Ink Grouping card is sized from its content; the Objects list has no native header or frame (`856d92a2c`, [preview overlays](docs/features/gcode-preview/preview-overlays.md)). Compiled by run [36747308882](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36747308882) and published as `md3-v177` (package `2.8.4635`). Unticked until the Preview tab is captured from a release after slicing, in English, Cantonese and bilingual mode.
- [ ] Plate type shows its whole name at the default sidebar width (clipping inventory CJ-035, CJ-036): the dropdowns follow the row width (`e4a6c1ccb`) and the Plate Settings rows stack their label over a row-wide dropdown (`6994caf6f`), so the two longest plate names fit at 344 DIP. In source, checked by `ui-md3/tests/plate-settings-stacked-rows.test.mjs`; unticked until a release is captured.
- [x] Two reported items were already fixed in current releases (the dropdown arrows of the Slice and Print buttons, the gap under Plate Settings): the report came from an installation built on 2026-07-30.

## Ink wording (owner request, 2026-09-30)

- [ ] Every message the application can show says ink and Ink Dispenser: 94 English overrides added, 19 Cantonese values corrected, and `scripts/i18n/check_ink_overrides.py` checks all 663 messages that use an old word (`4ef3a9394`). Unticked until a release is read back in the three language modes.
- [ ] Text that never passed through the catalogue (dispenser names built from tables, names a printer reports, raw labels, web pages, the device page) says ink and Ink Dispenser (`3bb44bc5d`); `ui-md3/tests/ink-display-names.test.mjs` guards the tables. Left on purpose: the material type TPU-AMS, text the printer or cloud sends, dated history. Unticked until a release is read back.
- [ ] Decide whether the material type TPU-AMS is shown as ink wording too (it is stored in presets and 3MF files under that name).

## Native controls and dismissable prompts (2026-09-30)

- [ ] Seven more native control groups on the kit (dialog captions, message boxes and frames, single-line editors, image and swatch tiles, printer connection and lookup, the Parameter Table grid and search popups, ScalableButton). In source; unticked until a release is captured.
- [ ] "Don't show again" on the sync prompt and the new-ink prompt, reset by Reset all warning dialogs. In source.
- [ ] Show the material type TPU-AMS as "TPU for Ink Dispenser" wherever it is displayed, keeping the stored value (owner's choice). Merged in `2adc83c`; in source, unticked until a release is read back.

## Installer shortcuts (issue #52)

- [ ] One shortcut pair named Bambu Studio MD3 that starts the application; none for the regex helper. The launcher is marked aware of the installer and makes and removes its own shortcuts; the release job reads them back after installing. In source; unticked until a release passes that check.

## Every element in Material Design 3 and in three language modes (issues #43 and #45)

The new features of this line, with their status in one table, are listed under "New features in this
line" in the [README](README.md).

Ticks mean implemented, on `main`, and compiled by the Windows build (Build BambuStudio passed at
`fda9ba284`, release `md3-v135`). Behaviour in a running application is a separate box and stays unticked
until captures from a released build exist.

- [x] Every stock control on the Material Design 3 kit: 36 of 36 conversion contracts (`de1f25259`).
- [x] Cantonese catalogue complete against the extraction (7,632 entries); `Test-LanguageModes.ps1` fails on a missing message (`db39e3bb1`).
- [x] Drafted entries audited, including alignment with the `zh_TW` reference; misattached drafts removed and redone (`50e82299f`).
- [x] About 200 user-visible literals routed through the translation layer, with a literal scanner (`e3686f59c`).
- [x] Bilingual mode for native controls: registry of displayed English and its Cantonese, fit-aware decorator for labels, buttons, check boxes, group boxes, tooltips and native menus (`97133f71f`, `9b6baf096`).
- [x] Settings labels and Material menus show the second language (`97133f71f`).
- [x] Local web pages receive the local web language; page keys, placeholders and image text follow the mode (`08ae598e4`).
- [x] Feature docs (82 of 82) and changelog entries (592 of 592) in Cantonese; the command palette and the changelog viewer follow the mode (`e604fefc9`, `fda9ba284`).
- [x] Language checks run locally before a push; the workflow builds and publishes only (`e4fc4be11`).
- [x] Self-drawn widgets (tab strips, step indicators, switches and similar) show the second language (`adcf23a2f`; Build BambuStudio passed in run 36404928718).
- [x] The 3D canvas (gizmos, sliders, notifications) shows the second language, with a Traditional Chinese CJK font in Cantonese modes (`7bacc40ce`; compiled and published in release `md3-v138`).
- [x] The remaining 123 literals go through the translation layer or carry a recorded exception (`a479a3020`, `7bacc40ce`; the literal scanner reports none untranslated).
- [x] DeviceWeb, the ui-md3 site, the filament scanner page and Markdown tips follow all three modes (`68f42a887`; Build BambuStudio, including the DeviceWeb bundle, passed in run 36407429047).
- [x] The in-app changelog covers releases up to `md3-v154` (160 releases, 1,307 entries), with Cantonese text for every commit it lists. Verified on `md3-v159`: What's new in Cantonese mode lists 160 versions and 1307 changes, newest v154, every entry in Cantonese.
- [ ] The in-app changelog covers releases up to `md3-v164` (170 releases, 1,355 entries), with reviewed Cantonese for the 43 new commits; waiting for a release to show it.
- [ ] Canvas surfaces (gizmo panels, notifications, the Daily Tips panel) captured from an unmodified release in all three modes through the probe's `canvas-png` (`a40082726`); the dialog sweep now reaches Show Tip of the Day as a canvas panel and About in Cantonese mode. Waiting for a release.
- [x] Every context menu is the Material menu: text fields from a right-click and from the keyboard (a masked field never copies), copyable labels, web pages without the browser menu, and the What's new year field on the kit spin field. Verified on `md3-v169` by `scripts/md3/check-context-menus.py` in three modes: 8 of 8 requests per mode opened the Material menu; on `md3-v162` the same fields opened nothing on a right-click and the system menu from the keyboard.
- [ ] The last native-looking fields are on the kit: the appearance editor's size, letter spacing and line height (the kit field with chevron steppers, named Increase and Decrease in both languages), the colour picker's HEX and any-format fields (the kit field), and the object list's rename editor (a Material filled field). No native spin control is left, and the stock-control test refuses one. Waiting for a release.
- [ ] Every message box is the Material `MessageDialog`: the workspace panel, the appearance editor and the ink map swap go through `md3_message_box()`; only the five fatal-path boxes that fire before the Material layer stay native, and `message-boxes.test.mjs` refuses any other. Waiting for a release.
- [ ] Every tooltip is the Material plain tooltip (InverseSurface, InverseOn, the kit's small font, rounded on Windows 11), re-applied on theme changes; waiting for a release and a `scripts/md3/check-tooltips.py` run.
- [ ] Every prompt, chooser, busy notice and colour picker is a Material dialog: `TextEntryDialog`, `NumberEntryDialog` and `MultiChoiceDialog` on the MsgDialog shell, `BusyInfo`, and the Material colour picker with the recently used colours for every ink colour; waiting for a release and a runtime check.
- [ ] The last native controls are kit controls: a disabled button's tip (the Material plain tooltip), the web pages' notice bar (a Material banner), and the Workspace panel's tabs (`TextTabbar`), tables (`md3_style_data_view()`), checklist (`ListBox::EnableChecks()`) and calendar (the generic calendar in Material colours); waiting for a release and a runtime check.
- [ ] Every group box is `MD3GroupBox` (a Material outline and title), the bed shape shape chooser is the kit combo over a simple book, the sidebar extruder groups take the Material roles, and no dialog keeps a native OK or Cancel; waiting for a release and a runtime check.
- [ ] Every scrolled page, panel and kit list shows the kit scrollbar (`MD3ScrolledWindow`, `MD3ScrollBars`) instead of the Windows one, with the strip beside the content, dragging, paging while held and high contrast; waiting for a release and a runtime check that drives the Prepare sidebar, a settings page, Preferences and a long dialog and reads the layout probe's `scrollbars` records.
- [ ] Every table shows the kit scrollbar too (`MD3DataViewCtrl` for the Objects list, the project files list and the unsaved changes comparison, `MD3DataViewListCtrl` for the other tables), keeping the arrow keys for the selection; waiting for a release and a runtime check of the Objects list.
- [ ] Multi-line text boxes show the kit scrollbar through `TextAreaEditor` (every `TextArea`, the settings' G-code fields and the regex builder's sample and results): the edit control has no Windows bar and the kit strip follows its line counts; waiting for a release and a runtime check of a long G-code field and the update notes.
- [ ] HTML views show the kit scrollbar through `MD3HtmlWindow` (`wxHtmlWindow` is a scrolled window too): the body of a message box with a table or a link, System Information, About, the setup wizard's HTML pages, Helio's terms, the version policy notice and Send system information; `scrollbars.test.mjs` refuses a new `wxHtmlWindow`. In source; unticked until a release is scanned with `scripts/md3/scan-scrollbars.py`.
- [ ] Runtime check in English, Cantonese and bilingual modes from a released build, with captures of the main window, the Prepare sidebar, settings, Preferences, a dialog, a menu, a gizmo, the setup wizard and DeviceWeb. The layout probe's `language-audit` command lists every native label that still shows English only while its Cantonese exists.
- [x] Message dialog actions keep the full width of their labels instead of shrinking to "Left..." and "Rig..." (clipping inventory CJ-014, `9615c9418`): verified on the released `md3-v148` package, where the newest-version message draws "OK · 確定" whole in bilingual mode.
- [x] The search field keeps its full rounded end, the Config profiles list shows its rows, and the calibration labels stay English with the Cantonese in their tooltip instead of cutting it (CJ-015, CJ-017, CJ-018): verified on the released `md3-v150` package.
- [x] Keyboard Shortcuts section list and descriptions show whole in bilingual mode (CJ-016): still cut on `md3-v150`; `00b14ca67` takes back a pair the settled layout cannot show. Verified on `md3-v154` (target `00b14ca67`): every label and description stays inside the dialog.
- [x] Kit buttons show both languages again in bilingual mode (they went English only from `efaa98db2` on, seen on `md3-v150`; fixed in `00b14ca67`). Verified on `md3-v154`: "OK · 確定", "Close · 關閉".
- [x] The splash screen says when the running version was released, in all three language modes ([splash-release-date.md](docs/features/windows/splash-release-date.md)). Verified on `md3-v153` (target `1757d880f`): "Released 29 September 2026", "2026年9月29日發佈", and both in bilingual mode (`splash--*--md3-v153.png`).
- [ ] The layout probe reports a kit button whose label was drawn shortened (`truncated`, plus the C++ `type` of every window), so a sweep of every menu-reachable dialog in the three language modes can find the remaining shortened actions. Implemented with its contract test; stays unticked until a release carries it and the sweep has run.
- [x] Every field that draws a unit after its number (calibration, preset creation, extrusion calibration) keeps room for the number, and a centred field draws its unit after the number instead of under it, so the retraction step no longer reads "0.1/mm" (clipping inventory CJ-019, `a849963bf`, `f3aab6af1`). Verified on `md3-v154`: "0.1 mm/mm" with the unit after the number, in Cantonese and English.
- [ ] Section headers ("SETTINGS"), list and table column titles and placeholder hints show both languages in bilingual mode when they fit, and the language audit counts section headers (`87ec5c44c`, `f0fb0c297`). Implemented with contract tests; stays unticked until a released build is captured in bilingual mode.
- [x] Keyboard Shortcuts labels sit on the dialog surface instead of grey boxes (`466c24da9`). Verified on `md3-v154`.
- [ ] The layout probe no longer reports a dialog as clipped by its parent: only child windows are compared with the parent's client area (`f2110b6cc`), only windows a user can see are flagged, and rows scrolled out of view are not clipped (`2906c2820`).
- [ ] Notification links ("Restart to install update", "Retry", "Release notes") read "English · 廣東話" in bilingual mode when the pair fits a line of the notification. Implemented with its contract test; stays unticked until a released build is captured.
- [x] Message dialog bodies show both languages in bilingual mode instead of the English cut by a scrollbar with the Cantonese hidden (clipping inventory CJ-020, `2b8fa5d8b`). Verified on `md3-v153`.
- [x] Bilingual Preferences keeps every row inside its page: no sideways scrollbar, every row's list, slider and switch in view, and the wrapped row titles and descriptions paired within their 320 DIP wrap (clipping inventory CJ-021, seen on `md3-v151`; `2e80091ef` was not enough, `md3-v155` still scrolled sideways because the funny-level and emoji rows paired themselves outside the decorator; fixed in `dd95aace8`). Verified on `md3-v160`: the widest row ends at 556 px in the 560 px page and no sideways scrollbar remains.
- [ ] Layout probe counts each sizer border once (`dd95aace8`); `oversubscribed` figures from earlier dumps are inflated. Re-measure the Prepare and Preferences matrix on the next release.
- [x] Bilingual Preferences pages opened after the first move their rows down for every description that stacks English over Cantonese (clipping inventory CJ-026, seen on `md3-v155`, fixed in `a07353987`). Verified on `md3-v161` on the 3D and Other pages.
- [x] Re-check the bilingual Preferences search field hint on the Other page: one `md3-v155` capture showed it empty, the other four pages showed it. Not reproduced: `md3-v157` shows "Search settings · 搜尋設定" on that page.
- [x] The Prepare sidebar counts its section rail: the full process-settings tree keeps every value field inside the sidebar, and the Process title shows whole in Cantonese (clipping inventory CJ-023 and CJ-024, seen on `md3-v151`, fixed in `11cf45423`). Verified on `md3-v157` in English and Cantonese.
- [x] Units and separators show as themselves ("°C", "mm³", the What's new " · "), and paired section headers show whole ("SETTINGS · 設定"); both seen on `md3-v154` Temperature calibration, fixed in `32a36b134` (clipping inventory CJ-025). Verified on `md3-v158` in bilingual, Cantonese and English mode.
- [x] What's new date fields show their whole hint "YYYY-MM-DD / DD/MM/YYYY", and the preset chips move to a line of their own when the date row does not fit (clipping inventory CJ-027, seen on `md3-v158`, fixed in `1af648025`). Verified on `md3-v162` in English and bilingual mode; the chips start at the left of their own line (`3f304dded` makes the code say so).
- [x] Model Creator keeps every row at full size and its key buttons whole in every language mode: its form scrolls inside the dialog (clipping inventory CJ-028, fixed in `13dd18236`, verified on `md3-v165`: Add or replace key, Test key and Clear key whole, where `md3-v162` cut two and lost the third; no finding in three modes).
- [ ] Model Creator's four footer buttons show in the captures: on `md3-v162` and `md3-v165` they capture as blank boxes although the layout probe measures each at its full minimum (clipping inventory CJ-030). Cause found and fixed in `108259a2a`: they were never repainted after the dialog's last layout. Unticked until a release capture shows them.
- [x] Smart home's Close button gets its full width in English and Cantonese mode (clipping inventory CJ-029, fixed in `e5faf503d`: a kit Button's first-paint style now lays its parent out again when it widens the button; verified on `md3-v165`: 70 px in English and 64 px in Cantonese, where `md3-v162` drew 59 px).
- [x] The layout probe measures placeholder hints against their field, so a cut hint is reported by the sweep rather than found by eye (CJ-027 passed a nine-dialog sweep with no finding). Implemented with its contract test (`ui-md3/tests/layout-probe-hint.test.mjs`): the record carries `hint`, `hint_width` and `hint_clipped`, and the sweep and the report count `hint_clipped`. Verified on `md3-v162`: every bilingual sweep dump carries the fields, 354 hints measured, none cut.
- [x] An empty message stays empty in Cantonese mode instead of becoming the catalog header: settings fields without a unit show their number, and nothing shows "Project-Id-Version: ..." (clipping inventory CJ-022, seen on `md3-v151`, fixed in `c591f1b39`). Verified on `md3-v157`: the auto-fill row has no description, and the Prepare dump shows the "10" and "1" boxes 89 px wide (0 px on `md3-v151`) with no label carrying the header (8 on `md3-v151`).
- [x] Wrapped Cantonese never starts a line with closing punctuation such as "。" (seen on `md3-v151` in the "Update automatically" description, fixed in `c7309b889` with its contract test). Verified on `md3-v157`: that description now breaks before "動。" instead of starting a line with "。".
- [ ] Wrapped Cantonese never ends a line with opening punctuation such as "「" and never splits an emoji across lines (same fix and contract test). No release capture shows either case yet.
- [ ] Independent human review of the agent-drafted Cantonese, starting with print safety, account, networking and destructive flows.

## Deliberate exclusions

- [ ] Keep the detachable live-camera widget as separate future work; it is not implemented in this reapplication.
- [ ] Revisit historical screenshots only as historical records. They do not verify the new candidate.
- [ ] Revisit the legacy NSIS source-build installer only if a separate requirement establishes a need for it. The selected route is Squirrel.Windows.


## Earlier roadmap retained for continuity

The following record is retained from `c5df6199e1a83b1c94be12e999c0b322fded8730`. Its dated statements describe that earlier baseline; the current reconstruction status above and its verification record take precedence. Unfinished entries are preserved, not newly adopted into the current scope.

<details>
<summary>Earlier record</summary>

# Roadmap

## In progress

### Bambu Studio 2.8.4.57 and native project workflows (2026-09-26)

- [x] Reconcile upstream `v02.08.04.57` at `f977235e6d736c4c0b650520ac5a5b72cbfe9244` with this fork's native UI. The reconciled baseline compiled before the build route moved to GitHub Actions.
- [x] Include the full `DevNozzleMappingCtrl` definition in `SendMultiMachinePage.cpp` (`fbb5e75`). The superseded `md3-v120` release targets this repair, but the later feature candidate still needs its own verdict.
- [ ] Build the complete current source candidate on GitHub Actions, verify the unsigned Squirrel release, and confirm the installed version. The newer print, LAN, Model Creator, workspace, and portable-history changes have not yet received that verdict.
- [ ] Verify and capture the localized filament menus, remembered left/right nozzle grouping, quick swaps, one-shot Slice and print setup, fan motion, and camera autoplay from the exact packaged binary.
- [ ] Verify LAN inventory, pairing, authenticated local dispatch, cancellation, per-device outcomes, and supported multi-nozzle mappings on the packaged binary and available printer hardware.
- [ ] Verify all four Model Creator providers, both bundled renderers, local credential handling, preview retention, and explicit plate import. Live provider and hardware evidence must be labeled separately from simulated checks.
- [ ] Verify that Model Creator opens responsively while it validates retained meshes on a background worker. The source change is written; a hosted packaged-binary timing and GUI check is pending.
- [ ] Verify the Prepare sidebar's Ink, Process and Objects tabs, search controls, keyboard access and narrow-layout reachability on the exact hosted package. The source change is written; a hosted build and genuine captures are pending.
- [ ] Verify `.bambu-workspace` opening, member save/recovery, checklist and calendar reminders, daylight-saving behavior, and portable 3MF history on a fresh profile.
- [ ] Measure the affected native UI at normal and minimum sizes in English, Cantonese, and bilingual modes, light and dark themes, and 100/125/150/200% scale. Keep genuine captures tied to the built source and binary.
- [ ] Publish an English, Cantonese, and bilingual feature guide in the existing tabbed Pages site after the current-source release and installed version are verified. Link the verified release and detailed feature articles; describe the detachable camera widget as future work only.
- [ ] Finish delivery from the source and hosted verifier integrated into `main` at `181de2e669aa3b7b243a206372790fd543515ccb`: obtain a terminal verdict for [run 36287411091](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36287411091), verify its release and isolated install receipt, add runtime evidence, then complete preservation-first cleanup only for ownership-proven task work.

### Requested follow-up after this release

- [ ] Add a detachable desktop widget for the full live camera stream. First prototype it in the existing wxWidgets application using the supported camera playback and authentication path. Confirm printer switching, manual stop, reconnection, privacy, keyboard access, and window-state persistence. Record a concrete limitation before considering a companion runtime. This follow-up is not implemented or verified in the current candidate.

### Preferences build repair (issue #38, 2026-09-25)

- [x] Replace the removed `TabStrip::SetSelection` call with stable-ID activation in Preferences.
- [x] Close the Command Palette documentation loop that caused nested-function compiler errors.
- [x] Replace the absent preset `export` bitmap fallback; build Release locally and verify Preferences opens and switches to General on a hidden desktop.
- [x] Retain visually reviewed before/after captures and source/build hashes under `docs/screenshots/preferences/tabstrip-fix/`.
- [ ] Verify the final hosted Windows build, Squirrel package, release assets, and issue resolution. [Run 36210592947](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36210592947) was in progress when this checklist was updated.

### Every element Material Design 3, every clipping defect fixed (issue #32, 2026-09-05)

Tracked on issue #32 and Discussion #33. Ticks mean implemented, guarded and compiled; runtime
captures are a separate box and stay unticked until they exist from the real built artifact.

- [x] `build.bat` is our own CMake pipeline (upstream `build_win.bat` retired); six bootstrap
      defects fixed on a fresh host; Mesa fallback staged in build-only mode.
- [x] 548 `wxStaticText` sites retyped to kit `Label` by committed codemod; Label seeds MD3 roles.
- [x] 7 `wxRadioButton` sites on kit `LabeledRadioButton` + `RadioGroup` with accessible peer.
- [x] Multi-line `wxTextCtrl` views on kit `TextArea`; single-line strays on `TextInput`.
- [x] `wxListBox` on kit `ListBox`.
- [x] 11 `wxBitmapButton` sites on kit icon `Button` / `RadioBox`; `Button::SetIconBitmap`.
- [x] `wxStaticBitmap` inventory committed; 12 clickable holders are kit Buttons; 17 rasters are
      Material glyphs; 9 clickable content images carry written reasons.
- [x] Remaining 32 glyph + 15 badge runtime-state static bitmaps rendered as Material glyphs, or
      recorded as content with a written reason; 8 never-populated holders deleted.
- [x] 16 unclassified static-bitmap rows judged (triage now holds only data and md3-rendered).
- [x] `Button` Material by default (Outlined at first paint; Checked state for Outlined/Text).
- [x] Button call sites that hand-style with the legacy palette moved to variants (201 runs in 47
      files by committed codemod and six by hand; 9 partner-branded Helio runs remain as a
      recorded deviation behind a shrink-only ratchet).
- [x] 15 pinned density reads on `Metrics::active()`; `ImageSwitchButton` retoned.
- [x] ImGui canvas chrome literals on MD3 roles.
- [x] Runtime layout probe (`LayoutProbe`) and report reader.
- [x] 21 unscaled pixel sizes on `FromDIP`; triple-ellipsize label fixed; guards added.
- [x] Task branch merged into the primary tree and compiled with our `build.bat` (attempts 8, 10 to 13
      green on this host; two red attempts, 9 on a missing include, fixed in-tree).
- [x] Layout-probe tuple matrix run on the real binary (12 tuples, Prepare + Preferences, 24 dumps
      per build, attempts 8, 10, 11 and 13); ten inventory rows CJ-001..CJ-010: six (CJ-005..010) verified
      from captures, four high-DPI rows (CJ-001..004) fixed and guarded but unverifiable on this
      96 dpi host, which the inventory records.
- [ ] Baseline and after captures, light and dark, for every converted surface under
      `docs/screenshots/md3-everything/`; README canonical images refreshed.
- [x] Gizmo rail and scene toolbar register rows closed with runtime evidence from the Mesa
      software-GL route (25 canvas captures, `941033793`, `0ab07a906`, `52310f20c`).
- [ ] Preview overlay register rows: marked done from source, but no runtime capture yet; they
      need a sliced model on the Mesa route, which the driver does not produce (recorded in the
      recapture manifest as the blocker).
- [ ] Changelog entry, HANDOFF §12, hosted release from the final tip.
- [x] Upstream Bambu Studio v02.08.02.61 merged (`5a08b703d`, 34 conflicts, every Material Design 3
      surface kept); compiled green on attempt 27 after seven merge slips were fixed (HANDOFF §12).
- [x] Every process setting shown by default; the Simple/Advanced filter and its header switch
      removed (`67328e94f`); fresh-profile capture `prepare-full-tree-default--en-light-comfortable--after.png` (attempt 27).
- [x] Update check reads this fork's GitHub releases and offers Setup.exe; the Bambu Lab feed and
      beta channel are no longer consulted (`5d52a8e53`, compiled on attempt 27). The dialog itself can only be captured once a release newer than the running build exists.
- [x] Gizmo move/rotate/scale panels use the kit value field (mono digits, filled pills); captured on the
      software-GL route from attempt 27 (`gizmo-rotate-panel--...--after.png`, `gizmo-move-panel--...--after.png`).
- [x] 24-hour clocks by default (Device pane locale strings).
- [x] Sidebar settings tree visible without dragging: category pills wrap, the tree is hosted at its
      content height in the one sidebar scroller (CJ-013, `92cd7bce7`, verified on attempt 28).
- [ ] Startup: splash names each phase; the encrypted app log still hides where a slow machine
      spends its time, so a timing instrument is the next step.
- [ ] Upstream's new Preferences option (WebView devtools toggle) is not in this fork's
      Preferences yet (Preferences.cpp was kept whole in the merge).
- [x] Squirrel package version derived from the release number (`2.8.<patch*1000+N>`, md3-v106 onward).
- [x] md3-v106 published from `a3b121673` with the after-capture matrix retaken from its payload
      (2026-09-07).
- [x] Hosted releases carry the release-number package version: md3-v111 (`7a036286c`,
      run 34154014720 green, `2.8.2111`).
- [x] Setup.exe "Installation has failed" on upgrade: session fonts registered from inside the
      install folder kept it locked; faces are now staged under the data directory (HANDOFF §12).
- [x] The software-OpenGL payload copy exited at launch: Mesa needs the llvmpipe environment from
      process start; startup now relaunches once with it when the pair is beside the exe
      (verified on build attempt 32, HANDOFF §12).
- [ ] Chrome-style in-app updater (Squirrel feed); today the dialog hands Setup.exe to the browser.
      Built in source, not yet captured from a release: an installed copy runs Update.exe against the
      latest-release feed on a worker thread at launch and every six hours (preference "Update
      automatically", default on), shows a banner that stays until the user acts, with Restart to
      install update, Release notes and a notice that updates are not code-signed, and keeps the
      download dialog as the fallback of a manual check, with one non-blocking failure notice per
      release after a background check (issue #46). Ticked once a release capture installs an older
      release and watches it update and restart (docs/features/windows/app-updates.md). Captured so
      far: `md3-v151` shows the "Update automatically" row, switched on, in all three language modes
      (`preferences-search-update--*--md3-v151.png`).
- [x] A main build becomes the latest release when its commit is newer than the current latest
      release's (`904ccc37a`); before, a build became latest only if main had not moved while it
      built, so every build after md3-v143 was published as superseded and the update feed stood
      still. Verified: `md3-v151` (target `ca2b6e101`) was published as latest on 2026-09-29 while
      `main` had already moved on.
- [x] Every latest release carries a higher Squirrel package version than the one before it. The
      package number was "highest md3 release plus one", read at packaging time, so builds queued
      behind one another shared it (`md3-v155` and `md3-v156` both `2.8.4155`) and Squirrel would
      skip the later release; hosted builds now use the workflow run number. Ticked once two
      consecutive latest releases built this way show increasing package versions. It happened
      between two latest releases too: `md3-v158` and `md3-v159` both carry `2.8.4158`, so an
      installed `md3-v158` does not take `md3-v159` by itself; the first run-number build is #607.
      Verified: `md3-v160` `2.8.4159`, `md3-v161` `2.8.4608` (run #608), `md3-v162` `2.8.4611` (run #611), each latest in turn.


### Native and embedded GUI accessibility wave (delivery verification — 2026-07-30)

- Shared native controls, the Filament Manager DeviceWeb page, Project resources, setup guides,
  focused contracts, and maintainer documentation are implemented on the delivery branch.
- Focused native source contracts, changed-file DeviceWeb lint, TypeScript compilation, accessibility
  tests, and the Vite production build have passed locally.
- Real MSVC compilation exposed and repaired the source-contract gaps: `SwitchBoard` now attaches its
  two-radio accessible peer, uses wxWindow's enabled state, sizes from translated labels, emits full
  command metadata, and activates Space/Enter once on the matching key-up instead of alternating under
  auto-repeat. The AMS settings gear now uses the command-event signature its shared Button emits.
- The post-repair focused Release library compilation and full `BambuStudio_app_gui` link both exit 0.
  The exact post-key-pair DLL is 150,811,136 bytes, timestamped `2026-07-30 00:44:51 -04:00`, with
  SHA-256 `1EECBBFFBB5AB87AF2A90050220E3B4A93E816291F5C29DF4276078CABF22530`.
  Lowlevel MCP runtime evidence is accepted only from that build; older intermediate captures are not.
- **Still required before moving this item to Landed:** exact-final-build Lowlevel MCP headless captures,
  default-branch push and remote ancestry proof, and factual hosted workflow/release links. `HANDOFF.md`
  is the evidence ledger.

### Home Assistant printer handover (implementation complete; verification pending — 2026-07-28)

- **Token-backed handover:** the Smart home dialog collects accessible printers, presents a
  No-default credential disclosure, calls `bambu_lab.add_printer` once per printer, and reports
  exact success/partial/failure results asynchronously. Calls run in four-wide waves, so a full
  32-printer batch occupies at most eight 30-second timeout waves instead of 32 serial timeouts.
- **Token transport safety:** every Home Assistant bearer request now requires HTTPS, except for
  HTTP to localhost or an explicit IPv4 loopback address. Clear-text LAN HTTP is rejected before a
  socket is opened; redirects and verbose protocol tracing are disabled for credential-bearing
  requests.
- **Token-free discovery:** the opt-in, non-persisted sharing toggle starts a fresh-capability
  `GET /bambustudio/printers` endpoint on one LAN interface and advertises it as
  `_bambu-slicer._tcp.local.` for at most five minutes. Disabling the toggle, closing the dialog,
  or reaching expiry stops serving and sends an mDNS goodbye.
- **Bounded credential surface:** authentication happens before printer data is requested; method,
  path, headers, time, concurrency, payload size, printer count, and field lengths are bounded.
  Tokens, access codes, payloads, and supplier exception details are not logged.
- **Bounded runtime work:** four/64 service execution, single-flight four-wide printer import and
  entity refresh, a serialized transactional light-restoration worker, 200 ms volume coalescing,
  authenticated HTTP rate limiting, cached sanitized offers, and paced/coalesced mDNS replies
  replace per-action detached-thread and amplification paths. Entity-state bodies stop at 4 MiB,
  parsing stops at 512 results, rendering stops at 256 matching rows, and persisted entity lists
  inspect at most 256 segments/64 KiB/256 bytes per value while retaining at most 32 unique values.
  A failed two-attempt light restore retains its generation-specific scene for manual recovery
  instead of deleting the only recovery path; cancellation after scene creation but before any
  flash deletes the unused scene, with a focused regression protecting that hand-off window.
- **Clipping and target repair:** the native dialog is resizable and work-area capped, scrolls long
  content behind a fixed footer, wraps dynamic/bilingual copy and rigid action rows, and exposes
  44-DIP controls. The shared confirmation dialog wraps its separate “don't show again” footer and
  stacks actions when width is constrained. The Pages landing header and Material You band reflow
  through 200% zoom; translated header links have explicit 44-pixel width and height floors so
  Linux CJK glyph metrics cannot shrink a target below the accessibility minimum.
- **Documentation and verification harness:** the categorized API contract, focused and master
  Postman collections, focused C++ tests, a production-service cross-host probe, and hosted
  workflow targets are present.
- **Native build and clipping evidence:** the full Release GUI target completed in 3,387 seconds
  and its first no-change rebuild completed in 8.3 seconds. English captures at 720×760 and the
  declared 520×480 minimum exposed text actions being squeezed to 44 DIP. The responsive-action
  repair rebuilt and linked in 141 seconds, its no-change rebuild took 8.0 seconds, and the reviewed
  before/after Close and media-action captures show the correction. The
  subsequent nonvisual import-scheduling and cancellation-cleanup fixes compiled and linked in
  214.808 seconds, followed by an 8.544-second no-change build. The final 151,299,584-byte DLL is
  timestamped `2026-07-28 08:15:46 -04:00`, with SHA-256
  `41BB1BFC754E3184C5908E2145A93E3640D3866E59380F32EEFF7A76F418E972`. The two primary corrected
  captures were recaptured from that exact DLL; the media-action close-up remains from the
  layout-identical `EBF646…` build.
- **Still required before moving this item to Landed:** native bilingual Smart home capture, Path B
  against a real Home Assistant, a real Home Assistant Path A confirmation card, physical-printer
  success, and issue #16 closure with exact evidence. The implementation and follow-up target fix
  are pushed and remotely proven; hosted Pages run `30359493216` passed 156/156 as the matrix stood on 2026-07-27 (it is 447 cases now), while the Windows
  release verdict remains maintained separately in issue #16. The full Release
  GUI build, native English 720×760 and 520×480 review, focused Release targets,
  30-case/267-assertion native suite, 5/5 focused CTest entries, 718-entry localization check, the
  static Pages/i18n/clipping checks and the browser width/zoom/language matrix as they stood that
  day (21/21 and 156/156; now 50 and 447), synchronized template assembly, and cross-host discovery/fetch/goodbye probe are complete. The
  synthetic TEST-NET probe is transport evidence, not a real-printer success claim.

## Landed

> Entries here are a dated record of what shipped, written in the vocabulary of the day. Waves that
> predate 2026-07-26 therefore say "filament" and "AMS" where the shipped UI now reads "ink" and
> "Ink Dispenser" — the rename is display-only and changed no identifier, so the entries stay as
> written rather than being retold. See
> [Ink terminology](docs/features/windows/ink-terminology.md).

### The published UI kit became self-contained (2026-07-28)

- Removed the last three third-party requests on the site. The design-system UI kit at
  `/app/design-system/ui_kits/bambu-studio/` had been loading React, ReactDOM and
  `@babel/standalone` from unpkg and compiling its own JSX in the browser on every visit; with
  unpkg unreachable it rendered nothing at all.
- **Vendored** React 18.3.1 and ReactDOM 18.3.1 locally (MIT, licence included) and **removed the
  Babel runtime entirely** by compiling the JSX at build time.
- Wrote the assembler the kit's header had credited for years without it existing:
  `assemble-ui-kit.mjs --check|--write`, plus `jsx-transform.mjs`, a dependency-free JSX compiler
  that throws on anything outside the supported subset instead of guessing. Its output is
  byte-for-byte identical to Babel's for all twelve sources.
- Fixed a latent `const` collision between `Components.jsx` and `App.jsx` that Babel's `const`→`var`
  rewrite had been hiding, and taught the assembler to fail the build on any such collision.
- Closed the hole that let this survive: the layout gate's third-party assertion now sweeps **every**
  published page rather than only the landing page, and a new suite loads the composed site in
  headless Chrome with every off-site host blackholed and requires it to render.

### GitHub Pages site rebuilt as a tabbed Material 3 app (2026-07-28)

- Replaced the single scrolling landing page with a **browser-style tabbed site** of eight tabs:
  a persistent strip with an overflow menu, drag and keyboard reordering, pinning, user-assignable
  groups, a searchable tab list, and order/pinning/grouping persisted across restarts.
- Added **English and Hong Kong Cantonese copy at five funny levels each**, on two independent
  persisted sliders. Facts are invariant across levels and that invariance is asserted per variant.
- Added the **full ECMAScript regex builder** — guided parts, flags, live matches with correct
  capture-group identity, copy and export — and wired it to every search bar on the site. Opt-in
  regex filtering runs inside a terminable Web Worker; where none can be created the toggle is
  disabled and plain text keeps working.
- Added a **changelog viewer** covering every published release (38 at the time of writing), which CI
  regenerates at deploy time from the Releases API
  plus the commits between tags, with a UTC calendar range filter, typed ISO and locale dates,
  composing search, and a Markdown export that states the range it exported.
- Added **non-blocking notifications** with a history centre, a **settings surface** with
  per-element appearance editors and a cross-tab search, and the **10% dim sum surprise** drawn from
  published assets in the public dim-sum photo catalog, with no opt-out.
- Gated the deploy on **444 measured runtime layout cases** (156 landing + 288 per-tab) plus 50
  static contracts; `compose-site.mjs` and `serve.mjs` make the published tree reproducible locally.
- Fixed **29 defects** found by a twelve-agent adversarial review of the new site, and the
  prototype's accessibility defects reported in issue #24.
- Documented in [`docs/features/pages/`](docs/features/pages/README.md); captures in
  [`docs/screenshots/pages/`](docs/screenshots/pages/README.md).

### Image-led app and GitHub Pages showcase (2026-07-27)

- Added eleven original, web-optimized visuals covering the landing hero, every app screen card,
  and social sharing.
- Upgraded the GitHub Pages landing page from CSS-only motifs to responsive editorial artwork with
  lazy feature cards, accessible descriptions, reduced-motion behavior, and Open Graph metadata.
- Reused the visual language inside the interactive app's Home welcome panel and recent-project
  cards, while keeping every action and localized label as live HTML.
- Extended the Pages composition and layout assertion so root-level landing assets cannot silently
  disappear during deployment.

### Chrome-sweep tranche: stock dialogs adopted (2026-07-25)

- **`MD3DialogCaption::Adopt()`** — one-call adoption for dialogs that cannot change base
  class: strips the native caption styles in place, wraps the existing root sizer under the
  44px caption strip (title falls back to the window title), restores the content client
  height, preserves `wxRESIZE_BORDER`, and finishes rounded corners + fade.
- **17 dialog classes de-natived** with it: AMS dryness control, AMS materials setting (+
  official-filament dialog), Print options + printer parts, Send print job (+ its two inline
  timelapse/storage dialogs), Save preset, Flushing volumes, Object color import, Full
  compare + Compare presets, sending-failed confirm, Keyboard shortcuts, About + Copyrights,
  System info, and Slic3r's own SingleChoiceDialog.
- **Stock wx prompts routed to chromed dialogs**: the four raw `wxSingleChoiceDialog` sites
  (choice index helper, Helio printer pick, both Config-profiles snapshot pickers) now use
  the chromed SingleChoiceDialog; the object rename `wxGetTextFromUser` became an adopted
  `wxTextEntryDialog`; two raw `wxMessageDialog`s (snapshot confirm, mixed-color sublayer)
  became Slic3r `MessageDialog`. Startup-error `wxMessageBox`es stay native deliberately —
  they fire where the MD3 shell may not be constructible.
- Headlessly verified on the fresh build: Keyboard shortcuts and About render the MD3
  caption with no native bar and intact content (`docs/screenshots/dialog-chrome/`).

### Smart-home & scanner wave (2026-07-24, late night)

- **AI filament scanner** (File menu): QR-code phone upload (token-guarded LAN server,
  vendored MIT qrcodegen), local Ollama vision identification, automatic AMS-slot
  configuration + best-preset auto-selection (brand-mapped onto the shipped vendor profile
  families), HUGE flashing on-screen announcement + optional TTS.
- **TTS narrator** (off by default, serialized, cooldown-limited, errors never suppressed):
  printer state changes and error codes, local SAPI voice + Home Assistant speakers.
- **Home Assistant integration** (Smart home dialog): entity browser with search bar +
  listbox, media-player rich controls (prev/play-pause/next/volume), announcement-speaker
  selection, alert lights with red-on-error / green-on-finish flashes protected by a
  generation-specific scene snapshot, two restore attempts, and retention of that scene for manual
  recovery when both restore attempts fail.


### Roadmap execution wave (2026-07-24, evening)

- **MD3 dialog chrome** (`Widgets/MD3DialogChrome`): borderless owned dialogs (Config
  profiles, Version history, Material color picker, Stop-print interlock) carry a 44px MD3
  caption — mnemonic-safe title, draggable strip (HTCAPTION), keyboard-reachable close with a
  44px target, DWM rounded corners — instead of the native Windows title bar. Remaining
  #32770 dialogs sweep continues as follow-up.
- **M3 motion** (`Widgets/MD3Motion`): duration tokens, standard/emphasized easing, an
  interruptible timer Anim that honours OS reduced motion. First adoptions: dialog entrance
  fades (all chrome'd dialogs + the command palette) and the SlideToConfirm animated
  snap-back (grab interrupts it).
- **Preferences auto-history** (`PreferencesHistory` + `AppConfig::set_save_observer`):
  every settings save schedules a debounced, deduped Git snapshot of BambuStudio.conf into
  the profiles-root engine; browse/restore via Config profiles ▸ Preferences history…
  (restore writes beside the live file, never over it).
- **AI printer watch** (`PrinterWatch`, opt-in, OFF by default): periodic live-view frame →
  local Ollama (`qwen2.5vl` default; Gemma 3 works; gpt-oss is text-only) → OK info toast or
  persistent PROBLEM warning with a fix suggestion. Localhost only, one request in flight,
  silent when Ollama or the stream is absent. Preferences ▸ Other section.
- **Design-folder register**: 128 done / 3 justified deviations — the scene-toolbar
  centering and Objects-card rows were stale (already landed in code) and were flipped with
  evidence; the remaining three deviations are deliberate (corner toasts per the standing
  notification rules) or blocked (webview host APIs, SyncAms shell — covered by the chrome
  sweep).
- **CI unblocked**: brace-expansion 5.0.8 override cleared the new GHSA-mh99-v99m-4gvg
  audit failure. Catalogs at 562, gate green.


### Screenshot refresh, light/dark legibility fixes, search everywhere, config profiles & backup (2026-07-24)

- Replaced the complete `docs/screenshots` matrix from the current build (headless Mesa
  llvmpipe + PrintWindow for native surfaces, headless Edge for the Home/Wizard webviews),
  including the rewritten advanced regex-builder popover and the new Calibration nav tab.
- Light-mode Preview legibility fixed: the gcode legend dock now pushes a themed
  `ImGuiCol_Text` (OnSurface), so per-filament values, filament-change/cost and time
  estimation are no longer white-on-light. The Preview move bar sheds its skip buttons and
  then its counter on narrow widths instead of sliding the handle over the readout.
- Search bars everywhere: version history and the print-host upload queue gained the shared
  MD3 `SearchField` (regex builder included); the Plater object search became colour-aware
  (`SearchField::colorSearchText` — match by `#RRGGBB` or nearest common colour name).
- New **File ▸ Config profiles & backup…**: export the entire data directory (secrets
  included) into one archive, import it on another PC as a new profile, unlimited profiles
  with one-click launch (`--datadir`), and per-profile local Git snapshot history driven by
  the project-history engine — all gated behind a keyboard-operable slide-to-confirm control
  with an explicit secrets warning. 43 new curated Cantonese catalog entries (494 total).
- Ctrl+F **command palette**: every enabled menu command (icon + description), navigation
  targets, and rich inline quick-settings rows (theme / density / accent) behind one shared
  SearchField query. The regex builder gained a tabbed **Reference** mini-documentation
  (per-token descriptions from the live chip tables, engine details, examples) plus an
  OpenCode search helper (clipboard prompt + local launch).
- **Material color picker + color translator** (`Widgets/MD3ColorPicker`): continuous S/V +
  hue picker with a per-hue Material tonal ladder and a live rgb/hsv/nearest-name translator,
  replacing the native colour dialog on the accent "+" tile. **Stop-print safety interlock**
  (`StopPrintGate`): two key switches → three double-press arming buttons → slide-to-confirm →
  lift-away hazard cover revealing the real STOP button, with a plain-language stage caption
  at every step. Catalogs at 547.

## Next: follow-ups

- Chrome sweep is COMPLETE for plain dialogs: three 2026-07-25 tranches adopted all 70
  adoptable stock dialogs (completion scan verified — see Landed). Deliberately excluded:
  10 popover-style/complex windows flagged for designed treatment (FilamentPicker shaped
  popover, fan/humidity popups, CommandPalette overlay, SettingsDialog frame, ParamsDialog,
  BedShapeDialog build_dialog, ObjectTableDialog positioning, ZUserLogin webview,
  RecenterDialog done with paint offset) and 7 dead classes. Follow-ups closed: the kit caption
  follows a dialog's `SetTitle` since `ad910deb2` (FeedDirectionDialog no longer shows a static
  "Confirm"; DeviceErrorDialog, ParamsDialog and ExtrusionCalibration gain the same), and the
  ManualNozzleCountDialog title "Set nozzle count" is in the template and the Cantonese catalog
  (`bbl/i18n/yue_HK/BambuStudio_yue_HK.po`), so it was never an untranslated literal.
- Motion: dialogs, palette, popovers and SlideToConfirm animate now; toast enter/exit is
  ImGui-native already — remaining candidate is tab/page fade-through (needs compositing).
- The ObjColor compare-panel greys are tokenized (SurfaceContainer roles); SyncAms itself was
  already on the MD3Dialog shell.
- Hardware verification passes: stop-print interlock and AI printer watch end-to-end with a
  connected printer (+ local Ollama vision model). Two matrix stragglers stay documented:
  toast-try-slice (needs a sliceable state) and the external-editor row close-ups (old
  captures remain accurate at row level).

## Next: continue matching `ui-md3/design-system` (standing mandate)

**Second-pass sweep (2026-09-02)** — recorded in the register under "Second-pass sweep: generic
elements and vocabulary": every user-visible string is rewritten at the translation boundary so
filament reads "ink" and the AMS reads "Ink Dispenser" (`GUI/LanguageMode.cpp` `vocabulary()`);
the stock wxButton / wxGauge / wxStaticLine / wxHyperlinkCtrl / wxCheckBox / wxChoice / wxSlider
constructions and seven single-line wxTextCtrl inputs became their kit widgets (a new
`Widgets/LabeledCheckBox` row, `ProgressBar::Pulse()` for indeterminate gauges); six owned dialogs
still on native OS chrome adopted `MD3DialogCaption`. Still open there: the seven wxRadioButton
groups, the multi-line text views, the SmartHome list box, and the 175 static bitmaps that belong
to the icons-assets families. Pinned by the "second-pass sweep" tests in
`ui-md3/tests/md3-conversion-contracts.test.mjs`.

- [x] Verify the converted controls in the Windows build. Runs `33695532981` and `33696115604`
  completed successfully on 2026-09-03, including the application build, unsigned Squirrel
  package validation, asset upload, and immutable release publication.
- [ ] Capture and review the light and dark states of each converted surface. The compiler-only
  repair in issue #28 had no visible state and did not satisfy this separate capture item.

The parity register is **128 done / 3 justified deviations / 0 open** (2026-07-24). The three
deviations are held deliberately: corner-anchored toasts (the standing notification rules
override the kit's bottom-center), the project webview (needs C++ host APIs), and the SyncAms
shell (picked up by the MD3DialogChrome sweep). Re-evaluate each when its constraint moves.
## Remaining

### Structural component anatomy (from the parity register)

The canonical tracker is `docs/features/design-system/md3-parity-register.md` — **120 done / 4
recorded deviations / 5 open** after Wave 9 (2026-07-22). The register is the live source of
truth; the counts here are a snapshot.

- The 5 open rows are the deep Prepare-sidebar rebuilds that wrap live-bound widgets — printer
  identity card, bed SelectField collapse, ink info-rows, Process card, Objects card. Each
  needs an implement-build-verify loop against the live preset/printer combos; a concurrent
  implementation wave is finishing them.
- The 4 recorded deviations each carry concrete evidence in the register: the Device XY dial kept
  as a 3x3 grid with a 10/1 step selector (the dial encoded jog magnitude in hit radius), the
  scene-toolbar pill reskinned but not re-centred (collides with the collapse toolbar), the SyncAms
  partial shell (simplebook footer gating), and the project-webview page (host-injected read-only
  page restyled to kit tokens/CSS; true file-manager anatomy needs C++ host APIs).
- A small set of bitmap-bound theme literals remains anchored and justified in
  `docs/features/design-system/md3-design-system.md` ("Retained theme literals") pending tintable
  brand-asset infrastructure and an amber/warning role.

### Verification and delivery

- ~~Push local `master` and obtain a hosted CI run~~ — done: run `29877040307` (head `ec631dfb2`).
- ~~Complete a fully green hosted run that also publishes the immutable release~~ — done: the same
  run published non-draft release `md3-windows-v02.08.01.55-r37` with installer, SHA-256 checksum,
  and CycloneDX SBOM; the draft-visibility failure was cleared by the lookup fix in `ec631dfb2`.
- Capture and review fresh screenshots of the fully migrated native Home, Prepare, Preview, and
  Device surfaces under the canonical filenames
  `docs/readme-assets/native-md3-{home,prepare,preview,device}-light-en.png`. Until those captures
  are produced and reviewed, the README gallery keeps the reviewed pre-sweep `native-material-*`
  captures rather than referencing images that do not exist; the gallery switches to the canonical
  filenames only when the files actually land.
- Verify the installer's build-from-source mode end-to-end on a real machine. It compiles and is
  reviewed, but its first complete interactive run (toolchain bootstrap through installed payload)
  has not happened yet. Release packaging now binds the current repository and exact workflow commit;
  the installer has no mutable branch or shared-version-tag fallback.
- Wire the repaired test suites back into hosted CI. Wave 9 ported the drifted PrusaSlicer config
  keys to BambuStudio names and fixed the invalid Catch2 `[NotWorking]` exclusion, but the isolated
  suite build did not finish in-window; `libslic3r_tests` and `libnest2d_tests` remain waived from
  the hosted gate until that wiring lands.
- Adopt `MD3::Metrics::active()` at the remaining (~40) metric call sites so a density change
  applies live instead of being restart-scoped.
- Preserve the unrelated generated `routeTree.gen.ts` change when splitting the remaining work into
  reviewable commits and pushing `master`.

### Project history and localization

- Project-history retry semantics shipped during the register waves: durable failure notification
  with Retry, retained failures surfaced in the history dialog with per-item and bulk retry, and
  orphaned-manifest adoption on restart. Remaining lifecycle work is confirming each discrete edit
  boundary is staged before the next edit can replace its state under real editing load.
- Cantonese catalogs were kept current through the waves (model-preview, sidebar, Material,
  history, and error-flow strings catalogued; the `.mo` reproducibility `--check` gate is green).
  Remaining: strings from the in-flight sidebar wave, rerunning placeholder/resource/fallback
  checks after it, and the independent human review of Cantonese copy tracked below.

## Needed before calling Material/history complete

- Confirm localized Preview chips and statistics remain usable at narrow widths and do not occlude
  the sequential G-code view.
- Confirm top-bar navigation, Preferences, Prepare plate state, gizmo highlighting, DPI changes,
  light/dark changes, mouse capture, and tooltips remain wired to production behavior.
- Confirm the Device cards preserve the official networking-plugin gate; do not bypass or simulate
  that production boundary for screenshots.
- Confirm restore never overwrites the current project implicitly, Save As retains ancestry without
  joining unrelated histories, and capture/commit failures surface a durable recovery message.
- Document local-history storage and privacy prominently: no cloud sync, no source-repository commits,
  no retention/pruning yet, path-based identity, full-snapshot disk growth, and no replacement for
  ordinary backups.
- Obtain independent human review of Cantonese copy for print safety, destructive actions,
  account/privacy, recovery, and networking flows.

## Later or externally blocked

- Keep the one-click Windows build aligned with the hosted release pipeline whenever dependency,
  Mesa, SBOM, or NSIS packaging policy changes; add a disposable-runner end-to-end invocation once
  its several-hour cost is acceptable for scheduled CI.

- Add an explicit history quota, retention/pruning controls, repository maintenance, export/import,
  and optional user-controlled backup or synchronization. None of these are part of the current
  local-history implementation.
- Add deterministic native screenshot baselines, pixel-difference thresholds, OCR/glyph checks, and
  broader keyboard/accessibility traversal after the initial real-app smoke is stable.
- Configure Authenticode with a trusted signing identity/provider and publish the certificate and
  rotation policy. GitHub artifact attestations and SHA-256 checksums do not satisfy this item.
- Complete Cantonese coverage and ongoing linguistic QA. Formal `zh_TW` must remain written
  Traditional Chinese and must not be treated as a Cantonese substitute.

## Repository closeout status, 2026-09-18

- [x] Fetch `origin` and inventory the primary checkout, linked checkouts, local branches, remote refs,
      conflict entries, and Git stashes.
- [x] Fast-forward `main` to `origin/main` at `5014d08562b1de7f2198a2e1134eb4d378cb670f`.
- [x] Integrate the completed export lane in merge commit
      `7df4f534c4c80274355b9d3fe7ebae9a715756e5`.
- [x] Resolve the three merge-conflict files while preserving the newer destructive-action
      confirmation and the export additions; verify no conflict markers or unmerged index entries.
- [x] Create and verify the external archive before removal. The verified archive is
      `BambuStudio-20260918T170916Z.7z`, 4,838,688,295 bytes, with 191,804 files and 11,467
      folders; the first warning-bearing attempt was rejected as deletion evidence.
- [x] Remove only the 11 clean redundant linked checkouts and branches whose tips were proved ancestors
      of pushed `origin/main`; delete the merged export ref from the remote. Retain the three unmerged
      checkpoint branches and the locked active checkout.
- [x] Push the final updated `main` at `7281bd15da7cda27e8fff73bab253521a6027954` and verify the remote ref.

</details>

- [x] Capture both native producer streams concurrently with exact exit propagation, verified by 12 focused diagnostics assertions.
- [ ] Retry the exact root build after review and establish the application configure cause from retained stderr; the 2026-10-06T08:15:46Z cause remains unproved.

- [x] Disable MSBuild node reuse in the producer child environment, with five inherited-pipe/exit/environment assertions.
- [ ] Verify the reviewed no-reuse producer through an exact root build; existing production pipe ownership remains inferred.

- [x] Preserve OCCT compiler path maps in parseable generated package config, verified by five real-template assertions.
- [ ] Regenerate/install the reviewed OCCT config through the exact root build and verify application configuration proceeds.


## Preservation and cleanup, 6 October 2026

- [x] Preserve the dated 5 October feature acceptance matrix without upgrading its evidence.
- [x] Push and read back eighteen local source continuation branches.
- [x] Create and integrity-test the complete pre-cleanup archive.
- [ ] Preserve the symbol-workflow checkpoint remotely after workflow authorization.
- [ ] Verify archive filename coverage and remove only eligible merged inactive candidates.
- [x] Restore 6,131 proven zero-filled files and the index to the unchanged committed HEAD after preserving original bytes.
- [x] Verify exact archive filename coverage and the post-preservation administrative supplement.


## Repository maintenance, 19 October 2026

- [x] Inventory and preserve all eleven checked-out source states and Git administration in a verified owner-managed backup.
- [x] Fast-forward local main and prove all ten delivery source tips are already included in remote main.
- [x] Retire the ten verified delivery remote branches, local branches and linked checkouts.
- [x] Restore and verify tracked resources after the cleanup directory-link incident.
- [x] Retain the seven remote histories outside main and the other ownership-unverified remote refs.
- [ ] Remove three ignored dependency source directories and redundant temporary archive files, blocked by automatic approval review; retained in place.

## Narrator events, tracks and quiet hours, 4 November 2026

Branch `ai/feature/20261104-narrator`. Native runtime on Windows is not verified for any item below.

- [x] Pure narration logic (events, three funny-level tones, transitions, de-duplication, quiet hours, track keys, voice classification) with a compiled fixture and a mutation-based `--negative` mode.
- [x] Printer events on state transitions: print started, paused, resumed, finished, failed, cancelled, filament runout, AMS error and other printer errors. Stage 6, error `0x0300400C` and error module `0x07` are community-documented values, unconfirmed on hardware.
- [x] Printer door opened and closed: spoken on transitions only, for printers that report door-open detection support, from the same beta status bit as the print monitor chip (`ai/feature/20261104-door-narration`, fixture checks). Not yet heard on a real printer.
- [x] Application events: slicing finished and failed, export done, update ready, error notifications. Summaries only; no paths, names or account details are spoken.
- [x] Master switch, three per-track switches, persisted settings, palette rows, scheduled-settings registry entries.
- [x] Quiet hours and Windows Focus Assist, full-screen and presentation states.
- [x] `say()` and `say_now()` producers migrated to tracks; the filament scanner follows the narration language.
- [x] Preferences voice preview buttons and network-capability statement; OneCore voices listed read-only.
- [ ] Speak with OneCore and natural voices (needs a Windows.Media.SpeechSynthesis playback path).
- [x] English and agent-drafted Hong Kong Cantonese strings and article.
- [ ] Human review of the Cantonese strings and article.
- [ ] Native `personal_modes` cases for no speech synthesis, empty-then-populated enumeration, rate and pitch bounds, restart persistence and all language modes.
- [ ] Build the application and observe the narrator, Preferences controls and quiet hours on Windows.


## Current required-feature and startup repair delivery

- [ ] Verify resizable Preferences, persisted dimensions and all minimum-size sections in the native build.
- [ ] Verify shared personal display wording, composition, menus, canvas and embedded pages with local-only imports.
- [ ] Publish and verify the LAN drop image, native setup, portable wizard and both hosting modes.
- [x] Publish the first digest-pinned LAN image and verify real detached/log hosting, keyboard pause/follow/quit, retained service health and second-host LAN access.
- [ ] Remove sender drop-code requirements and verify direct uploads while preserving station management authentication.
- [ ] Verify the reviewed sound-controls implementation in the built application, including settings persistence, quiet hours and unavailable playback.
- [ ] Reproduce and repair the reported recurring startup model-load error without discarding projects.
- [ ] Reconcile the complete current feature inventory with real consumers and per-surface evidence.
- [ ] Complete documentation/build companions, release verification and the matching installed update.
- [ ] Verify the startup recovery candidate in a native build: failed saved project,
  interrupted restore, explicit retry, File > Open, existing imported geometry and
  cancelled reset. Source checks and first-load retained-tab/file behavior pass;
  the rest of runtime acceptance remains pending.
