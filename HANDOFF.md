# Bambu Studio handoff

## Native printer workflow, 2026-12-13

[Issue 66](https://github.com/Ding-Ding-Projects/BambuStudio/issues/66) is the current handoff. The Windows pack panel now calls an unambiguous size helper at `79d650ae3`. Local compilation of the isolated helper passed. Check the [complete build](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/49075646109) independently.

Two incomplete branches are preserved from that base. Review the [storage changes](https://github.com/Ding-Ding-Projects/BambuStudio/commit/1d70e145eb57ecd611857509e3891bea62a21f14) before integrating the [Quick add draft](https://github.com/Ding-Ding-Projects/BambuStudio/commit/ee23e39f3a58e579d0ed1a35e497bcd4fbf657f5). The latter cannot build in isolation. Verify rollback on save and migration errors, explicit removal, offline selection, and preservation of the Send draft. Existing native H2C, plate and project-tab support must be exercised in a native build. Glass results do not establish native acceptance.

## Project tab idle work

The project tab strip now skips repeated title and dirty-state updates when the value is unchanged. The main window checks these values during idle processing, so the earlier implementation repeated layout and layout persistence even when the project had not changed. The hosted native build job for `49fabdfa1` succeeded, and a source-bound hidden-desktop run rendered a cube. [Evidence and isolation limits](docs/evidence/viewport-idle-update/README.md). Measured viewport acceptance remains pending.

## Local release asset validation

`scripts/windows/Publish-LocalInstaller.ps1` is an inactive release validation draft. It verifies expected asset names, hashes, Setup checksum, the Squirrel index, an unused tag and an exact default-branch source. A focused mock-CLI test checks missing assets, altered bytes and duplicate tags, then confirms that even an otherwise valid manifest stops before upload. A manifest is not source-bound build or documentation provenance. No publication code is enabled and no release was published.

## Local installer release preflight

An inactive `scripts/windows/Test-LocalReleasePreflight.ps1` checks GitHub CLI authentication, clean source, the origin default branch and an exact remote-tip match before a future local release. `node --test tests/local_release_preflight.test.mjs` exercises an accepted case and seven refusal cases. The build entrypoint does not call it yet: tag selection, complete hosted-equivalent asset generation, publication, readback, and a real local release remain unimplemented. Existing local packaging is unchanged.

## Preservation handoff, 9 December 2026

The expanded melody guide is live with 283 audible tunes across 18 stages. The native catalog, revised picker, upstream 02.09.02.65 merge and feature inventory are on main. The 95-tune release has separate runtime evidence. The expanded native build and its individual-selection acceptance were still in progress at handoff.

One incomplete path-drop control is preserved in `src/slic3r/GUI/Widgets/PathDrop.hpp`. It has no production consumer. The other six newly applicable tool workflows, measured improvement to viewport interaction and full physical playback acceptance remain open. [Continuation and exact build references](CLOSEOUT_PROMPT.md) · [Live melody guide](https://ding-ding-projects.github.io/BambuStudio/?article=device-printer-melody#docs).

## Current print, documentation and upstream work

The native source integrates Bambu Studio 02.09.02.65 and its upstream master history at `b35a464a4`. The four functional updates cover AMS capacity, filament-map normalization, startup DPI and opening models from print history. The print-history origin checks passed 55 assertions locally.

Print setup now offers 283 audible scores for 18 stages. The catalog includes 30 children's entries with searchable alternate names, short original alternatives for each season, explicit individual assignment and a single batched Reslice. The four new stages are first layer complete, planned pause, material change and print finished. The integrated melody fixture passed 13,530 assertions across 31 printer templates. The redesigned native translation units passed MSVC syntax checks. The [earlier native export and interaction evidence](docs/evidence/seasonal-print-melodies/README.md) applies to its recorded 95-tune build. The [current catalog](docs/features/windows/print-stage-melody-catalog.md) and the online melody reader use the expanded repertoire.

The required-feature matrix tracks 135 identities. The current record distinguishes implemented controls from missing or partial platform tools.

## Desktop feature integration

The start-melody sequencing fix is in 97e7d9f41 and the upstream 2.9.2 reconciliation is in eb62e5bd2. Desktop onboarding excludes account setup. Profile migration and rollback, settings quick-add, update progress, rich text, documentation workspaces, type generation, interactive setup, command discovery, reminders and phone documentation are integrated. See the required-feature inventory for per-surface limits. The inventory check covers 128 identities and 1,152 surface records. Installed desktop and hardware verification remain open.

## Release md3-v340, 29 November 2026

- [md3-v340](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v340) was published
  by run 46229314599 from `3c2aab55d`: a normal release and the latest one, with `Setup.exe`, its
  checksum, `RELEASES`, the full package `2.9.3054` and the SBOM. It contains the file association,
  door monitor, cool down and Device page work below, so that work now links and packages.
- The site deploy that followed succeeded and the live changelog lists `md3-v340`.
- Not checked: the published installer was not downloaded, installed or run. Opening a model file
  from Explorer, the cards in a running application, a 1.2.0 monitor container and a physical
  printer remain untested.

## Release md3-v339 and the site deploy, 28 November 2026

- [md3-v339](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v339) was published
  by run 46204271340 from `5353f3461`: a normal release with `Setup.exe`, its checksum, `RELEASES`,
  the full package and the SBOM. It does not contain the file association, monitor or Device page
  work below.
- The site deploy that followed failed three times. The deploy action found no `github-pages`
  artifact less than a second after the upload had succeeded, and re-running the job left two of
  them. The workflow now waits 30 seconds between the upload and the deploy.

## File associations, monitor password and cool down, 28 November 2026

- **Model files.** `.3mf`, `.stl`, `.step` and `.stp` are associated by default on Windows. Settings
  files written before the marker `model_file_associations_default` take the new default once. Only
  an installed copy registers on its own, using the install root's launcher; one STEP switch covers
  both extensions; uninstalling removes registrations that point into that install. Where Windows
  already holds a chosen default app for a type, the person has to switch it in Windows settings.
  See [the article](docs/features/windows/file-associations.md).
- **Door monitor password.** A monitor set up earlier keeps its password, which left a new setup
  with none to give. The Door chime card has **New password** and **Set password**, **Copy
  password** explains when it knows none, and the setup status says which case applies. This needs
  [Printer Door Monitor](https://github.com/Ding-Ding-Projects/printer-door-monitor) 1.2.0
  (`2962e4c`), which also adds `host.bat --set-password` and a redesigned page.
- **Cool down in the monitor.** Setup with the selected printer hands that printer's cool down to a
  1.2.0 monitor, and Bambu Studio then sends it no fan commands. An unreachable monitor hands it
  back.
- **Device page.** The Door chime and Cool down cards moved from under the machine controls to the
  wide column under the printing task.

Checked: in the Visual Studio developer environment the Node suite gives 987 passed, 42 failed and
1 skipped of 1030, with none of the 42 passing on `6be454d35`. The changed C++ files compile, the
launcher included. The Cantonese catalogue is complete. Not checked: a link or packaged build,
opening a file from Explorer, the cards in a running application, any run against a real monitor
container or printer. The Device page changes have no design boards yet.

## Contract repairs after the release merge, 27 November 2026

The new contract failures left by the integration are repaired. Run inside the Visual Studio 18 x64 developer environment on the Windows host, the Node suite gives 1019 tests, 976 passed, 42 failed and 1 skipped. The same run on a clean clone of the released `6be454d35` gives 1010 tests, 959 passed, 50 failed and 1 skipped. No failing entry on the repaired source passes on that baseline. The 42 remaining failures have not been examined.

The earlier count of 22 was taken without a C++ compiler on the path. Three of those entries were game server suites that pass once `cl.exe` is available, and the compiler run showed one more, the door chime suite, which makes 20.

Product fixes:

- The Servers panel's "More targets" menu is the kit menu, and its commands arrive as menu events.
- The alert dialog's message area uses the kit scrolled window.
- Dryer names go through the translation catalogue again.
- The text tab bar takes a Material colour role.
- On a WebView2 runtime without `ContextMenuRequested`, a value queued before the backend existed switched the browser menu back on after the fallback had disabled it. Nothing is queued now. This came with the release merge and was found by review, not by a failing test.

The other 16 entries described code that the release merge or the melody pitch correction had changed on purpose. Their contracts follow the current code. The humidity preservation baselines moved to the merge commit `987ec23fb`, and the door chime fixture expects the printer's note numbering.

The seven changed or previously uncompiled C++ files (`AlertDialog.cpp`, `AMSDryControl.cpp`, `ServersPanel.cpp`, `TextTabbar.cpp`, `MsgDialog.cpp`, `MD3Dialog.cpp` and `WebView.cpp`) compile in the configured Release project. No link, packaged build or runtime check was run, and the old-runtime menu case was not reproduced. `compile_translation.py --require-complete` passes on a fresh output with 13015 translations. These commits are marked to skip workflows, so nothing was built or published; `md3-v338` is still the latest release.

## Branch integration, 27 November 2026

All local work branches are merged into `main`, which is pushed. The one commit that was still outside `main`, `46c813548`, removes a reference to the former raster logo member from `MsgDialog::HideLogo` and hides the header icon tile with its spacing.

This push is marked to skip workflows, so it started no build and published no release. `md3-v338` remains the published release. The combined source has not been built natively. The Node contract suite was run on `46c813548` on the Windows host: 1016 tests, 910 passed, 105 failed, 1 skipped. The same command on a clean clone of the released `6be454d35` gave 1010 tests, 919 passed, 90 failed, 1 skipped. 22 failing entries on the integrated source do not fail on that baseline, in the element lock row wiring, the three game server suites and the camera popup, context menu, humidity popup, ink naming, dialog caption, button, text field, message box, list, native lifecycle, scroll bar and stale slice contracts. Their causes have not been examined. `compile_translation.py`, the C++ contracts that need `cl.exe` and every native runtime check remain to be run.

Pushing the former branch `gap/20261127-verified-continuations` at `46c813548`, ahead of the `main` push, started "Publish LAN setup companion" ([run 46104015502](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/46104015502)). It published [`lan-setup-v1.0.1-46104015502-1`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/lan-setup-v1.0.1-46104015502-1), a normal release of the separate hosting setup companion with four assets, not marked latest. The companion was not installed or exercised. The website redeploy that followed it succeeded on `765e397ed` ([run 46105933966](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/46105933966)).

After `main` was pushed and an archive of the repository had been verified, 10 linked worktrees, 12 local branches and 67 remote branches whose tips were ancestors of `main` were removed.

Next step: repair the 22 entries, build the combined source, then publish by running "Windows build and release" on `main` with `publish_release` selected.

Four remote branches are not ancestors of `main` and are retained: `gap/lan-drop-site-w1`, `gap/lan-drop-app-w1` and `gap/lan-drop-integrate-w1` (earlier history of work that reached `main` as `e352f8ed1`; see the 10 October note about the application branch history) and `md3-dynamic-color-wip` (unfinished).

## Native integration and verification, 27 November 2026

The local integration candidate includes Bambu Lab v02.09.02.62 (`23a337589`). The successful local build at `0a12cd094` predates that merge and the new slicing animations, melody changes and expanded server manager. Use an executable and DLL from the combined source before attributing runtime results to it.

- **Slicing and reslicing.** The candidate distinguishes a stale plate in the send dialog, a reslice requested there, and an ordinary slice. The early image uses current plate geometry. The live playback source uses emitted G-code moves and retains plate and generation identity. The focused native tests cover emitted toolpath order, cancellation, two distinct geometries and reduced motion. Full interactive verification of the combined binary is pending.
- **Melody playback.** The preview and exported notes now use the same pitch and timing conversions. The export handles silent channels and explicit rests, and avoids playing the factory opening jingle immediately after an explicitly selected tune. The earlier binary reproduced that duplicate in a real sliced project. The regression fixture also covers a shipped calibration project that sets master volume before its sparse note rows. Verification of the corrected packaged output and listening on a physical device are separate steps.
- **Server management.** Progress includes local and SSH container controls, native Bedrock setup, compatible Java content discovery and local pack installation, process memory, measured TPS, protected RCON credential storage and selection of a generation rectangle. See the [server article](docs/features/windows/minecraft-servers.md) for runtime boundaries. Source support across target types still needs per-target installation and playable startup verification.
- **Tracker.** [#53](https://github.com/Ding-Ding-Projects/BambuStudio/issues/53) closed after the shipped MCP/CLI executable matched its source-bound SBOM. The accepted print-start configuration is one external spool and one compatible nozzle. Current work for the nine other records is tracked individually. [Preview evidence](docs/screenshots/preview-51/README.md) and [history search evidence](docs/screenshots/reliability-56/history-search-receipt.json) identify the specific builds exercised.

## Cool down after a print, 25 November 2026

The Device page has a Cool down card under the Door chime card. With its switch on, when the selected printer's print finishes, fails or is stopped, Bambu Studio sends `M106 P1 S255`, `M106 P2 S255` and `M106 P3 S255`, then the same three with `S0` once the bed and the chamber (where reported) are at or under 40 °C, or after five minutes. It is off by default and stored as `print_cooldown_enabled`. Bambu Studio must stay open with the printer selected; a new print takes the fans back and turning the switch off stops them. The logic is in `src/slic3r/GUI/PrintCooldown/PrintCooldown.hpp` and its 54 standalone assertions pass through `tests/print_cooldown.test.mjs`. The card was captured from a local build of 108e0c6fc ([captures](design/print-cooldown-2026-11/captures/README.md)). Not verified: any run against a real printer, and whether an H2C acts on those three fan commands when sent live. The article is [docs/features/device/print-cooldown.md](docs/features/device/print-cooldown.md).

## Recovery from handler faults, 24 November 2026

A start after signing in could end behind a fatal box, "Bambu Studio GUI initialization failed: invalid vector subscript". The bundled wxWidgets is built with exception support off, so any exception from an event handler left the event loop and ended the app. `GUI_App::OnRun()` now catches an ordinary exception, logs it, shows a non-blocking workspace notification and re-enters the event loop; network start-up and the account preset load are guarded the same way. Out-of-memory, a broken format string and a fault that repeats 50 times stay fatal. Checked on a local build of commit e0837a813 with a temporary injected out-of-range read: the main window opened and the notification appeared in Prepare. The out-of-range read on a signed-in start has not been located or removed, and the signed-in path itself was not exercised, because no stored sign-in was available on the build host. A fault raised during start-up outside the guarded blocks would still be fatal.

## Version 325 delivery, 22 November 2026

The published Windows package 2.9.2029 and all four accompanying release assets matched their local SHA-256 digests. An existing installation updated and opened Home from its installed shortcut. With a sample cube, the shared device menu opened in Prepare and Slice and Print opened confirmation. Changing Rising chirp to Truck backing up closed and reopened print setup with the selection retained. [Runtime evidence](docs/evidence/print-setup-v325/evidence.json). Live device switching, dual-nozzle reassignment and a physical rack cycle remain unverified.

## H2C rack maintenance, 22 November 2026

The guide uses the existing rack exchange command, checks fresh nozzle identity reports, observes cold-pull status and waits for operator confirmation before returning each nozzle. The firmware routine starts on the touchscreen. Hardware verification on a populated H2C rack is outstanding.

## Workspace printer selection and installed startup, 22 November 2026

The released 2.9.2028 installer was checked against its SHA-256 sidecar and applied to an existing Windows installation. The desktop shortcut target started the versioned executable, which rendered the Home workspace. The network plug-in subsequently reported successful installation. This check covers md3-v324. Printer switching and print setup on a connected device require separate verification.

## One-click door monitor setup, 12 November 2026

The Door chime card has a Door monitor section. **Set up door monitor** runs the Printer Door
Monitor (Ding-Ding-Projects/printer-door-monitor) with Docker Compose on this computer or on a
Docker host over SSH, waits for it to be healthy, hands it the selected printer and the chimes
picked in the card through `docker exec ... node src/provision-cli.mjs`, and opens the page
signed in with a one-time link. Bambu Studio then turns its own chime switch off so a door rings
once. Without a LAN printer the monitor still starts with the chimes set and the status says the
printer was left out. **Open** gets a fresh sign-in link; **Copy password** copies the password
Bambu Studio chose. The monitor side (provisioning key in the data volume, loopback-only route,
one-time links, never replacing an existing password) shipped as monitor 1.1.0.

Commits: `3b3cdfc6f` (feature), `caecb5f95` (a missing include and a `pid_t` macro clash with
Boost.Process), `aef64588d` (start without a printer, 33 catalog strings), `fe172b5f4` (second
coverage counter; `BAMBU_STUDIO_NO_BROWSER` logs the page instead of opening a browser, for
off-screen checks), `0977026b4` (LAN address instead of 127.0.0.1; the page grows with the
status), `9bc0df633` (SSH host field usable after a keyboard pick).

Checked in the built app on a hidden desktop, browser disabled: Set up door monitor on this
computer and on a Docker host over SSH. Both monitors came up healthy on 1.1.0 with a password
and Ding-dong / Dong-ding switched on, and the status gave each LAN address; an empty SSH host
gives the user@host message. The sign-in link signs a browser in from the LAN address (state 200
with its cookie, 401 without). Not checked: filling in a real printer, which needs a printer
Bambu Studio has reached over the LAN.

## Lubricate mode at print start, 11 November 2026

Reported: lubricate mode did not run before a print started. Two causes were found and fixed.
First, the option shipped off by default and only lived on the Others page, so prints started
without it; it is now on by default (`2c9e7e072`), and the Send print job dialog shows a
"Lubricate before printing" switch above the melody list that writes the process preset and
slices again. Second, on the H2C the routine sat between `M1009 Q1 L1` and `M1009 Q1 L0`, an
undocumented pair the start G-code wraps around its Z homing; it now runs after the closing line
and homes again inside the same pair (`cc4af01e0`). `tests/lubricate_routine.test.mjs` runs the
insertion over all 30 Bambu Lab start templates (104 assertions) and fails when the old placement
is put back.

Checked on the app built from `cc4af01e0`: a cube sliced for the H2C on a fresh data directory has
the routine after `M1009 Q1 L0` with the rehome wrapped in the same pair, and the dialog switch is
on by default and turns off with the note changing. Not checked: a print on a real H2C, which is
the only way to confirm the printer now runs the moves and plays the beeps. A plate sliced before
this build, a file sliced elsewhere, or a print started from the printer screen has no routine.

## Door chimes, 11 November 2026

The printer plays a chime through its buzzer when its door opens and another when it closes. A
Door chime card on the Device page under Move turns it on (off by default, labelled beta because
the door reading is an undocumented status bit), picks one of seven chimes for each edge plus
Silent, and has a Preview button beside each that plays the pick on the printer. A watcher checks
the selected printer's door reading twice a second and sends the chime on each edge; the first
reading after connecting or switching printers only records the state. Chimes wait while the
printer is printing, paused, preparing or slicing, because the tune turns the motors on and off
(`M17` / `M18`) and waits for the motion queue. Article: `docs/features/device/door-chime.md` with
its Cantonese twin; captures in `design/door-chime-2026-11/captures/`.

Commits: `7395719e3` (feature, 26 catalog strings, 196 standalone assertions), `8266cc95b`
(missing include that failed one build), `10823088b` (the switch did not redraw when flipped,
because the card's handler did not pass the event on), then the article and captures.

Checked: `tests/door_chime.test.mjs` with MSVC, the Cantonese catalog compile (12184 entries), the
card in the built app on a hidden desktop with no printer: defaults, the switch redrawing, a
keyboard change of the close chime, both settings surviving a restart, and the Cantonese light
layout. Not checked: a chime on a real printer, the door edges on a real H2C, and Preview with a
printer connected.

## Lubricate mode and print melodies, 10 November 2026

Lubricate mode runs the bed and toolhead through their full travel so fresh grease spreads along
the rails and lead screws: at the start of every print when the Others > Special mode option is on,
and on demand from the Lubricate button under the Device page jog grid. While the bed moves, a
Bambu Lab printer beeps like a truck backing up, or plays another melody chosen in the print
dialog's list (search field, regex toggle, shared regex builder). The chosen melody plays at the
start of every print whatever mode is on. The Bambu Lab H2C is the main target. The article is
`docs/features/windows/lubricate-mode.md` with its Cantonese twin; the design boards and the
captures from the built app are in `design/lubricate-2026-11/`.

Commits: `48f87b54c` (routine and option), `306b8321d` (skip conditional homing lines),
`fa929bfbb` (melody picker), `92ef659fb` (melody at every start), `a4f0de812` (boards),
`4c418ea3a` (picker without a printer, hidden Process tabs), `4ff4dfaf2` (one regex pass per
melody), `034f53271` (captures), `fde4fb482` (kit list for melodies, search field outline),
`5d1b76fdd` (article and catalog), `1b10b4887` (changed preset no longer widens the sidebar,
All Plates Stats tile icon), `f9caf773c` (Device page columns stack when narrow, preset name
ellipsis), `961c4b9ed` (melody rows show both names in bilingual mode).

Checked on the apps built from `1b10b4887` and `f9caf773c` on a hidden desktop: slicing a cube for the H2C places
the routine after `G28 Z P0 T250` with one buzzer note before each bed segment; the option, the
Device button, the picker with plain, regex and no-match searches, the Process page after a change
and the All Plates Stats tile were captured and looked at, and so were the Device page, the
melody list and the regex builder in Cantonese with the light theme. Not checked: a run on a real
printer (including whether `M1006 W` waits for the note before the next move), the Lubricate
confirmation and the button while printing (both need a printer). The bilingual print dialog was
captured on `961c4b9ed`.

Corrections: the message of `fde4fb482` says the Device page no longer scrolls sideways; that was
wrong and `1b10b4887` restores the page's minimum width. `f9caf773c` then fixed it properly:
the page needed about 2200 px because the camera column (at least 861 px) sat beside the Control
column (its ink group alone at least 867 px), and it now stacks them when they do not fit. The Cantonese catalog entry for the song title was reworded in `5d1b76fdd`; the earlier
wording stays in the history of `fa929bfbb`, which can only change by rewriting published history.

## Base64 per-file controls and media preview, 9 November 2026

The Files tab can pause, resume or cancel one file alone (buttons on the selected row and the
row's right-click menu); the data: URL tab plays audio and video through `wxMediaCtrl` from a
temporary file named by the digest, removed when the preview changes or the panel closes. The
live menu rows from the unfinished menus batch now have their Cantonese strings and their article
sections. Checked by `tests/base64_per_file.test.mjs`, `tests/base64_media_preview.test.mjs` and
the catalog's require-complete compile; syntax-checked here, not yet run on Windows. Still not
built: a second Text tab session, the twelve regrouped Preferences sections with migration (a
large split of `create_general_tab` and `create_other_tab` by topic), the virtual disk, Minecraft
and drawing board extras listed in their articles.

## The Pages site redesigned layer by layer, 9 November 2026

The landing site at ding-ding-projects.github.io/BambuStudio was rebuilt around the hero graphic
and the live prototype: a build-plate grid ground, nozzle-cut corners, toolpaths that draw
themselves over the hero image, a demo window on the Overview with the language modes and a funny
slider, and three new tabs. Every feature (`ui-md3/site/features.js`): sixteen cards, each with an
animated inline drawing, where it lives in the app and its article. Docs (`ui-md3/site/docs.js`):
all 238 feature articles and the 12 wiki pages inside the site, bundled at compose time by
`ui-md3/scripts/build-docs-data.mjs` (the wiki is shallow-cloned by `compose-site.mjs`; a cut
network skips it quietly), searched in both languages with the regex builder, read in English or
the Cantonese twin, read aloud, linked by `?article=<id>`. Tools (`ui-md3/site/tools.js`): the
command palette on Ctrl+Shift+F with live setting switches and teleport, the Base64 toolkit for
text and files with previews and history, the accessibility tools (text size, contrast, reduced
motion, focus ring, larger targets, read aloud) and the Animation and transition tab. Motion
(`ui-md3/site/motion.js`): scroll reveals, tab enter animation, and reduced motion as its own
design (hero settles on one hue, everything shown at once, automated browsers see everything).
The design boards are in the private Pages redesign canvas of 9 November (not in the repository).

Checked: `ui-md3/tests/site-redesign.test.mjs` (with broken copies), the site suites, the static
Pages gate on the composed tree, and the runtime layout gate at all 555 cases (156 landing, 396 per
tab, 3 corner surfaces) with a local Chromium. The per-tab gate also found two file inputs and the
narrator ranges under 44 px that predate this work; they are fixed (label buttons, min-height).
Not done: the light, phone, docs and tools design boards still show the first draft look; the
docs reader has no table of contents; screenshots for docs/screenshots/pages are not regenerated.

## LAN model drop: no station key, 9 November 2026

The owner decided the drop box needs no key, because the person at the Bambu Studio
computer sees every model before it is opened. The container no longer generates,
reads or prints a station key (`server/secrets.mjs`, `server/station-key.mjs` and
`DROP_STATION_KEY` are gone) and answers the station routes without an
Authorization header; a header sent by an older Bambu Studio is ignored. Bambu Studio
sends no key, has no key field or key store (`LanModelDropKeyStore` is removed from
the build), and `host.ps1` hands the pairing result only the address. A 401 or 403
from a container that still asks for a key reads as **Drop box needs an update**
(`LinkState::StationAsksForKey`). An old `station-key.dpapi` file is left on disk
and never read. Documentation, the setup companion, its protocol and the Cantonese
files follow. Node tests and the compiled pure-model tests pass; the C++ application
changes (`LanModelDropStation.cpp`, `LanModelDropUi.cpp`, `LocalHost.cpp`,
`Preferences.cpp`) were not compiled here and still need a Windows build, and a real
published container has not been rebuilt, so the Docker image and the native UI remain
unverified. The Cantonese articles under `docs/features/application-integration/` were
already behind their English sources before this change, so their `source-sha256`
values were not refreshed.

## Startup crash, the remaining builds and an unfinished menus batch, 9 November 2026

**Fixed:** releases built from ba14553 onwards crashed on start with an
access violation (0xC0000005). Menu switches read their value while being
added, and the 3D view's menus are built inside the Plater's constructor,
before `wxGetApp().plater()` is set. a4d2cec reads a switch's value only when
its menu opens and guards the startup menus' getters;
`tests/live_menu_startup.test.mjs` pins both. Found by the README screenshot
run on md3-v291 (run 42515047706): every capture failed with the installed
app exiting right after loading. The hosted startup trace (run 42515799430)
failed in its own setup (a zlib dependency for Python), so there is no stack
from it; the cause is from the code. md3-v305 (fcf033f) is the first release
with the fix; nobody has started it on Windows yet. To verify, dispatch
`readme-screenshots.yml` for md3-v305 with its target commit. 98e4cc8 also
broke the Windows build with a parameter named `near`, which Windows headers
define as a macro; fcf033f renamed it.

**Built since the last section:** 4743500 (Local tools page), 053de16 (more
Preferences), 1648886 (extension settings), 9ffa6e5 (send paths and planned
filament), 1374b08 (Follow Windows theme, undo of added printers), 4da05d9
(attention modes), 14462f0 (live charts: AMS humidity and part fan charts,
momentum arrow, particles, 12-hour clock, recording whichever page is open),
98e4cc8 (element locks on ink rows and objects, lock badges). Each has its
article, Cantonese twin and checks.

**Unfinished, committed as is:** the context menu batch. Code is in and its
standalone tests pass, but the articles, the Cantonese strings and a source
check are not written, and nothing of it has run on Windows:

- Snap to grid (View menu and an object's menu, with a grid step; Alt drags
  freely), in `src/slic3r/GUI/ViewTools/SnapGrid.*` and `GLCanvas3D.cpp`.
- Per-object View (Solid or Wire) and Opacity on an object's menu, session
  only, in `ViewTools/ObjectViews.*`, drawn by `3DScene.cpp`.
- A Preview right-click menu: color scheme, the legend's move options and the
  legend, through new public `BaseRenderer` calls.
- A right-click menu on Preferences rows: the value as a live switch or
  choice, Back to the default, Copy the setting key, Explain this.
- Printable and the plate's Locked as live switches.

To finish it: write the sections in `docs/features/windows/menu-live-controls.md`
and its twin, add the Cantonese strings (`scripts/i18n/update_catalogs.py
--report-missing` lists them), add a source check, and run it on Windows.

**Still not built:** Base64 (pausing or cancelling one file, audio and video
previews, a second Text session), the drawing board's remaining items,
virtual disk extras, Minecraft extras, and the twelve regrouped Preferences
sections with their migration. Signed extensions stay out because code
signing is not allowed.

## Local tools and the last unbuilt features, 8 November 2026

Commits 6d33c47 to 1514031 add, each with an article, a Cantonese twin, a
design board in `design/local-tools-2026-11` and standalone or source checks:
the Every feature page (nothing is listed as not built any more), where every
Preferences value comes from with a change record, and the rest of the
Preferences remake (Reset this section behind the two-key confirmation,
import of the JSON export, Undo last change, Related settings, the Appearance
playground, section counts, reset through each row's own control and never
through a locked one), printer job names in your own wording, the Base64
toolkit, a practical setup wizard, extensions (manifests, consent, limits, a
process runner, a manager, three built-ins, and every declared hook running:
after slicing, after export, commands, after a model is imported, the check
before a print is sent and after a print ends), live temperature charts, element locks, attention modes, the drawing
board, live controls inside menus, Windows virtual disks and Minecraft
servers. b6bd13e fixes four chrome glitches and stops blank web pages passing
as captures.

The Windows build of 6d9567b and 46547e5 failed: MSVC found a ServersPanel
member named `detail` ambiguous with the boost and nlohmann `detail`
namespaces from inside a lambda (C2872), which GCC accepts. a1043de renames
it and adds a source guard. The hosted Windows builds of a1043de, 47a2298
and a5d148a passed; the serialized release publications were still queued
when this was written.
The virtual disk operations passed their hosted Windows workflow on real
disks. No native screenshot of the Minecraft servers page, the before-send
window or the Preferences additions exists yet, and running a server needs
Windows (other systems build a stub). Each article's "Not done yet" section
lists what was designed but deliberately not built, including the board's
twelve regrouped Preferences sections.

## Installed wording workflow evidence, 7 November 2026

Installed 2.9.1936/f1526f802 passed actual Settings/native-picker import, isolated
cache equality, restart retention, invalid-input preservation, neutral replacement
and Clear/original-status checks. Both held process trees and hidden desktops
closed normally. The real profile/cache were not read or directly edited.
An insufficient hidden-label substring comparison was withdrawn through a
separate correction receipt; no visible mapping or pixel acceptance is claimed.
Clear-after-restart, sounds, export/log privacy and full display coverage remain
unverified. See the bilingual personal-vocabulary article for exact limits.

## Bounded Settings consumer inventory, 7 November 2026

`design/settings-consumer-coverage.json` retains exact source baf9303d anchors,
21 groups mapped to 23 identities, 85 helper setting candidates, 21 headings,
50 literal reset keys and one symbolic key. Independent review checked all
85 calls, corrected two preprocessor-dependent argument extractions and included
both external-editor selection and path consumers. All 117 feature identities
remain listed; 94 unmapped identities are pending, not declared absent.
The historical accessible-name finding links its later e08cad0 source correction.
Complete consumers, persistence, reset/recovery, nested surfaces and native
acceptance remain unfinished. No real profile or private wording was read.

## Portable publication and accepted native release, 7 November 2026

First hosted attempt 42425950237 failed before packaging because the PowerShell 7
parent propagated an incompatible module search path to Windows PowerShell 5.1.
The exact shell chain reproduced missing Get-FileHash locally; the normal cmd
parent passed. Correction 5ae1162b41ae8f22f5fcf476c950966814dd01a7 changes only
the build step to cmd, retaining the root entrypoint, exit code and hash checks.
The failed run retained bounded diagnostics. Hosted repair verification is pending.

Reviewed companion publisher `ca9b96968ef3a7116512e68465fae0377348e647`
uses the root portable entrypoint, exact source/input proofs, normal separate
release tags and downloaded-byte readback. Focused duration mutations, syntax
checks and independent review passed. Hosted execution and downloaded portable
runtime proof remain pending. It leaves the native latest-release channel intact.

Native release `md3-v261` is normal and targets `f1526f80268c67df5a6ff196b865b7b0118412cb`.
Its published Setup hash matches the inspected 2.9.1936 candidate. That candidate
reached its actual main workspace in 27.364 seconds on a hidden desktop and
opened protected Preferences; all 16 held processes and its desktop closed
normally. The matching installation updated from 2.9.1932 to 2.9.1936 through supported silent Setup and reached its actual hidden workspace. Installed executable and DLL hashes matched; 16 held processes and both desktops closed normally. The prior full package and release index were retained for rollback. Complete transient installer audit and updater-banner sequencing remain unverified. Newer
startup restoration and content-free geometry changes are outside this release.

## External-editor accessibility correction, 7 November 2026

The Preferences external-editor Browse button no longer overwrites its localized
accessible name with the download-path button's name. The one-line correction
was checked against its actual helper and documented in both languages. Native
assistive-technology verification remains pending; no broad layout claim is made.

## Required-feature inventory, 7 November 2026

The reviewed inventory retains 117 stable identities, nine surface classes,
28 exact historical individual surfaces and 15 legacy crosswalks. All 1,053
class records remain explicitly unverified. Independent review checked identity
preservation, historical anchors, portable exceptions, documentation-drop scope
and unresolved third-party ownership. Nine negative consistency mutations were
rejected. Complete individual applicability, nested dialogs, Settings consumers
and runtime acceptance remain unfinished. Historical records are preserved.

## Portable hosting companion, 7 November 2026

Reviewed source `9eeafe7dabb4f2b3c5ae7baac66d349f31108862` built through
`build-installer.bat /s -Companion LanDropSetup`. Its unsigned portable executable
has SHA-256 `bc1bd891e8e4ebf91e020eeb211997018fefb0d233d1b3f1e4810f5e2b06cbfa`.
The embedded manifest and hosting inputs matched the producer. Actual hidden
verification reached the healthy result without Recheck, displayed verified
service identity and retained keyboard access at 640 x 520. All five held
processes exited normally and the desktop closed; service state was unchanged.

The late-Cancel race has production-consumer fixture proof only. CDP validation
prevented attachment, so no DOM/CSS measurements are claimed. Fresh setup,
prerequisite acquisition, full language/theme/scale coverage, publication and
remaining required features stay unfinished. See the
[companion article](docs/features/lan-drop-setup/README.md).

## Nonmodal startup restoration, 7 November 2026

Reviewed source `dc254de9` separates automatic restoration from manual imports.
Automatic admission parses into detached state, defers decisions before publishing
presets or plates, and preserves native-project classification. Deferred review
and loading failures use nonmodal recovery; manual retry retains normal dialogs.
Production-function fixtures and causal mutations cover admission, presentation,
negative-Z placement and zero-volume preservation. These are bounded source
checks, not actual archive/preset-editor or complete native-runtime acceptance.

A byte-identical private copy of the active project passed the installed
2.9.1932 native `--info` loader with exit 0. The original project and configuration
remained unchanged. This narrows the investigation but does not prove GUI startup
restoration or establish the original cause. No project content is published.
The new review notice is translated; the catalogue compiles 10,268 entries.

The hosting wizard at `ed55a003` was packaged and exercised on a hidden desktop
against the existing service, preserving its identity, storage and settings.
Two terminal-display defects were found. Reviewed correction `9eeafe7d` fixes
polling, terminal Cancel feedback and verified-image display; a new package and
runtime repetition remain pending. Earlier evidence belongs only to `ed55a003`.

## Content-free Preferences diagnostics, 7 November 2026

Candidate `d405fb69` adds argument-free `preferences_geometry` to the existing
explicitly enabled, current-user automation pipe. It reports six fixed roles
through known object pointers on the UI thread. It reads no labels, names,
values, accessibility text, paths or pixels, performs no descendant traversal,
and leaves capture affinity unchanged. Independent source review found no
remaining issue in that bounded implementation. The production-module fixture
and compilation against actual wx headers passed; privacy and containment
mutations failed as intended. Linked native build and runtime remain pending.

The four earlier baseline application roots closed normally on 7 November,
with every held process handle signaled and zero owned processes/windows.
Their empty named desktops remain retained: Lowlevel returned `closed:false`,
and the remaining handle owner is unverified. No force termination or foreground
interaction occurred. This is separate from the already closed candidate runs.

## Base64 file conversion, 7 November 2026

Source candidates `22b63b6c` and `7e5d8657` add explicit picker/drop queue targets,
original-name restoration, numbered no-overwrite outputs, SHA-256 inverse and
written-byte verification, actual output paths and native folder selection.
Independent source review found and closed an encoded-input admission gap and
a host-specific test-toolchain path. The actual converter core, archive adapter
and worker compiled with MSVC; 363 assertions passed. Removing inverse hash
verification and restoring the old encoded-input bound each produced a failing
regression. Those checks use an in-process executor, not a packaged AppContainer.

The refreshed catalogue compiles 10,267 Cantonese entries, including the 15 new
labels. The offline article bundle is deterministic and current. Native picker,
drop, keyboard, layout, folder selection and packaged-worker behavior remain
unverified. Streaming and additional Base64 variants are unfinished; see the
[bounded implementation guide](docs/features/converter/base64-files.md).

The earlier priority repairs reached remote main at
`f1526f80268c67df5a6ff196b865b7b0118412cb`. Its native build/release run
[42419260043](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/42419260043)
was still running at 2026-11-07T22:24:03Z. A separate local build remains pinned
to `4f7039f61`; neither proves this newer Base64 candidate.

## Candidate startup verification, 7 November 2026

The packaged candidate from source `6eb975873`, with DLL SHA-256
`ffb1ed33c89ce60aa90f12d58c04af31f922bf01cd99a9add67fc584e526ebc1`,
showed the initial invalid synthetic 3MF dialogs and then the new recovery flow.
The failed tab remained available and a separate Untitled tab opened. After
normal close, restart reached the workspace directly without another automatic
model-load error. Normal closure of 16 owned processes was verified; both
candidate hidden runs and their desktops were closed normally. This synthetic
reproduction does not establish the cause of the user's original startup error.

Preferences reopened at 1050 x 720 and 96 DPI. Its black screenshots are not
layout evidence: a read-only `GetWindowDisplayAffinity` query returned 17
(`WDA_EXCLUDEFROMCAPTURE`), consistent with credential-control protection.
That protection remains intact. No complete visual matrix is claimed.

Personal-wording cache isolation at `eb8bd6a52` has a dry independent source
review and passing neutral persistence/export fixtures. Native verification of
that newer cache change remains pending; the older packaged candidate does not
prove it. The reviewed direct-LAN contribution `601003f9b` is integrated here.
Container 1.0.1 was published successfully by [run 42418444721](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/42418444721) from source `601003f9b97d8945732d5a166f8dbe2b061d040f`. The verified image digest is `sha256:9382599181a32a5d78730c82b315612fcadc51beacea0ad3b831500e122ce51a`; build-context SHA-256 is `4fb31a53d02699892ba4669a012900b13b7549040bba6e9d1f8cbf3a4424a389`. The exact digest was pulled and an isolated Compose project passed `up --wait`, local health and second-host LAN health checks. A real browser sent a synthetic STL with HTTP 201 and no sender-code header. Six desktop/mobile language tuples passed code-field absence, named accessibility controls, keyboard focus and horizontal-overflow checks. Edge reported an ignored Cross-Origin-Opener-Policy header on the HTTP LAN origin, so the zero-console-error criterion remains unmet. The existing service was then updated through host.bat --detached: its original station key still authenticated, its data volume and queued models were preserved, and health passed locally and from a second LAN host. Native desktop acceptance remains separate.

An older installed desktop can still race a legacy renewal response against its
status poll even when renewal returns HTTP 410. The updated desktop removes the
renewal control. This compatibility risk is not claimed fixed for older binaries.


Mixed-version compatibility: protocol-1 status includes directSend:true and an inert dropCode value of not-required for older receivers. The authenticated legacy renewal endpoint returns 410 retired, never a successful rotation or revocation. An older desktop may briefly show a connection error after trying renewal; a later status poll may restore collection, but a renewal/poll race remains possible in that older binary. The inert status value is never an upload credential. New receivers keep collecting from older services but hide direct invite links until the service advertises the capability, and show an upgrade instruction. Older desktop versions retain their old code labels until updated.

## Direct LAN sending, 7 November 2026

Sender drop codes and renewal controls are removed. Open the invite link or scan its QR code, choose models and send directly. Station keys still protect inbox, downloads and management; local pipe pairing and DPAPI storage are unchanged. Model, size, queue and expiry checks remain, with 60 upload attempts per source address per minute and a five-minute cooldown. Existing volumes, keys and waiting models are retained.

Source implementation passed 95 focused API, page-contract and compiled native-helper checks, including mixed-version capability handling and Unicode filename transport. Container version 1.0.1 publication, direct browser sending and the existing-service update are verified; native UI acceptance remains pending; historical 1.0.0 evidence does not verify this change. Use only a trusted LAN and never expose the service to the internet.

## Earlier verification records

The following records describe earlier checkpoints. The current verified state and remaining limits are recorded above.

## Startup and LAN hosting verification, 7 November 2026

The user confirms the model-load message appears during startup, before opening
a project. An isolated invalid saved-tab fixture reproduces the installed message;
the user's actual file has not been inspected. Recovery source at `6eb975873`
passes the production-transition fixture (the earlier source fails 19 assertions)
and the hosted native compilation. Packaged runtime verification remains pending.

LAN image publication run `42415338522` succeeded for source `8287f75cb`.
Compose now pins its verified SHA-256 digest. The real root `host.bat --detached`
pulled and started it successfully. Health protocol 1 passed from this Windows
computer and a second LAN host. The log TUI accepted pause, follow and quit;
the container stayed healthy after quit. Native pairing and the portable wizard
remain unverified and unfinished respectively. No station key was printed.

Local compilation exposed a compiler-selection mismatch: the release requires
MSVC 19.51 while bootstrap accepted 19.44. Commit `c4a81c247` repairs readiness.
The next bootstrap reaches the trusted VS2026 installer, but installation returns
1 because its exact project-owned path already has an incomplete registration.
Do not repeat fresh installation or repair unrelated Visual Studio instances.
Scoped supported modification of that registered installation is being prepared.

Follow-up: modification returned 8004 because the registered payload directory
was absent. The targeted vendor repair then succeeded; root bootstrap verified
the dedicated VS2026 registration complete and its toolchain ready. The hosted
native/Squirrel job also completed successfully, while that older overall run
remains failed because of its separate earlier image-authentication job.
The downloaded native candidate retains the synthetic failed tab and file and
opens a separate Untitled tab after the recovery notice. Restart verification is
pending. Native Preferences geometry changes to 1050x720, but black screenshots
were rejected, so visual layout acceptance remains open.

Reviewed action sounds at `fa3ea7861` add a persistent searchable switch and
non-blocking wording-change cues with quiet-hours and effective-setting cancellation.
Silent worker/callback fixtures and native object compilation passed; actual audio
and rendered restart persistence remain unverified. The user's latest direction
removes sender drop-code requirements; that implementation is underway separately,
while station management authentication remains required.

Main integration, the complete required-feature inventory, accepted release,
installed update, deployed documentation and final runtime acceptance remain open.
Full publication scanning still has baseline parser and nested-source limitations.

## Upstream v02.09.01.70 merge, 4 November 2026

Objective: bring upstream `bambulab/BambuStudio` tag `v02.09.01.70` (the `master` tip `56a57d00a`, 1,200 commits since 28 September 2026) into the fork. The product version moves from 2.8 to `02.09.01.70`.

Branch `ai/feature/20261104-upstream-v02.09.01.70`, read back on the remote:
- `88a19d7d6`: the merge itself. Build files keep the fork's MSVC options and source lists and add upstream's Ninja PDB route, the `nozzle_inventory` and `libslic3r_utils` test targets and the ARM64EC OpenSSL block. The fork's workflows are kept. Upstream logging moved from `utils.cpp` to `Log.cpp`, and the fork's exception suppressor moved with it. The H2D, P2S and X2D start G-code takes upstream's version with the express-mode guards reapplied, and the new H3C family has its own guard rules.
- `d6a814a92`: the upstream dialogs and panels brought onto the fork's Material Design 3 kit (labels, lines, button variants, dialog captions, glyph icons), plus restored helpers that the merge dropped.
- `9d6186a8b` and `18315e94e`: the device page lockfile repaired with one `postcss` version, and the generated route tree.
- `15d81ac1d` and `823bc94b2`: Cantonese for 229 new device page keys and 544 new app messages, each marked agent-drafted for review.
- `28705f9a1`: the camera status members, fullscreen handler and last-state caches that the merged `StatusPanel.hpp` lost, and a duplicate `ProgressBar::GetValue`.
- `d2dd1a0cb`: the remaining compile errors: include lines joined by a lone carriage return, upstream renames (`show_filament_switcher_tip`, the nozzle inventory, the slice context for nozzle mapping), a retired notification name and old widget-kit calls.
- The Home login button in bilingual mode is now one bilingual group in a row that can grow, so its Cantonese line no longer runs into the network plugin notice. See [the merge captures](docs/screenshots/upstream-merge-20261104/README.md).

Translation catalogues: `en.po` was merged three ways with nothing removed and 158 ink-wording overrides; the vi, th, ro, id and el catalogues are an order-preserving union; `BambuStudio.pot` was regenerated. Upstream deleted 185 messages whose source strings no longer exist; their translations stay in the catalogues as unused entries.

Verified: the node contract suite fails exactly the same 21 checks as `main` at `a91f49462`, none new; the device page i18n and accessibility checks pass; the Cantonese catalogue check passes in strict mode; the ink-wording check reports no findings; the one-click Release build of `d2dd1a0cb` compiled, linked and installed, and the built application starts to the Home page and the setup wizard. The hosted build published md3-v257 from `8cbef49aa` as a normal release with all five assets. On the merged build the 3D canvas renders `cube.stl` on the build plate under the bundled Mesa software renderer, and command-line slicing of the cube exits 0 with complete G-code (100 layers); see [the merge captures](docs/screenshots/upstream-merge-20261104/README.md). `tests/embedded_atlas_styles.test.mjs` now compares against the merge commit and `cardTextSource.test.ts` follows the upstream resolver move; both pass and both were seen to fail on a deliberate change. Not verified: slicing from the GUI on the hidden-desktop route, and the device page against a printer, which needs a reachable printer and account.

Open items:
- The 3MF crashes found after the merge predate it (the same lines exist in upstream v02.09.01.70) and are fixed: `0c9734522` treats an empty `filament_ids` or `filament_colour` as missing when the command line exports a 3MF, and `9fa304bdb` reads missing preset ids as empty when the command line loads one. `2f745de20` and `dac16c242` bound the remaining reads of that load (filament names, nozzle diameters, inherits slots). On the build of `dac16c242` the command-line export exits 0 and its 3MF loads back and slices (100 layers, exit 0). The GUI's empty plate for that 3MF is the customized-preset safety prompt waiting for OK on a hidden desktop, not a load failure: with the prompt turned off in the capture profile the cube opens on the plate (captures in `docs/screenshots/upstream-merge-20261104/`).
- Terms with no earlier example in the Cantonese catalogue should be read by a native speaker: 打印工具頭, 切割工具頭, 繪圖工具頭, 熱端架, 歸位, 冷拔, 對接校準, 支撐環 and 混色套件.
- The resized sync dialog for AMS information has not been seen on screen; the spool card colours are hard-coded; the Inventory2, CheckCircle and ExpandMore glyphs are approximations of the upstream art.

## Drop a personal vocabulary file, 5 November 2026

Dropping one `.json` file anywhere on the main window applies it as a personal vocabulary file, through the same validation as the Settings control (`src/slic3r/GUI/VocabularyDrop.cpp`, `9fa304bdb`, `a84dcc13b`, `c5510e983`). A valid file plays the Windows tada sound and shows a click-through celebration whose headline is the file's entry for `private vocabulary`; a refused file plays the error sound and names the broken rule. The text follows the language mode, honours reduced motion and is announced through UI Automation. Settings now shares the rejection wording with the drop route. The layout probe gained `drop-file <path>` so the headless driver can deliver a drop.

Verified on the Release build of `c5510e983`, bilingual mode, Mesa software renderer: a valid sample file applied and celebrated; a broken file was refused in both languages and changed nothing; the sample wording survived a restart; the current personal vocabulary file from the private instructions repository applied and replaced the sample (that capture is kept out of this repository). Captures and provenance: `docs/screenshots/vocabulary-drop/`. Not verified: a real Explorer drag (the probe hands the path to the drop target), the sound as heard, the screen reader announcement, reduced motion, other themes and display scales, and drops on web-content panels (Home, device page), which handle drops themselves.

## Device, narrator, status API and design integration, 4 November 2026

Objective: bring the latest design surfaces into the built application, fix the melody printer send, add live print-monitor readings, a local status API and a narrator, and add door narration.

On `main` (read back on the remote):
- `9085b4524` and `08abb2f9b`: the one-click build configures again when the generated projects are missing, and the Release configure no longer asks for debug wxWidgets libraries. A full local build of `08abb2f9b` compiled and installed; the run then stopped at the final clean-source check because the DeviceWeb build left a stale index entry on `routeTree.gen.ts` with byte-identical content. Refreshing the index cleared it.
- `3c23e6a31`: merge of `ai/integration/20261104-device-design-narration`, which carries the melody printer list and commands-only send, the live readings strip and beta door reading, the read-only local status API, the narrator, and the refreshed graphite-shell design surfaces.
- `dac0ebed4`: example addresses in the Home artboard and the status API fixture now come from the RFC 5737 documentation ranges.

On `ai/feature/20261104-door-narration` (`702dec42b`, read back on the remote): door opened and door closed narration with English and Cantonese strings, fixture checks and both narration articles.

Verified: the melody, live readings, status API, narration and narration wiring source tests, the Cantonese catalogue check and the documentation bundle check. Not verified: the build of `dac0ebed4` with the new C++ (running at the time of writing), the running application against the artboards, the melody and door readings on a physical printer, and the hosted design project, which needs an interactive `/design-login`.

## Remaining branch integration, 20 October 2026

The remaining source contributions have been reconciled on `main`. See [the source coverage and verification record](docs/integration/branch-integration-20261020.md) for the four merge commits, three superseded LAN branches preserved through the existing squash, and exact baseline comparison. The tested source candidate is `b07eaf67478dbdcdf485de1010845c44a7b9751a`. Native Windows build/runtime, live-container browser verification and printer acceptance remain pending. Historical sections below describe their original checkpoints and are not the current branch inventory.

## Upstream port, 20 October 2026

Objective: check upstream `bambulab/BambuStudio` for changes newer than what this fork already includes, and port what applies.

Found: the newest upstream tag is still `v02.08.04.61` and both it and the previously recorded `master` tip `da8b44ee` are ancestors of this branch (proved with `git merge-base --is-ancestor` after deepening the clone). `master` has exactly three commits beyond that:
- `88ec97c2` "Fix preset setting-id type routing": `PresetBundle::update_system_preset_setting_ids` tested `PRESET_IOT_PRINTER_TYPE` in all three branches, so print and filament setting ids were routed to the printer collection. Ported as-is (applies cleanly).
- `79df7ae3` "FIX: 2.8.3 Beta Build Fixes (#12596)": `MeshDiagnostics.hpp` includes `Point.hpp`, `WipeTowerPlacement.cpp` includes `ClipperUtils.hpp` for `offset()`, and `wgtFilaManagerSync.h` declares `<set>` for its `std::set` member instead of the `.cpp`. Ported as-is (applies cleanly).
- `47a13eeb` "Add Windows ARM64 and ARM64EC build support": 22 files, mostly dependency recipes and workflow matrix entries. Not ported: this fork publishes x64 only, six of its files (`build_all.yml`, `build_bambu.yml`, `build_deps.yml`, `CMakeLists.txt`, `deps/FFMPEG/FFMPEG.cmake`, `deps/OpenSSL/OpenSSL.cmake`, `src/BaseException.cpp`) conflict with this fork's rewritten build, and there is no ARM64 runner here to verify the result. Port it together with an ARM64 build target if one is ever wanted.

Verified on Linux: g++ `-fsyntax-only` passes for `PresetBundle.cpp`, `MeshDiagnostics.cpp`, `WipeTowerPlacement.cpp` and `wgtFilaManagerSync.cpp` with the Linux header set. Not verified here: the hosted Windows build of this commit (read "Windows build and release" for it), and runtime behaviour of the setting-id routing with a cloud account.

Integration: `main` was fast-forwarded from `a1831855` to `464c843e2` and read back on the remote; run 882 ("Windows build and release", `main`) and run 881 (branch) were in progress at the time of writing. Gate 1 before that push: the node contract set (875 subtests, 5 red) and the 12 CMake contracts (1 red) were compared with the `main` baseline; every red check reads files this port does not touch, so none is new. `offline-render.test.mjs` was stopped after ten minutes because headless Chrome does not start in this container, and two catalog checks need `gh` GraphQL, which the session proxy refuses.

Release: run 881 (branch) and run 882 (`main`) both completed with success; run 882 published `md3-v240` (package `2.8.4882`, target `464c843e2`) as a normal, non-draft release with `Setup.exe`, `RELEASES`, the full nupkg, the SHA-256 sidecar and the SBOM, read back from the releases API at 13:14 UTC.

Next owner: install `md3-v240` on the Windows host and verify the installed version, then the express-pass leftovers below.

## Express print mode and Melody creator, 19 October 2026

Objective: add an Express print mode that skips the optional pre-print preparation of Bambu Lab printers and keeps heating, one homing pass, the AMS filament load, the purge line and the temperature waits; add a Melody creator so the printer can play tunes; rewrite the README. Everything is on branch `claude/bambu-express-print-mode-jkx766`, pushed and read back; nothing is on `main` yet.

On the branch and verified on Linux:
- `aa27ab45` the `express_print_mode` process option (PrintConfig, Preset, Print invalidation, process tab, GCodeProcessor 60 s allowance) with English and Cantonese catalog entries. g++ syntax check of the four libslic3r units; catalog check with `--require-complete`.
- `de1c809f` `scripts/profiles/express_start_gcode_guards.py` and the 29 regenerated start G-code templates, pinned by `ui-md3/tests/express-start-gcode.test.mjs` (every template resolved in express and normal mode, per-family expectations, idempotency, mutation self-test).
- `4ae74103` the Send print job dialog row (preset-backed, forced-off rows, Slice again through the process Tab), `apply_express_print_mode()` in `SendPrintReadiness.hpp` (47 native assertions), the multi-machine page and the automation bridge, `ui-md3/tests/send-dialog-express-mode.test.mjs`. g++ syntax check of the three GUI units; the pre-existing `CheckBox` name clash with `Tab.hpp` is resolved with `::CheckBox`.
- `c98e08f8` the Melody creator: `src/slic3r/GUI/Melody/MelodyModel.hpp` (229 assertions in `tests/melody_model_test.cpp`), `MelodyCreatorDialog`, the File menu item, CMake and catalog registration, 79 messages in both languages, `ui-md3/tests/melody-creator-localization.test.mjs`. g++ syntax check of the dialog and `MainFrame.cpp`.
- `b3927730` the two articles with Cantonese twins, the category indexes, a paragraph in the print actions article, the regenerated documentation bundle. `check_translated_content.py` reports the same 21 pre-existing problems as the base tree and none new.
- `bf640f14` the tabbed README with both features first and `docs/integration/readme-status-archive-20261019.md` holding the old status log verbatim.

Verified by the hosted build, then not verified:
- The hosted Windows build of the code commits is green: runs 873 (`aa27ab45`), 874 (`de1c809f`), 875 (`4ae74103`) and 876 (`c98e08f8`) of "Windows build and release" completed with success, so the MSVC compile, the Cantonese catalog verification and the Squirrel package contract passed for the express print mode and the Melody creator. Runs 877 (`b3927730`, documentation) and 878 (`bf640f14`, README) completed with success too, so every commit on the branch has a green hosted build.
- The dialogs in the running application, screenshots, and a physical printer. The express start G-code was read for seven families, not printed. The M1006 parameter meaning and the tick length are inferred from the stock tunes and can only be confirmed by ear on a printer.
- `scripts/i18n/test_untranslated_literals.py` is red on the base tree (62 findings); this branch adds none.

Blockers and leftovers:
- The wiki pages `Express-Print-Mode.md`, `Melody-Creator.md` and the Home entry were written and committed in a clone of the wiki but could not be pushed: the session's git proxy refuses the wiki repository. They mirror the two articles; re-create them from the articles when pushing from a session that can reach the wiki.
- The Pages site has no per-feature article list, so it was not changed; its changelog is generated from releases.
- No screenshot of either dialog exists yet; the README feature table says so.

Integration: with the maintainer's permission, `main` was fast-forwarded from `6dc72bba` to `abc6b8ea`, then to `89c40c9a`, and read back on the remote. Both of those tips were `[skip ci]` records commits, so neither push started the "Windows build and release" workflow on `main`; the earlier claim that its release build was running was wrong. The correction `47997e75` carried no skip marker: "Windows build and release" run 880 completed with success and published `md3-v239` (package `2.8.4880`, target `47997e75`) as a normal, non-draft release with `Setup.exe`, `RELEASES`, `BambuStudioMD3-2.8.4880-full.nupkg`, `Setup.exe.sha256` and `BambuStudioMD3.cdx.json`, read back from the releases API. The release is published; installing it on the Windows host and the runtime checks below remain.

Next owner: read the release build verdict for `main`, install the accepted release on the Windows host, run the dialogs there and capture them, play an express start and a melody on a printer, and push the wiki pages.

## Release repair, Material conversion and LAN model drop, 10 October 2026

Objective: keep the updater and startup working, make every element Material Design 3, and add a LAN site where other people send a model to Bambu Studio MD3 on this computer, with the option visible in the app and an invite link plus QR code. The session stopped at the owner's request (usage limit) and the cloud container was about to be deleted, so every piece of work below is pushed; nothing exists only locally.

On main and verified:
- 7d882d1e and 48855ebb: when the releases API refuses or fails (GitHub answers 403 or 429 to a shared address), an installed copy with automatic updates on still runs Update.exe, which reads its own RELEASES feed. Pinned by tests/app_update_check_policy_test.cpp and ui-md3/tests/app-auto-update.test.mjs. The first version failed the MSVC build (C2678, a const by-copy lambda capture); 48855ebb fixed it with a faithful g++ reproduction.
- e4370790 (merged in a91317a5): every close of md3-v231 to md3-v233 crashed (a hide event reached a destroyed check box during window teardown). Pinned by ui-md3/tests/widget-teardown-show-handlers.test.mjs.
- Hosted proof: self-update diagnostic run 38020503512 installed md3-v234, which updated itself to md3-v235 (classification updated_staged, every package file verified, ready banner recorded, next start ran 2.8.4858), and closing an unsaved project produced no Application Error. Issue #46 is closed with that evidence. The API answered normally in that run, so the refused-API fallback is proven by tests only.

Pushed but not on main (continue from these):
- Material wave 3, four branches, each turning its failing contracts green with every review passing: gap/md3-dialogs-w3 92db95d7, gap/md3-shared-controls-w3 8ea90530, gap/md3-layout-w3 f42b8ed1, gap/md3-conversion-w3 480eb132 (labels, radios, text fields, the kit ListBox with screen-reader support and a caret ring, scroll bars, message boxes, dialog captions, shared controls, layout and clipping). Together they turn about 25 checks that fail on main green.
- integrate/md3-w3 53368f07: the four merged onto main 1933a1d3; stopped before its regression fixes and reviews. Verify the merges and regenerated files before relying on it. Still to fix there, each with a test: SpinInput Up stops one below the maximum and cannot type negatives; re-selecting the current value source clears consent in Scheduled settings; the Project history store filter keeps stale text after a reload; the camera zoom button opens a stock menu and no longer announces the zoom value; the ListBox comment about Space is wrong.
- Material wave 4 plan: design/md3-uncovered-elements-2026-10-09.json lists 55 elements no contract covers yet (custom-painted colours, ImGui canvas widgets, device and ink dialogs, web pages, native date and time pickers), grouped into five units with disjoint files.
- LAN model drop site: gap/lan-drop-site-w1 5698fc9b, folder lan-model-drop/ (Node.js 22 with no third-party packages, pinned base image, non-root, read-only, all capabilities dropped, health check), tests under tests/lan_model_drop/, docs/features/application-integration/lan-model-drop-site.md and its Cantonese twin. Built and exercised in Docker. One blocking security finding is open: a cross-site POST without X-Drop-Code counts as a wrong code, so any web page can lock senders out; count only requests that carry the header, and reject requests without it before counting.
- LAN model drop station in the app: gap/lan-drop-app-w1 bd072c69 (Preferences section, invite link with Copy link, QR code and New link, File menu item, command palette entry, status indicator, polling worker, DPAPI-protected station key, Open/Discard notifications, Cantonese, docs). Its top commit is an unverified work-in-progress snapshot of an interrupted review fix, and that commit's message contains one private term: integrate this branch with a squash so the message does not reach main, then delete the branch. Still to do: the station-side reviews and fixes, interop of both halves against the running container, integration, release, and starting the container with Docker Desktop on the owner's computer.

Branches fully merged into main that the owner should delete on GitHub (the session's proxy refuses branch deletion): listed below.

Merged branches to delete (each is an ancestor of origin/main 1933a1d3):

- `chore/workflow-rewire-20261006`
- `codex/hosted-behavior-verifier`
- `codex/hosted-startup-stack`
- `codex/official-feature-reapply`
- `codex/official-native-reapply`
- `docs/feature-gap-ledger-20261007`
- `docs/readme-screenshots-20261009`
- `feature/mcp-integration`
- `feature/native-print-workflow`
- `feature/readme-screenshots-20261007`
- `feature/ui-integration`
- `fix/app-update-check-20261006`
- `fix/cantonese-coverage-20261009`
- `fix/cantonese-coverage-recovery-20261003`
- `fix/compile-sweep-20261007`
- `fix/deps-pathmap-escape-20261007`
- `fix/diagnose-self-update-20261009`
- `fix/diagnostic-crash-classification-20261009`
- `fix/installer-first-run-20261006`
- `fix/native-link-wiring-20261006`
- `fix/registry-msvc-20261008`
- `fix/second-start-crash-20261009`
- `fix/self-update-lifted-helpers-20261009`
- `fix/shutdown-crash-20261009`
- `fix/source-group-test-wrap-20261007`
- `fix/source-group-tree-20261007`
- `fix/startup-crash-20261008`
- `fix/update-check-fallback-20261009`
- `fix/update-fallback-msvc-20261009`
- `gap/blank-editors-w1`
- `gap/collapse-filters-w1`
- `gap/critic-funny-level-first-run-disclosure-w1`
- `gap/download-handoff-w1`
- `gap/file-converter-w1`
- `gap/logo-customization-w1`
- `gap/ollama-suite-w1`
- `gap/regex-search-w1`
- `gap/sanitized-instruction-copy-w1`
- `gap/unlock-ladder-w1`
- `integrate/batch2-20261007`
- the `integrate/` branch created on 9 October 2026 that merged twelve branches into main `1652978e`
- `integrate/upstream-development-20261006`
- `task/build-bootstrap-20261006`
- `task/delivery-automation-20261005`
- `task/delivery-bulk-20261005`
- `task/delivery-continuity-20261005`
- `task/delivery-delivery-20261005`
- `task/delivery-import-20261005`
- `task/delivery-offline-20261005`
- `task/delivery-responsive-20261005`
- `task/delivery-schedule-20261005`
- `task/delivery-surface-20261005`
- `task/delivery-updater-20261005`
- `task/embedded-atlas-20261006`
- `task/main-build-report-20261006`
- `task/native-build-20261006`
- `task/native-feature-ledger`
- `task/native-interaction-plan-20261006`
- `task/native-monitor-atlas-20261006`
- `task/native-navigation-chrome-20261006`
- `task/native-overlays-atlas-20261006`
- `task/native-renderer-atlas-20261006`
- `task/native-review-ledger-20261006`
- `task/native-review-tuples-20261006`
- `task/upstream-development-20261006`

## Native redesign continuation merged into main, 7 October 2026

The preserved redesign and preparation line `task/upstream-development-20261006` (tip `1fa14f33a025e58f2a82ef4e21d4edeff027c6ea`, 193 commits after merge base `cc059003d362b87d53786152ee8c28621d9c2813`) is now merged into main on top of `2f66e245a116f515ba8022db45a74e7d63bb58a8`. Before merging, `feature/native-print-workflow`, `task/embedded-atlas-20261006` and all nine `task/native-*` branches were each proven to be ancestors of that tip; no other remote branch carried commits outside main or the tip.

Ten conflicts were resolved by role rather than by side. The Appearance shape page keeps main's live geometry preview and margin wording at the redesign's body size, and main's typography capability note now wraps with the shared padding metric because the redesign removed the old padding constant. The Export dialog keeps main's header-encryption revalidation with the redesign's padding. Handoff, roadmap, README and integration records keep both sides' facts with the newest first; the continuation prompt is main's. The two Cantonese Prepare articles keep main's fuller translation and now translate the current English text.

Three preservation fingerprints written on the redesign line were moved to main's newer method bodies after confirming that each merged body is byte-identical to main's and that the redesign left it untouched: Export dialog validation, execution and bindings; the drop-down lifetime guard in `ComboBox::OpenDropDown`; and the six Preferences and setup anchors, which now compare against main at `2f66e245a`.

Platform-neutral checks on a host without the Windows compiler or wxWidgets: the node source contracts report 494 of 521 passing on main, 657 of 693 on the redesign tip and 711 of 757 on the merged tree. Every remaining merged failure also fails on a parent with the same cause, or needs the Windows compiler, configured wx headers or network access; the Material conversion contract fails the union of both parents' offender lists. CMake source contracts pass 8 of 12 on main and 7 of 12 on the redesign tip and merged tree (the redesign tip's MainFrame split-button contract). The strict Cantonese catalog check passes on the merged tree (8,102 entries) and fails on main. The offline render check timed out on every tree, and the two gettext-based catalog scripts could not run on this host.

No native compile, installer, launch or screenshot exists for the merged tree. Main's preserved unfinished security wiring still leaves `MainFrame::open_service` without its `result` declaration and calls an undeclared `GUI_App::school_credentials()` from Preferences; the merge leaves both unchanged, so the next native build is expected to stop there until they are repaired.

粵語：重新設計同準備工作線已經合併入 main，十個衝突按角色處理，兩邊行為同紀錄都保留。三個保存指紋已經對齊 main 較新而內容完全相同嘅方法。合併後只做咗跨平台原始碼檢查；原生建置、安裝程式同畫面仍未驗證，而 main 原有嘅兩處未完成接線仍會令下一次原生建置停低。

## Update check fix, 6 October 2026

Root cause ([issue #46](https://github.com/Ding-Ding-Projects/BambuStudio/issues/46)): `GUI_App::check_new_version()` decided that a release was newer by comparing its UTC `published_at` with `SLIC3R_BUILD_TIME`, the build host's local time without an offset, read with `std::mktime` in the user's time zone. In America/Toronto the three-hour margin became about seven hours, so a release published soon after the installed build was not offered; in Hong Kong it fell below zero, so a copy could be offered its own release. An installed copy ran Squirrel's `Update.exe` only after that comparison said newer, so Update.exe's own package-version comparison never got the chance to decide. Separately, the 4 October quiet-workflow change made a successful background update silent and dropped its failure fallback, which left `ui-md3/tests/app-auto-update.test.mjs` failing on main.

Change (uncommitted at the time of writing): `src/slic3r/GUI/AppUpdateCheckPolicy.hpp` parses `YYYY-MM-DDTHH:MM:SSZ` strictly and compares with calendar arithmetic, without any time-zone API, and holds the routing and outcome decisions. `check_new_version()` uses it with `SLIC3R_BUILD_TIME_UTC` and keeps the three-hour margin; an installed copy with "Update automatically" on runs Update.exe at every check, and `start_auto_update()` receives the time verdict. A background update shows the ready banner on success and one non-blocking failure notice per release when a newer release was not staged; a manual check opens the download dialog on a real failure and the newest-version message when nothing is newer. `scripts/check-quiet-prompts.mjs` still forbids any download dialog outside an explicit request and now also requires the background notices to be non-blocking. Documentation, both Cantonese twins, the catalogues and the offline documentation bundle are updated. Copies built before this fix have no compatibility path and must be reinstalled once from the latest `Setup.exe`.

Verification is local and source-level only. `tests/app_update_check_policy_test.cpp` passes with g++ 13 and clang++ 18 under `TZ=UTC`, `America/Toronto` and `Asia/Hong_Kong`, and fails as expected when the margin comparison, the month offset or the skip rule is mutated. The updater node contracts, the quiet-prompt contract and its CTest registration, the Cantonese catalogue check and the documentation bundle check pass. `GUI_App.cpp` was not compiled: the native compile is pending the hosted Windows build, and no installed copy has yet been watched updating.

粵語：更新檢查以前用構建主機本地時間同用家時區比較，導致多倫多漏咗新版本、香港重複提示同一版本；而家用 UTC 同純運算比較，已安裝副本每次都問 Update.exe。背景更新只出唔阻住你嘅通知。只做咗本機獨立測試同原始碼合約，原生編譯要等雲端 Windows 構建。

## Integrated source and current acceptance, 6 October 2026

All reviewed local continuation tips are now ancestors of pushed main `d12a00862633e50865d908dab26908ef892f3a43`. The two workflows triggered for that revision completed successfully: [cloud compression](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/37538336754) and [website deployment](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/37538336681). The manually disabled Windows build/release workflow was not enabled, and no release was created.

Only the primary working directory remains registered. Across both cleanup phases, 41 local source branches and 35 remote source branches were removed after preservation and ancestry proof. Twenty archival tags preserve the expanded phase's exact source tips. Two workflow-bearing branches, `feature/mcp-integration` and `feature/ui-integration`, remain because existing workflow wiring references them. Their linked directories are gone. Remote-only continuations outside the reviewed local inventory remain untouched.

Update, 6 October 2026: the workflows that referenced `feature/mcp-integration` and `feature/ui-integration` now trigger on `main`, so workflow wiring no longer requires either branch.

All 31 linked working-directory registrations were removed. Twenty-nine directories were fully removed; two unregistered remnants remain. The local-mediation directory has long-path leftovers, and automatic approval review rejected its subsequent PowerShell recursive removal with `blocked by policy`. The PDF-package directory removal returned `Directory not empty`, and its subsequent exact PowerShell removal was also rejected by automatic approval review with `blocked by policy`. Neither remnant is represented as deleted. The native dependency cache was preserved in the primary directory before its owning linked directory was removed.

Focused verification passed 23 JavaScript checks: 11 native lifecycle, eight scroll-owner and four notification consumer-contract checks. The native reviewed-selection executable also passed retention, missing-target and filtered-export checks. The final native build attempt through `build.bat` exited 1 before bootstrap with `Administrator approval is required before the build bootstrap starts.` This does not invalidate the successful hosted workflows, but it leaves current native compilation and runtime acceptance unverified.

[Issue 60](https://github.com/Ding-Ding-Projects/BambuStudio/issues/60) records the exact source continuations, recovery tags, acceptance checklist and next actions. Integration does not claim those unfinished features are accepted. Historical records below describe their original revisions and process observations, not currently running producers.

The lossless replacement `BambuStudio-compact-20261006T225329Z.7z` contains all three snapshots (415532, 5092, 5119 entries), with 23,215 unique content blobs. Its size is 643,453,708 bytes and SHA-256 is `2a48f492ae0bb55d7e3ea36a6d65953d7cf15bc0f198f07059bf34ccb9c9ab11`. Integrity, complete blob readback, original-path/metadata mapping and representative restoration passed. Independent restoration also recovered the original 1,528,330-byte all-zero index. The three superseded archives were removed after verification. Archive storage changed from 9,018,540,982 bytes to 643,453,708 bytes, a reduction of 8,375,087,274 bytes (92.87%). These are verified local synchronized-folder byte counts; cloud quota propagation was not independently measured.

粵語：所有已檢視本機來源已整合並推送，兩個觸發嘅工作流程通過；只剩主工作目錄登記。原生完整建置因管理員批准未能開始，產品驗收仍然由第 60 號議題跟進。兩個未登記目錄殘留仍未移除。備份替代版本已完整驗證；原備份移除結果以上面實際紀錄為準。

## Preservation and eligible cleanup completed, 6 October 2026

All nineteen original source continuations are remotely preserved. The completed historical documentation continuation is integrated. Verified archives preceded removal of 21 local branches, 17 remote branches and nine linked directories. Final inventory: 23 branches and 23 directories; unfinished work and protected state remain. Read [the exact report](docs/integration/closeout-20261006.md). No new product acceptance or release is claimed.

粵語：來源保存及合資格清理完成，未完成功能同受保護狀態全部保留。

## Latest verified production and startup state

The exact root build retry passed at `2026-10-06T16:43:57.0661669Z` for `cc059003d362b87d53786152ee8c28621d9c2813`. Post-run metadata-only recovery preserved the complete index tree after the preceding source-state failure. The exact root installer started at `2026-10-06T16:45:58.9532106Z` and is running; package verification remains pending.

Reviewed preparation is preserved separately at `1fa14f33a025e58f2a82ef4e21d4edeff027c6ea`, with 38 preparation and 33 native-review checks passing offline, all 55 declared states covered and 147 translated articles current. Two authorized visible attempts exited before inspection. The latest actual target code is `0xFFFFFFFF`, observed before verified teardown. There is no probe or screenshot. A process-specific loader diagnostic is being prepared; its cause remains unproved.

Later visible-desktop and screenshot requests supersede the older launch exclusion. Installer execution, physical printing and release publication remain excluded. The [current continuation](CLOSEOUT_PROMPT.md) and [issue handoff](https://github.com/Ding-Ding-Projects/BambuStudio/issues/55#issuecomment-6021087940) distinguish these results. The following older records retain historical source and verification states; they do not override this update.

## Historical records

## Preparation-line progress before the exact-main result

Remote main is `4e18b78b3f8a78ebd63f875fb4b06b28db433afb`. The exact-main producer completed native staging but returned exit 1 for stale generated-file index metadata. Raw bytes equalled HEAD and the entire index tree remained unchanged after post-run refresh. The exact root retry started at `2026-10-06T16:36:39.3765008Z` and remains pending.

Reviewed preparation and target-exit diagnostics are integrated at `f260b6fab51e23730a6e9d831df756566c104cd7`, with 38 preparation checks and 33 native-review checks passing offline. All 55 declared state pairs are covered; 147 paired articles and 1,296 changelog entries pass translation validation. The first authorized visible attempt started the owned target but it exited before inspection. Teardown was verified; no probe or screenshot exists. The reviewed helper now records its exact exit before teardown for the next diagnostic attempt.

The later visible-desktop and screenshot requests supersede the older launch exclusion. The current [continuation](CLOSEOUT_PROMPT.md) is authoritative. Every older source identifier, pending-integration statement and no-launch statement below is a historical snapshot rather than current authorization or evidence.

## Independent progress during compilation

The running producer remains pinned to `cc059003d362b87d53786152ee8c28621d9c2813`. The reviewed nine-boundary inspection queue, corrected live-regex restoration walkthrough and paired-article index checks are preserved separately at [`19d32db164955d4207f6dc89b64b65d13ebfe0d4`](https://github.com/Ding-Ding-Projects/BambuStudio/commit/19d32db164955d4207f6dc89b64b65d13ebfe0d4) on `task/upstream-development-20261006`. These preparation changes preserve native source and are not rendered acceptance. The full redraw remains outside this build-only verdict.

## Exact-main verification

The isolated `build.bat /s -DependencyCacheDirectory <verified-dependency-root>`
invocation started at `2026-10-06T13:55:51Z`, pinned
`cc059003d362b87d53786152ee8c28621d9c2813`, and remains active. Its application
build and installation staging directories were absent before this invocation;
only the existing supported dependency prefix is reused read-only. This proves
neither a pristine operating-system bootstrap nor a successful terminal build.

During compilation, generated `routeTree.gen.ts` has an empty content diff and
raw blob identity `bc5e97ff6fcb9d164c3f1ecd84e9830ef29c68f9`, exactly matching
the committed source. The reused checkout nevertheless reports a modification
because its cached CRLF-era index metadata differs. The live source and index
remain untouched. Record the actual terminal verdict before any metadata repair.

The separate redesigned candidate `a28944e3c14b2066ee63d14151c8aca23066d743`
passed `build.bat /s` at `13:04:12Z` and `build-installer.bat /s` at
`13:18:59Z`. Independent verification matched all 13,639 SBOM files with staged
and packaged bytes, including 310 bundled documentation articles. It also
verified the unsigned Squirrel outputs, source identity, package metadata,
RELEASES hashes and lengths. These results belong only to that candidate.
The combined redesign and reviewed local inspection route are preserved at
`e9dd8e0a7c0200f212cb777a4bc7d5918f2ccecc`; they have not been integrated into
main. Appearance, layout, complete feature preservation and runtime behavior
remain unverified. Application launch, installer execution, physical printing
and manual publication remain excluded pending explicit scope resolution.

See [the current report](docs/integration/build-verification-20261006.md).
The records below are historical diagnostics, not current production state.

## Historical continuation boundary

Both exact root entrypoints and independent package-byte verification passed at `a28944e3c14b2066ee63d14151c8aca23066d743`. The latest authoritative continuation is [CLOSEOUT_PROMPT.md](CLOSEOUT_PROMPT.md). Main remains `cc059003d`; the complete redesign still lacks current rendered acceptance. The local initial-shell route has both independently reviewed repairs combined at `b777219432f1df917fbd7638dd7f2105afc2ff1d`, plus the paired documentation correction in this update. All 26 non-window checks and read-only validation of the actual immutable build receipt pass. The source documentation inventory now has 144 paired articles; the earlier a28944e3c package contains 310 total Markdown articles and does not contain the two new local-review articles. The launch-scope clarification remains pending; no application or installer has been executed.

## Earlier source and verification records

Both exact root entrypoints passed for `a28944e3c14b2066ee63d14151c8aca23066d743`: `build.bat /s` returned 0 at `2026-10-06T13:04:12Z`; `build-installer.bat /s` returned 0 at `2026-10-06T13:18:59Z`. The installer invocation ran from `2026-10-06T13:05:30Z`, lasting 13 minutes 29 seconds. Independent byte verification passed for all 13,639 SBOM files against both staged and compressed bytes, all 310 bundled articles, both compiled catalogs, source/version metadata, RELEASES hashes/lengths and the unsigned PE boundary. The generated execution stub's executable section matches the pinned Squirrel template. No installer or application execution, visual acceptance or release publication is claimed.

### Native-build milestone retained below

Exact root `build.bat /s` succeeded with exit 0 at `2026-10-06T13:04:12Z` for `a28944e3c14b2066ee63d14151c8aca23066d743`. The observed run started at `2026-10-06T12:41:43Z`, lasting 22 minutes 29 seconds. Source was clean before and after. Native compilation/linking, pinned renderer staging and the automation companion completed. Exact `build-installer.bat /s` is now running against the same unchanged source; installer production and byte verification are still pending. No application launch, installed-copy behavior or rendered acceptance is claimed.

### Earlier producer results and incorporated repairs

The exact root build at `4147ca9eeb0004f7e18b4a2f5a8c6cb190975d21` ended with exit 1 at `2026-10-06T12:30:40Z`, after 1 hour 26 minutes 18 seconds from source pinning. The earlier three compiler causes did not recur. The remaining diagnostics were the nozzle-card helpers declared on the wrong class and the nozzle status icon calling an unsupported Button member. Reviewed repairs `a913ae69cb250862e55143949043da964c527d04` and `7b70048ed946bf128463789a8f729bf1ac11c4b6` are incorporated in `e78328d15b6bcaf97d73568c26f70f64494735b9`. Independent real-header MSVC checks passed, with deliberate C2039 negative cases. Full native production verification remains pending. No source or index changed during the completed producer.

Verified remote `main` is `cc059003d362b87d53786152ee8c28621d9c2813`. Reviewed combined source before this
record is `a42c09977ae2d123b9a44dec7d590ab315ec2706`. It includes the reviewed shell/tab drag and focus
repairs, selection controls and their allocated-size lifecycle, Appearance
property-page reflow, humidity placement, calibration viewport/preset/result
layout and wheel routing, and device-name validation ordering. Design records
currently prove 69 source receipts across 33 families and five documentation
receipts at their explicitly pinned `4147ca9ee` snapshot. All 1,204 obligations
and 56 structural boards retain their existing truth states; source receipts
do not silently acquire rendered acceptance.

The last exact `build.bat /s` producer started at `2026-10-06T08:58:03Z`
against `05dd932d4de51384742375cb277d51d19e97039f`. Application configuration and generation completed,
DeviceWeb advanced, and native compilation started at `2026-10-06T09:08:30Z`.
It ended with exit 1 at `2026-10-06T10:26:28Z`, after 1 hour 28 minutes 25 seconds.
No primary source or index was edited during that producer. Its generated route rewrite has the same normalized blob but
appears dirty under the current checkout line-ending settings. The exact-path LF
repair is reviewed, tested and delivered to main for the next reconciled run;
source-identity checks remain unchanged. The generated bytes were preserved after
termination before reconciliation. The subsequent exact root retry ran at
`4147ca9eeb0004f7e18b4a2f5a8c6cb190975d21`, pinned by the producer at
`2026-10-06T11:04:22Z`. The normalized generated route was proved equal to HEAD,
its raw bytes were preserved, and the production checkout was clean before
fast-forwarding. That producer ended with the nozzle diagnostics recorded above; documentation work remained in separate checkouts.

The confirmed native GUI diagnostic
is `StaticBox.hpp:91`, MSVC `C2397`, implicit integer-to-double conversion in a
brace initializer. Reviewed repair `661f4678e430e6832a510fa20cba420d735c68f1`
is incorporated in the candidate. Its actual-declaration compiler check passes
and all four density assertions pass independently. Local builds remain
authorized with bounded repair retries; no additional external-wait approval is
needed for local compilation. The failed run is not a successful native verdict.

The same native pass exposed `StatusPanel.cpp` C2664, where the printing-title
helper accepted `Label*` but the member is `wxStaticText*`, and `Tab.cpp` C2039
for nonexistent `wxSizerItem::SetSpacer`. Reviewed fixes `ac04eda5` and
`9bb8eeb7` are incorporated. Independent checks compile the extracted production
helper/member/calls and spacer statement against the real configured wx headers.
Both passed; full translation-unit and production builds remain pending.

The preceding root run at `5e3f28274` ended at `2026-10-06T08:44:32Z` with the
OCCT quoted-flag export diagnostic. The source-template repair now preserves
exact compiler flags and repeat-safe patching; its five actual-template assertions
passed independently. Eight disposable Git assertions verify generated-route
line endings without accepting real content changes.

Latest independent UI checks include 13 shell source cases plus compiled layout,
drag and focus helpers; 8 selection source cases and 7,296 geometry/lifecycle
assertions; 14 calibration layout/preservation cases; 5 humidity cases; 22
Appearance cases; and 10 result/device-name cases, including 26 validation-order
assertions. The default result fixture now compiles once and executes both modes:
six geometry cases and six wheel-routing cases passed independently at
`7334513f1fdcb8c84bd0f57f9a2cb750c85fc7c8`. This is non-window coverage, not native
event-delivery or rendered acceptance.

The next incorporated source units add shared floating framing for twelve
existing tool inspectors, readable Regex/Export details, and the Cantonese
shell/tab companion. Three framing checks plus nine reader and seven overlay
checks passed independently. Connection/send disclosure availability and caption
ownership repairs are incorporated, with three focused tests and 172 compiled
owner assertions passing independently.
AMS drying controls, their separately corrected troubleshooting-sizer ownership,
and nozzle selection/update presentation are now incorporated after independent
reviews. Ten source checks passed, followed by five compiled button cases and
three compiled owner/state cases. The compiled fixtures initially lacked the
MSVC environment; the corrected invocation passed both without source changes.
Shared ListBox anatomy and interrupted-hover invalidation are incorporated:
nine source checks, four geometry cases with 24,088 assertions and six hover
cases with 48 assertions passed independently.

Final source integration initially found raw scroll/table owners in seven files.
The reviewed kit-owner substitutions now pass all 29 native-control, scrollbar
and feature-ledger checks plus nine complete-caller preservation checks. The
terminology checker now preserves a singleton Python command array; six real
PowerShell fixture assertions pass. The stricter language/terminology run exposed
84 existing English catalog membership gaps, six display-override gaps and 80
missing Cantonese entries. Reviewed repair `7a681fd0f` is incorporated. All eight
focused tests pass independently, as does the complete terminology check.
Strict catalog validation accepts 8,102 translations; the existing 109
source-pending exceptions remain unchanged. All 50 documentation findings are
reconciled through reviewed translation units. The complete check passes for
143 articles and 1,296 changelog entries. A subsequent PowerShell 5.1 empty-array
reader defect is repaired at `0625de0d2`, with three actual production-AST cases
passing independently on PowerShell 5.1.26100.9444. The complete strict language
check with `-RequireComplete` now passes: 8,102 native entries, 7,109 audited
drafts, 212 DeviceWeb resources, 282 legacy keys, 334 keyed elements and 18
interface-language tests. This is source/catalog evidence, not native rendering.

The [tracked publication scan](docs/integration/public-boundary-scan-20261006.md)
inspected 11,556 UTF-8 files at `24aff6625`. All 142 lexical candidate files
received contextual review, with zero confirmed violations. Binary contents,
the nested submodule and external published surfaces remain outside that receipt.

Application launch, installer execution, physical printing and manual release
publication remain excluded. Native GUI acceptance, actual scrolling/focus,
installer outputs and the full visual matrix remain unverified. Current records
supersede dated continuation claims below without deleting their evidence.

## Build bootstrap repair, 6 October 2026

The candidate `be5e1205dcdad8f372d2ba63f367dbd7977c29c4` root build exited 1
at `2026-10-06T07:41:56Z`. OpenCV had completed; the exact later diagnostic is
wx's forward-only relocatable-prefix patch failing in `build/cmake/setup.cmake`,
`build/cmake/setup.h.in`, and `src/common/utilscmn.cpp`. The actual three-file
diff matches all intended patch changes. A strict raw reverse check fails on the
mixed-line-ending template, while the existing helper's documented whitespace
reverse check proves the entire patch already applied. The minimum repair routes
wx through that existing helper without changing it or normalizing transport.
Ten real nested-Git/CMake-template fixture assertions pass, including old forward
replay rejection, unchanged replay bytes, and preserved partial/conflicting
semantic states. Production source remained untouched. This later exact failure
does not retroactively establish the earlier baseline MSB8066 code -1 cause.

The producer command wrapper now streams native stdout through `Out-Host`.
A Windows PowerShell 5.1 fixture reproduced console text missing from the old
transcript, then verified the repaired transcript, exact native exit 7, and
terminating PowerShell exception propagation. Four focused assertions pass.
Stderr handling remains unchanged. This repairs future diagnostic capture; it
does not retroactively prove wx's underlying baseline terminal cause.

The baseline root build exited 1 at `2026-10-06T06:49:14Z`, after wx completed
its install/done stamps. The transcript's terminal diagnostic is wx's umbrella
MSB8066 custom-build code -1; the underlying diagnostic is not established by
that transcript. Separate read-only checks prove OpenCV's first three patches
already applied and its fourth applicable but unapplied. That is a verified
rerun hazard, not proof of the sole baseline terminal cause. The OpenCV recipe
now uses per-patch forward/reverse verification, skipping only proven applied
patches and retaining both diagnostics on conflict. Nine focused fixture
assertions pass, including the prior batch route's partial-sequence failure.
No downloaded production source was mutated or rebuilt during this repair.

Application configuration cache reuse now compares exact install/dependency
prefixes and a recorded content identity covering relevant source trees, selected
dependency file bytes, CMake/compiler bytes, toolchain versions and selections,
and source/install roots. The former nonnull check treated Boolean false as a
match. Fourteen focused fixture/stub assertions pass, with the old source observed
reusing a cache whose install prefix differed. Dependency content hashing adds
an actual file read at startup. Production build evidence remains pending.
Independent review identified retained CMake discovery entries after a prefix
change. The producer now verifies ownership and preserves only the prior
`CMakeCache.txt` before reconfiguration, leaving objects in place. Seven real
configure-only assertions reproduce stale prefix A and prove refreshed imported
libnoise location B, preserved cache/objects, and refusal of nonowned targets.
The root application adds bare `/MP`; its build commands now inherit process-only
`/MP1` with success/failure environment restoration. No real compile was run.

Squirrel tool reuse now validates the retained pinned archive and all tool bytes.
It uses a separate content-addressed owned cache, preserves legacy caches, and
retains invalid previous owned caches before promotion. Uncertain ownership stops
repair rather than overwriting. Twelve focused fixture-archive assertions pass,
including hidden files and hidden subdirectories. Extraction occurs directly in
cache-parent staging so TEMP can reside on another volume. No
Squirrel executable or installer is executed by these tests.

`RELEASES` now matches exact package SHA-1 and byte length for the whole produced
set. Output promotion validates sibling staging and the final directory, retains
prior outputs under a unique previous name, and restores them after a simulated
post-promotion failure. Eleven focused fixture assertions pass with a mocked PE
reader. Actual unsigned installer generation and PE validation remain pending.

The source producer now pins a clean tracked `HEAD` before compilation and
reasserts it after compilation and before and after packaging. A moved commit,
dirty tracked source, malformed commit, or failed Git read stops the producer.
Nonignored untracked files also stop production, and build-only success rechecks
source after renderer/automation staging. Eleven focused mocked-Git assertions pass. Real candidate production remains
pending; this source check cannot prove that production completed.

Follow-up dependency concurrency diagnosis found two compiler groups with eight
compiler children each on the eight-logical-processor host, with measured total
CPU usage 100%. Generated external dependency projects contained bare `/m`,
and downloaded OCCT added bare `/MP`, independently of the root `--parallel 2`.
The isolated repair forwards a validated explicit `NPROC` budget, numbers nested
MSBuild concurrency, serializes the outer dependency graph, and applies a
process-only trailing `/MP1` compiler option with restoration in `finally`.
Twenty-one script-mode/stub assertions cover validation, generated MSVC/non-MSVC
arguments, environment precedence, root argument forwarding, and restoration on
success and failure. The original source rejected by the new test was observed
accepting invalid `BAMBU_BUILD_JOBS=0`. No active-build source was modified and no
second build was started. Production evidence for the repaired concurrency route
remains pending; the live baseline build is not evidence for the new source.
An independent review then found OpenSSL's later include overwrote `NPROC`.
Its secondary detection now preserves the validated existing budget. The actual
OpenSSL detection block is exercised between root validation and subsequent
generated MSBuild arguments; the prior source failed that include-order check.

The bounded source repair starts at `9a55b7aa1e900f85c2ded1389854beefabff159f`.
`Invoke-OneClickBuild.ps1` now detects paired Strawberry Perl tools independently
of other pkg-config installations and preserves installed packages during a
maximum of two winget installation attempts. `Invoke-BuildEntryPoint.ps1` retains
the exact producer exit result. `Test-BootstrapRecovery.ps1` has nine passing
behavioral assertions; `Test-BuildEntryPoint.ps1` has six passing assertions using
a stub producer. The package-removal, unrelated-pkg-config, and exit-forwarding
regressions were observed failing before their corresponding repairs.

These checks perform no dependency installation, native compilation, packaging,
runtime launch, installer execution, or publication. A separate primary build
completed host bootstrap and started its native dependency superbuild at
`2026-10-06T05:32:08Z` with parallelism two, as reported by the coordinating task.
Its final build and package verdict remains pending and is not inferred from
these script checks.

The coordinating task verified upstream master
`da8b44ee34dd349f2ae0df3f1cbae366df482354` is already an ancestor of main,
with main/upstream comparison `1336/0`. No upstream integration was needed.


Current source: `600b38a7d1955c694433a8f1b8c5aa39e35d36bc`. Production configure has advanced beyond the earlier path-with-spaces blockers. The Cantonese catalogue production target completed with 7,991 entries and the offline documentation bundle completed. Native GUI compilation is currently running; no successful final native compile, package or release verdict is claimed. Intended release `md3-v228` and package `2.8.4814` remain pending, including exact target and downloadable-asset proof.

No test, lint or verification suites were deliberately launched. The inherited DeviceWeb production command did attempt its `tsc -b` type stage once and failed because ancestor-workspace TypeScript resolution interfered before bundling. The production route now disables ancestor workspace discovery and invokes local Vite directly. This pass therefore does not claim zero attempted checks or any passing type-check verdict. Runtime interaction, installer execution and screenshots were not performed. The maintainer's selected closure criteria remain implementation on main plus verified release delivery, not runtime acceptance.

| Delivered source | Receipt |
| --- | --- |
| Language and kit mapping, independent tone variants | `9eac2b1e2` |
| Existing MCP/CLI and Home Assistant boundaries | `117ebb818` |
| Draft identity, Undo accounting, history recording/restoration | `ae51d2e38`; supported scroll-event repair `4dcd01397` |
| Non-blocking material advice and scroll ownership | `a5443bc68` |
| Cooperative import and direct simplifier geometry | `058ebd261`, `50e2ceddc`, catalogue line-ending receipt `0f28099a7` |
| Portable Node and isolated build cache | `c0a406c98`; FFmpeg spaces `0f6ad8c40`; local DeviceWeb production bundling `1eeef972f` |
| Monotonic Squirrel package version floor | `63863c84a` |
| Recovered native offline documentation browser | `0233ee533`, translation metadata `7ab78d3f6`, repository-root bundling repair `bfe8c7d27`, integrated `600b38a7d` |
| Recovered scheduled settings | `8402906b0`, integrated `1770603c4` |
| Recovered bulk actions on seven surfaces | `e8bddc2bc`, integrated `ab7b25f65`, placeholder repair `868ea7605` |
| Correct UTC build/package producer timestamps | `8702cc52c`, integrated `6b351cefc` |

The three recovered issue #36 modules are now implemented in the combined source: native offline documentation browsing, scheduled settings and shared bulk actions. Bulk scope is explicitly seven surfaces: object list, sidebar filament rows, user presets, project version history, notification centre, multi-machine manager and config profiles. It does not claim every application collection. Unsupported operations remain explicit: immutable history has no bulk delete and only single-version restore; account-owned devices have no rename/delete here; config profiles have no delete and launch stays single-row; project-state filament slots export with their project. Existing-file export collisions are skipped; bulk cancellation stops after the current item. See [bulk actions](docs/features/workspace/bulk-actions.md).

Import cancellation remains cooperative on the UI thread. Indivisible reader, hull calculation, object copy, texture application or final scene update can delay the next cancellation opportunity without a strict time bound; rollback can itself fail under resource exhaustion. No transactional runtime acceptance or exact dimensions/volume/deviation guarantee is claimed. Issue #16's companion license/HACS decision remains separate; Bambu Studio client delivery neither grants redistribution rights nor claims that companion validation passed.

Next: obtain the final native build verdict, package the intended source, push current records to main and prove its reference, verify the unique non-draft release and all required downloadable assets, then close only eligible scoped issues. Cleanup remains pending verified archive, inactivity and ancestry proof. Earlier acceptance remains historical evidence.

## Historical handoff record

# Official-source reapplication handoff

## Historical interface integration record

The following source and verification history predates the current reconciliation. Its earlier task restrictions and pending states are historical, not current authorization or current verification.

# Bambu Studio handoff

## Current verification, 2026-10-03 UTC

Production compilation and packaging passed in run
[37139881377](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/37139881377)
at exact source `75770f71f59358514df9d5af42b38402e538116c`. Build job
`111252033608` completed successfully at `2026-10-03T18:13:49Z`, including
native compilation, Cantonese catalog, imported DLLs, Squirrel creation, package
validation and installer upload. This verifies the two-qualifier const repair
through the real production build. The complete workflow remains pending release
publication in its existing non-canceling serial queue.

Earlier run `37138948887` at `68dabac8f16b83065c0e58a05e687a0708f3ecde`
also completed its native build and packaging job and waits publication. Its
managed automation job passed 27/27 cases. No installed behavior is implied.
The first observation ended after 55 minutes; the later candidate observation
ended at `2026-10-03T18:15:45Z` with publication pending. Do not restart the same
bounded observation unchanged. Resume upon a terminal result or matching release.

At that verifier, hosted contracts `37139896660` passed nine Python cases,
four invalid-desktop cases, four invalid-executable cases, actual absence and
persistent lifecycle checks. Four exact CRLF source hashes were independently verified.
Authenticated diagnostic `37139898854` completed encrypted transport, but its driver
exited 2. Exact-thread opening, process equality, exit-code observation and handle
closure passed. `GetThreadDesktop` returned null with immediate native code 0;
the name query was not reached and no continuation was written. Four source hashes
and the 6,382-byte restricted log hash independently matched. Debugger stop,
owned-process cleanup and named-desktop closure were verified.

`STILL_ACTIVE` is contextual exit-code evidence at the initial debugger break,
not unconditional liveness proof. No failing initializer has been identified.
Further diagnosis of historical package `md3-v190` is held. The next runtime step
requires the current candidate's matching package and immutable release tag.

All product compilation, checks, packaging, installation, slicing and UI execution
remain on hosted Windows runners. New feature work is frozen. No physical printing
or transfer is included. Installed vocabulary, menus, animation, combined actions,
cancellation and the complete measured display matrix remain unverified.
`main` advanced independently to `0c967a55786c07ef639a2cbefbe922b619c157d3`.
A read-only comparison predicts three conflicts at the future integration:
`CLOSEOUT_PROMPT.md` and `src/slic3r/GUI/Widgets/MD3DialogChrome.cpp/.hpp`.
Preserve both the candidate's entrance motion ownership and main's caption title
following/SyncTitle. HANDOFF, README and ROADMAP also require factual reconciliation.
The eventual combined product requires its own hosted build and installed evidence,
including title changes across show/hide/reopen and stacked Plate Settings geometry.
See [integration readiness](docs/features/automation/integration-readiness.md).
No actual merge, final green-main result, archive or deletion is claimed.
The latest request to apply upstream updates was checked against the fetched
`bambulab/BambuStudio` default `master` tip `da8b44ee34dd349f2ae0df3f1cbae366df482354`.
It is already an ancestor of integration source `667ae19a1` and remote main
`0c967a557`; both missing-commit counts are zero. No upstream product merge is needed.
Earlier sections below are historical.

## Active repair update, 2026-10-03

The allowance has been restored; the latest verified account reading is 99%
remaining. The green combined result remains the priority and new features stay
frozen. All product builds, tests, packaging, installation and UI execution remain
on hosted Windows runners. No physical print or transfer is authorized.

Combined run 37103897508 at 4409b3afd2051b6f3017d864e001c1145496db38 failed with
C2662 at StateHandler.cpp:25: the const StateColor reference calls a non-const
colorForStates(int). Independently reviewed repair e8c1614d150b62366d6c02f72c020ee0131c6e3b
adds const only to that method's declaration and definition. Its algorithm is
unchanged. The next combined build must compile this exact repaired candidate;
pure motion contracts cannot replace production compilation evidence.

Startup contracts 37103710012 passed at de733332b0cadce9508f29581fa09c3c3758afb7.
Authenticated diagnostic 37103711674 from the same verifier transported evidence
successfully but its driver exited 2. Four exact CRLF verifier hashes and the
6381-byte restricted log hash independently match. Acknowledgement, unique target
identity and debugger/target Job membership passed. The desktop lookup raised
before its equality result was assigned; continuation was not written. It is an
unavailable lookup, not an observed mismatch. The next bounded repair separates
GetThreadDesktop and GetUserObjectInformationW observations without weakening
ownership, deadlines or teardown. No product initializer cause is established.

Evidence: docs/features/automation/hosted-startup-creation-37103711674.json.
Installed interactions, temporal pixels and the complete measured display matrix
remain pending. Main remains ce883543177ef7df46fa5b798dcc5c7f3d2f8020.
No final green-main verdict, archive or deletion is claimed. Earlier entries below
are historical observations and are superseded by this update where states differ.


## Latest preserved diagnostic candidate

Source de733332b0cadce9508f29581fa09c3c3758afb7 includes independently reviewed
fixed stage/count/boolean startup observations. Owning source d05f396a8928c0f75294f26e8fa62324255642e2
and integration source are pushed and verified. No acceptance predicate, strict
symbol rule, containment check or deadline was weakened. No local product execution.

Changed hosted contract run 37103710012 and diagnostic run 37103711674 are queued,
both verified at de733332b0cadce9508f29581fa09c3c3758afb7. A bounded 55-minute
observer was started; its eventual result must be read before claiming a verdict.
An older combined source 6c5e619aaa63b00944951d5caaf30b9d1c415185 completed its
product build in run 37099792250 and waits publication. That does not validate
the current motion changes. The 414e combined run37103221827 remains queued.

Latest verified allowance: 24% remaining. New features remain frozen. No active
implementation worker remains. Next meaningful work requires a changed hosted
verdict or the new authenticated diagnostic. Do not relaunch unchanged checks.
No final main result, release completion, archive or deletion is claimed.


## Verified priority update, 2026-10-03 UTC

The current priority is a green combined hosted result. New feature work is
frozen, including the unimplemented asynchronous STL and native page-content
composition proposals. The latest account reading reports 25% remaining;
start preservation-first closeout at 10% or less. No active goal is recorded.

Preserved integration source: 414e7d8139060bf4d64cf4d0644dcb7ddcb7cf63.
The matching combined build is run 37103221827, queued at the last observation.
Earlier combined runs 37103084994 and 37101358049 are also queued. No concrete
queue cause is exposed. Do not cancel existing runs or infer a quota cause.
Main remains ce883543177ef7df46fa5b798dcc5c7f3d2f8020.

Hosted temporal contracts passed: run 37102495898 has 18 distinct passing cases
at fa1cd3eb579e23ed7e5af01a0a6ab00a6ac47d13; run 37103221335 has 25 at
414e7d8139060bf4d64cf4d0644dcb7ddcb7cf63. Original case hashes, counts and all
three/five source hashes were checked against their exact CRLF checkout bytes.
The receipts below retain that representation explicitly. Neither run starts
the product, installs it, captures it or proves rendered motion.

Startup contract run 37102256371 passed at e50f5dac1074055e02be230bfdc5dd98d829e5e6.
The matching diagnostic 37102257995 completed transport successfully but its
driver exited 2. Two independent authenticated reviews verified all six source
hashes and the 6382-byte private log hash. Exact OS symbols and sls readback now
succeed. No g continuation or initializer exception was observed. The report
omits the individual ownership/timing stage that prevented acceptance. A bounded
fixed-stage/count/boolean diagnostic repair is in progress, preserving all
ownership predicates, strict symbols, containment and deadlines. The original
initialization error 1114 remains unresolved; no product fix is inferred.

Next: independently review that narrow diagnostic repair, preserve it, execute
its affected hosted contracts and one changed diagnostic, and follow existing
combined build verdicts. Installed vocabulary, actual cancellation, Slice and
Print/Send, context menus, temporal pixels, minimum geometry and the full measured
language/theme/DPI matrix remain unverified. No physical printing or transfer.
All product execution remains hosted-only. No archive, deletion, main integration
or final green-main claim has occurred.

Evidence: docs/features/automation/hosted-temporal-contracts-37102495898.json,
docs/features/automation/hosted-temporal-contracts-37103221335.json and
docs/features/automation/hosted-startup-creation-37102257995.json.

Earlier entries below are historical observations; this update supersedes their
queued-state and current-source statements.


## Current continuation, 2026-10-03 UTC

Preserved integration source is c7aefb4b84f31a4bc2519d8052ac78b3ccaa3a17.
Main remains ce883543177ef7df46fa5b798dcc5c7f3d2f8020. No incomplete task source
is eligible for completed-main cleanup. No archive or deletion occurred.

Hosted minimum-observation run 37097667386 passed 9 cases at e23e708d694b2d843f759d9eb828930806afa001.
Hosted lifecycle run 37097668663 passed 14 cases in 12,326 ms at that same source,
with verified cleanup and no Settings mutation. Startup-creation preflight
37097740908 passed 7 Python cases and 4 actual invalid-desktop rejections at
23cf74f62ace65b6529e250f64bfeea037db7ba2, without starting the product.
Exact original receipts and hashes are retained in
`docs/features/automation/hosted-focused-contracts-20261003.json`.
These results do not establish rendered behavior or carry forward across changes.

Standalone 150% run 37096062899 measured 144 DPI at 1920x1080; standalone 200%
run 37096376814 measured 192 DPI at 1600x1200. Both restored original 1024x768
and 100%/96 DPI with verified containment. Their private preselection images
show available choices, not the resulting product DPI or rendering, and contain
account identity. Do not publish them. Product minimum observation remains pending.

Authenticated launcher evidence from 37096825183 proves Mesa loaded, followed
by LoadLibraryExW(BambuStudio.dll) error 1114 before the product entry point.
The responsible initializer is unknown. From-creation debugger run 37098366121
failed at verifier 23cf74f62ace65b6529e250f64bfeea037db7ba2, targeting fixed
md3-v190 / 35d1074faea221fa4f289f1db1e0ee428a90d701. Worker-tree termination
was verified; desktop closure was not. Evidence was withheld. Independent
source review found the wrapper incorrectly required a nonzero CLI exit for
normal JSON absence responses, and separate one-shot invocations could not
retain desktop ownership. Persistent lifecycle repair 90b8b8d9453842dc4022a0954766e20dff4932a3 passed
two independent source reviews and is integrated at 0b079632b. Hosted lifecycle
run 37099135961 failed after nine Python cases and four desktop rejections: the actual
absence contract did not pass. No product started. Child exit/stage were not retained;
a working-directory mismatch remains unproved. Reviewed repair 398dffea resolves
absolute helper paths and retains fixed numeric classifications. It is integrated
at ea1464255. Changed product-free run 37100209956 failed before Python started:
CreateProcess stage 6 returned native code 123, exit sentinel -1, terminated true.
The actual malformed executable value remains unobserved. Scalar executable repair
9018b11e passed both source reviews and is integrated at f99dc5782. Changed
product-free run 37100483720 passed at that source: nine Python, four desktop
rejections, four invalid executable forms, actual absence and persistent lifecycle
verified, both contained exits zero and termination verified. Two Python matches
were observed on this runner; previous malformed arguments remain unobserved.
Actual from-creation diagnostic 37100674583 completed with partial encrypted
output and verified teardown at verifier d3359fbdf, targeting fixed md3-v190.
Driver exit was 2. The matching local protected key is unavailable, so contents
remain unopened. Additive v3 recovery 8da54ff78 preserves all old recipients;
new diagnostic 37101357236 is queued at c7aefb4b8. Product startup remains unresolved. Evidence requirements remain unchanged. The exact response
from this failed attempt was not retained and must not be reconstructed.
See docs/features/automation/hosted-startup-creation-37098366121.json.

Two independent reviews accepted vocabulary source 065bf15868da0f639ac24c4844f4d49a3247559f
and contract-only follow-up 5f93c75737d9f125df80cd853333f6fede593fbd. The owning
branch was pushed and verified before integration. Malformed JSON preserves
alpha, replacement clears rejection status, unsupported schema preserves beta,
and clearing restores baseline. Three actual original title getters are bound
to the captured title identity. Hosted run 37098551711 passed all nine contracts in 0.656 seconds at fe20b5637,
including deliberate removed-comparison regression. The 28 genuine captures,
actual installed getter observations and painted wording remain pending. No canonical private vocabulary payload was uploaded.

Earlier native-services 37085341046 and MCP 37054493889 passed. Combined
37056354867 failed overall. Cancellation contract 37095515540 passed 18 cases;
real cancellation and combined actions remain unverified. Observation of build
37092713387 expired; do not resume polling it. No final combined main verdict exists.

Next: verify repaired persistent desktop ownership and teardown on hosted Windows,
obtain authenticated loader evidence, repair only a supported product cause,
then build a matching package and verify
installed MCP, menus, vocabulary/persistence, Slice and Print, Slice and Send,
cancellation and the full language/theme/size/scale matrix. All product compilation,
tests, installation, slicing and UI execution remain hosted-only. Preserve final
printer confirmation; no physical printing or transfer is authorized.

Latest user steering explicitly requires animations and transitions throughout
the GUI, with Astra implementation and independent review. Existing motion is
partial. Shared policy/lifetime foundation c309da8a and persisted system/reduced
preference passed two independent source reviews and are integrated at ea1464255.
Hosted run 37100211528 is queued against that foundation. Additional reviewed
control/tab motion 53c96f649 and notification/progress e83163284 are integrated
at 8a2750717, alongside transient entrance 20280c50e. The combined pure policy
count is now 26, pending hosted execution. Those outcomes do not prove real timers
or rendered transitions. Reviewed native/canvas menu 4e3acd093 and selection-feedback 7317abf75 are
integrated at 7f63c689e. Real wx event-loop fixture 0a5acd666 is integrated at
a266dbbf5. Hosted run 37100814236 passed fourteen actual cases with 95 assertions
and rejected the compiled Stop mutation specifically at explicit_stop (exit 1,
one completed case, 22 assertions). Both contained processes terminated and
both desktops restored/closed. Two independent receipt/hash/chronology reviews
accepted the retained outputs; executable bytes were not uploaded. Preference acquisition is injected in this
fixture; actual saved settings, OS lookup and product pixels remain outside it.
Further reachable modal/child-list/regex-builder transitions and adversarial
coverage/correctness reviews continue in separate owned lanes. Remaining slices are
native state/tab indicators; panels/dialogs/tooltips; native and canvas menus;
notifications/progress. Preserve immediate semantic state, cancellation and input,
interruptibility, reduced motion and hidden-owner lifetime safety. No universal
motion coverage or smoothness claim is made. Material Designer creation/export
tools are unavailable and local GUI execution is prohibited; reuse checked-in
references and retain a target-owned motion inventory plus later hosted temporal
and clipping evidence.

Two newly confirmed menu source defects are repaired on the integration branch:
assembly Export search/builder, bounded layout and keyboard rows at 866bd20b;
canvas regex Whole word parity at ba8b0a0e. Both had two independent source reviews.
The latter calls an actual production evaluator and includes a real-worker parity
case that cannot pass through fail-open visibility. Hosted native verification
37099796194 is queued at 6c5e619aaa63b00944951d5caaf30b9d1c415185. Compilation,
actual assembly/preview interaction and visible motion remain pending. The existing
menus flow still lacks direct builder interaction and full native/canvas invoker
coverage. Do not silently treat the two original menu fixtures as exhaustive.

Before completion: integrate completed verified work into main, push and prove
its exact remote SHA, obtain the combined result for that actual candidate,
update public records, verify the dated complete archive, then remove only
inactive clean task-owned candidates whose tips are ancestors of pushed main.

## Latest verified state, 2026-10-03 UTC

Display run 37095764151 at 67eada8bda7b2fd6d5a589547004eea8415d559f passed
13/13 lifecycle cases in 14127 ms, then failed 200% selection. Both observed
navigation destinations were acknowledged. The fresh selector exposed 150%
but no 200% option. Original resolution and 96 DPI were restored, both process
trees terminated and recovery uncertainty was false. Both encrypted images
passed administrative integrity opening and two independent pixel reviews.
The complete popup shows 100%, 125%, 150% and 175%, without a menu scrollbar
or clipped option. Visible account identity prevents publication. One targeted
150% run 37096062899 is pending at 54ff825c0b2c8c2e005e9b46435a8ceb5e15bc46.
Startup-only diagnostic 37095786787 at verifier 3467c83155b4a3881a306eeb5ac9060bdb381ea2
failed against the separately bound md3-v190 product. Independent 11-file
manifest validation succeeded before private opening. The evidence confirms
natural early exit 4294967295 (0xFFFFFFFF), completed holder teardown and empty
stdout/stderr. Cause remains unknown. Bounded task-owned profile-log collection
is the next diagnostic; no product repair has been inferred from the exit alone.

The one-hour observation limit for combined build 37092713387 expired at
2026-10-03T04:17:36Z. Its final observed state was publication pending after
successful build/package jobs. Leave it intact; no final release verdict is
claimed and polling this expired observation lane has stopped.

Hosted run 37095515540 passed all 18 cancellation-observation cases in 0.172 s
at 18d6f1c3f60ec8d34d70829d3ca7e056edf244fa, including a deliberate mutation
of the production epoch comparison. This validates the stronger driver contract,
not installed cancellation. Reviewed startup collector acb80bee433966b6b655711fdae81e8475ae1970
is integrated in 2f8ce41c18c7f5fb0984ac4ec9187649130ea04a. Its first hosted
diagnostic execution remains pending. Main and cleanup are unchanged.

Installed baseline runs 37094960913 (MCP), 37094962319 (vocabulary), and
37094963874 (cancellation) failed after validated Squirrel installation at
35d1074faea221fa4f289f1db1e0ee428a90d701. Their authenticated private runtime
receipts report the same startup ownership exception before any interaction or
capture, with verified teardown. This does not establish a feature defect.
Bounded encrypted startup diagnostics are being added without relaxing ownership
or timeouts. Cancellation evidence also needs independently reviewed correlation
with the post-cancel native epoch and a newly accepted completion event.

Read-only Colors discovery 37095094318 at 99ace4b670af24d34c1ba6761b59256ae5e71cb6
returned 130 controls, no display mutation and verified teardown. Its deliberate
unavailable exit is not a provisioning success. Reader 5211a57bd68320856f90d297b02ad146b13f4a2f
authenticated the private inventory against exact run, source, destination and
probe hash. Positive destination recognition remains under review.

Hosted lifecycle run [37094628859](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/37094628859)
passed 11/11 cases in 13615 ms at `b282a05c14c54c8063f31f38b2605bbd8b9206b6`.
The receipt confirms `cleanup_verified=true` and `settings_mutated=false`.
This includes the actual diagnostic-reader geometry contract and is not product
interaction evidence. The original receipt hash and full fixed receipt are in
`docs/features/automation/hosted-source-query-b5468208.json`.

Two independent private pixel reviews inspected both authenticated Settings
captures from run `37094061673`, source `b546820867f01602807775275a6ef3e1f6cce793`,
using reader `a115faf0861e38fa0be8da646d87195672bdad3d`. The before-selector image
shows 100% selected and 1920x1080 resolution. The expanded image shows a complete,
uncut two-row popup with only 100% and 125%, no visible scrollbar, and no partial
next row. The observed popup reports no scrolling. The current observed page
cannot supply 150% or 200%; this does not establish universal platform support
limits or prove why those options are absent. Both images are 816x641 and each
has 16 unavailable offscreen-control rectangles, never invented coordinates.

Both originals visibly contain an account identity and remain private;
publication is not authorized. No canonical private vocabulary payload was
uploaded. These are Settings diagnostics, not installed product pixels, minimum
resize proof, or a completed language/theme/scale matrix. Product verification,
main integration and deletion remain incomplete. No physical printer action was
performed. Historical sections below retain their earlier observation states;
this section supersedes their pending lifecycle and expanded-image review status.

The non-draft release `md3-v190` targets tag/source
`35d1074faea221fa4f289f1db1e0ee428a90d701`, with all five assets uploaded.
`Setup.exe` is 770881024 bytes, SHA-256
`22cc03323daf30af64d5d426d5494bf53fe928c3d7c28a9e0367d3bd7c6575c3`.
The three installed runs above failed at shared startup before interaction.
Dispatch used `b282a05c1`,
but the workflow explicitly checks out the expected verifier source `35d1074fa`.
This package does not contain the minimum-resize scope, which awaits a newer
matching package. Uploaded release assets are not installed verification success.

Next: retain the private originals and exact bindings, investigate only a reviewed
bounded route for the absent scale options, and run installed product verification
only against a matching source/package identity on hosted Windows runners. Do not
infer product success or cleanup eligibility from the eleven-case result.


## Active interface extension, 2026-10-02

Combined build `37085334409` failed on an incomplete `wxGLCanvas` type in
`AutomationBridge.cpp`. The one-line defining-header repair is independently
reviewed and preserved in `f8de85ce237b127adb7bc6d033696e6afbf6adbf`; build
`37088514258` is the new compilation candidate. No matching package exists yet.
Lifecycle-only run `37088232776` passed six of six cases in 11340 ms, including
exact named-Job membership and five rejected access rights, without Settings input.
Repaired standalone run `37088755758` passed 125% selection, measured 120 DPI,
restoration to 100%/96 DPI and complete worker termination. The overall run failed:
150% and 200% expanded the selector but found no matching options. Only 100% and
125% were observed. Both failed jobs restored the original scale. Read-only capability run `37089435143` passed: one active 1024x768 display,
13 supported modes up to 1920x1080, and verified worker termination.
Supported mode is not proof that higher scale options are available.
This does not establish target application DPI or visible behavior.

Candidate `d804d3f8b7babc7fe040654b218d82642eacd1e3` is preserved on
`feature/ui-integration`; remote `main` still points to
`ce883543177ef7df46fa5b798dcc5c7f3d2f8020`. Build `37088918536` includes the
optional product-under-scale adapter and fixed Settings launch. Installation and
bootstrap precede mutation; named-Job membership, native teardown and restoration
must all pass. Product execution awaits a matching package. No local product or
helper execution is authorized.

Discovery run `37085955337` produced 84 encrypted Settings controls, privately
reviewed with the existing automation recipient. The exact scale selector was
identified; discovery did not change display settings. Earlier encrypted discovery
`37085765463` remains unreviewed because its original recipient's private key is
unavailable here. No key was replaced.
The minimum-viewport driver measures the native frame constraint and binds its
receipt to the following normal capture without exceeding the 32-file encrypted
manifest. Interactive minimum tracking remains unverified.

Hosted run `37085341046` passed both jobs at `6bc6656efc001fdf27d2ea22e7a64824bd80a1c5`.
Native results: 16 language cases/199 assertions, three personal-vocabulary
cases/45 assertions, four archive cases/103 assertions, zero failures/errors.
Sequential and concurrent vocabulary persistence phases and the native display
source contract also passed. See `docs/features/design-system/hosted-native-services-6bc6656e.json`.
Installed MCP run `37084928659` verified Squirrel installation but failed before
MCP interaction because its fixture path was not normalized before selecting
the checkout root. The fixture repair and seven cancellation-observation regressions passed hosted verification; installed execution awaits the new package.

Resume evidence: MCP run `37054493889` completed successfully and published
`md3-v187` for `ce61d22e390e4bf69938730434f1e494fa34f7a9`.
Installed MCP verification `37084928659` failed at fixture lookup as recorded above.
Combined candidate `4436c7f91edd4a09fc491018035adfd6235c2f68` passed 46 canvas
checks, 68 preview checks, 55 source tests and eight slice lifecycle contracts
in run `37056354867`. That run failed overall because the focused native targets
did not match the static wxWidgets assertion configuration. Full build
`37056348902` separately failed on an ambiguous `ImGuiWrapper::begin` call in
`NotificationManager.cpp:3121`. Both source repairs are integrated on feature/ui-integration. Focused native linking passed; the later full-build failure and new repair are recorded above. These are compile
and link failures, not installed-interface verdicts.

The user extended this task to native transitions and practical asynchronous
work, complete Material Design 3 context menus and search/regex builders,
clipped or hidden text, unexpected slicing cancellation, adjacent Slice and Print
and Slice and Send actions, and local personal-vocabulary JSON controls.
The combined candidate on `feature/ui-integration` contains shared controls,
canvas menus, slicing actions and personal vocabulary. It is incomplete and not
runtime verified. Independent source review accepted the native getter and
concurrent-cache repairs in `26526edc1f43996d7b467962b63ee0471742ab1f`.
The generated language-catalog dependency is corrected in
`29fdc865c5e554cb76ad9ca7a544d6911f7e5e21`. Isolated Astra lanes continue preview
layout review and hosted UI interaction automation. Personal vocabulary must remain local,
validate a bounded versioned schema, restore original wording when cleared,
and never enter logs or exports.

Managed verification for MCP source `ce61d22e390e4bf69938730434f1e494fa34f7a9`
passed 27 checks with zero failures or skips at `2026-10-02T19:31:19Z` in
[run 37054493889](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/37054493889).
Native compilation and release publication passed for that MCP-only revision;
installed MCP interaction remains unverified after the fixture-path failure.
All product execution continues exclusively on hosted Windows runners.

Focused run `37055936191` at `cb5981a5977f56a10174f72bad7945100004a355`
passed 46 canvas checks, 49 source tests, eight slice lifecycle contracts and
five print-workflow cases with 28 assertions. Its native-service job failed:
new Cantonese entries lacked required reviewed-category metadata and an
unqualified `apply` call in PersonalVocabulary.cpp selected `std::apply`.
Both repairs are independently reviewed in c68cf438413b99633eb376ad89c2d4688dc95d20.
They await a new hosted run. The prior run is failed overall; no native-service or
installed-interface success is claimed.

## MCP automation implementation, 2026-10-02

Task: [issue #53](https://github.com/Ding-Ding-Projects/BambuStudio/issues/53), with
[rolling progress #54](https://github.com/Ding-Ding-Projects/BambuStudio/discussions/54).
Implementation is on `feature/mcp-integration`. It is not yet integrated into
`main`. Verification below records exact source identities rather than treating
the branch's moving tip as tested.

The native bridge is opt-in and exposes current-user named-pipe project, model,
preset, settings, slicing, export, printer and job operations. A self-contained
companion under `automation/` provides 20 typed MCP tools through stdio and
authenticated Streamable HTTP, plus the same JSON CLI service. Native slicing
uses generation, plate and revision identities. Printer starts use the native
task manager with a durable intent journal and an immutable staging-file lease.
Current print-start support is restricted to a verified single nozzle and one
external-spool filament; AMS and dual-nozzle mappings fail explicitly.

Builds, tests, packaging, installation and application execution for this task
run only on GitHub-hosted Windows runners. No local product execution occurred.
The first focused run, `37038981051`, failed compilation on nullable HTTP Host
handling. The next run, `37040259653`, compiled and passed 22 cases but exposed
an incorrect child-process startup path in both transport checks. Both defects
are repaired. At `65dc4577fb29f2d00fd525a1de11e370784c5b3e`, the managed job in
[`37045639569`](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/37045639569)
passed all 24 checks: 22 in `BoundaryTests.cs` and 2 in `TransportTests.cs`.
Self-contained publication and documentation parsing also passed. Native compilation,
payload checks, Squirrel creation, and package-contract validation passed in job
`110966508477`. At the one-hour observation boundary, release job `110986759894`
was still validating release assets and metadata (last observation 2026-10-02T19:10:35Z).
The preceding candidate passed native
compilation and Squirrel packaging, but reached its one-hour observation limit
with release validation still running. The two superseded native runs were
canceled because their older release dependency did not include the red MCP
verdict; current release publication requires both native and managed jobs.

A dedicated automation recipient and strict schema-v2 evidence reader preserve
historical GUI recipients. Only the public PEM is tracked. Protected review
material remains local. Administrative cryptographic initialization is distinct
from product execution; no application or product test ran locally.

Additional source changes implement explicit native plate selection, binary STL
export, and a completed native slice reference for printer submission. The
companion adds concurrent-client and actual MCP cancellation coverage. The
hosted driver now checks the nested native capability inventory and includes
unsaved-work protection, STL validation, running headless cancellation and
native exit/recovery. These additions are not covered by the earlier 24-case
verdict and require new hosted verification.

The current user also requested application-wide transitions, practical
asynchronous execution, a defect hunt, and a green final default-branch run.
That additional UI work is isolated on `feature/ui-motion-responsiveness`.

Remaining work: terminal hosted release result; packaged runtime verification
against the exact released SHA; hosted evidence parser and strict-reader use;
genuine capture review; documentation completion; default-branch
integration and remote proof. No physical printer operation has been verified.
The earlier one-hour observation window ended without canceling the hosted run.
The subsequent continuation revalidated the live run and started a new bounded
observation window ending at 20:19:37 UTC. No pending release is treated as
successful. All task work remains retained and no cleanup
has run. The wiki is published at `f0dc140038ae19d0487f74a4b4ba0a64b265485b`.
See [automation documentation](docs/features/automation/mcp-and-cli.md) for the
transport, security, setup and operation contract.

## Earlier handoff, retained as historical context

The following record predates this MCP task. Its timestamps, releases and
verification claims describe that earlier work and are not current MCP evidence.

## Current state

At 2026-09-28 08:40 UTC, `main` is at `e4fc4be11c0e87a9600f1257b92e4bc6c64acac7`, confirmed with
`git ls-remote`. The production build is green: Build BambuStudio passed in
[run 36383765054](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36383765054) at
`fda9ba2840c35f3aef500ab0810db9463fe0c0bf`, and the same run published
[`md3-v135`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v135) with an unsigned
Squirrel.Windows `Setup.exe` (708,598,272 bytes), the full `.nupkg`, `RELEASES` and `Setup.exe.sha256`.
The `C1041` PDB failure was removed by `6bb896464` (no `/Zi` when `SLIC3R_MSVC_PDB` is off) and the
`CBaseException` link failure by `ee8ab3eb1`. The startup exit `0x80070057`, both file-opening routes and the
DPI matrix have not been re-checked against `md3-v135`; an isolated install of that package is not yet
verified.

A direct launch of the `md3-v143` payload exits -1 after 0.2 s: `BambuStudio.dll` fails to load
(`LoadLibrary` error 126, recorded in `%TEMP%\bbs-launcher-trace.log`) because the Ninja build skipped the
dependency DLL copy, so the payload held `BambuStudio.dll` alone. With the OpenCascade, FFmpeg, GMP and MPFR
DLLs added beside it, the same payload starts on a hidden desktop. The build now copies them for Ninja too,
ships the Visual C++ runtime beside the app, and packaging refuses a payload that misses a DLL
(`docs/features/releases/windows-release-supply-chain.md`, "Payload DLLs"). Whether the installed
`0x80070057` exit shares this cause is re-checked on the first release built from that change.

The integrated source includes the fresh reapplication on official Bambu Studio `v02.08.04.57` source
`f977235e6d736c4c0b650520ac5a5b72cbfe9244`, plus bounded native model observation (`257c700e3`) and exact
3MF model-state verification (`68d1be871`). The pinned source for the earlier fork features is
`c5df6199e1a83b1c94be12e999c0b322fded8730`; that is a source input, not the new package's verification
identity.

## Language modes and Material Design 3 (issues #43 and #45)

Scope: every element on the Material Design 3 kit, and every element in English, Hong Kong Cantonese and
bilingual mode. Every change is pushed straight to `main`; the task branch `claude/lang-gui-elements-9cc0be` is
kept equal to `main` and exists only as the checkout of the session that started the work. The README's
"New features in this line" table lists every feature this work added (automatic updates, the moving
release feed, the splash release date, bilingual coverage, the Cantonese catalog and content,
Cantonese line breaking, the clipping fixes and the verification tools) with its status and what is
still to verify.

- Landed and compiled (release `md3-v135`): kit conversion (36 of 36 contracts, `de1f25259`); complete
  Cantonese catalogue with a drafted-entry audit (`db39e3bb1`, `50e82299f`); about 200 literals routed through
  the translation layer (`e3686f59c`); the bilingual registry and fit-aware decorator (`97133f71f`,
  `9b6baf096`); local web language routing (`08ae598e4`); Cantonese docs and changelog with a matching command
  palette and changelog viewer (`e604fefc9`, `fda9ba284`).
- Checks: `scripts/i18n/Test-LanguageModes.ps1` (catalogues, audit, web keys, docs and changelog) and
  `scripts/ci/Test-InkTerminology.ps1` run locally before a push; the workflow builds and publishes only
  (`e4fc4be11`). `language_mode_tests` is not built by the workflow.
- The in-app changelog covers releases up to `md3-v154` (160 releases, 1,307 entries) with Cantonese text for
  every commit it lists; `check_translated_content.py` reports 0 problems.
- Also landed and compiled: bilingual self-drawn widgets (`adcf23a2f`), the bilingual 3D canvas with a Traditional
  Chinese CJK font (`7bacc40ce`, release `md3-v138`), the last literals (`a479a3020`), the web surfaces
  (`68f42a887`) and the extracted messages (`15a864edd`, catalogue 7,644 entries). The layout probe's
  `language-audit` command (`adbd538e9`) lists native labels still English-only in bilingual mode. Release
  `md3-v139` (target `15a864edd`) is the first package that carries every one of these lanes.
- On `main`, compile pending when written: message dialog actions keep the full width of their labels
  (`9615c9418`, clipping inventory CJ-014, fixed-unverified), and the splash screen says when the running
  version was released, in all three modes (`docs/features/windows/splash-release-date.md`, contract test
  `ui-md3/tests/splash-release-date.test.mjs`). Cantonese docs that rendered "release" and "splash" literally
  now use 發佈 and 啟動畫面.
- On `main`, compile pending when written (2026-09-29): installed copies update themselves through Squirrel
  (issue #46; `44e3940d7`, then `b2370c9a7` so a failed update falls back to the download dialog on every
  check); the layout probe compares only child windows with their parent's client area (`f2110b6cc`); a field
  that draws a unit after its number keeps room for the number (`a849963bf`, CJ-019); section headers and list
  and table column titles show both languages in bilingual mode (`87ec5c44c`); Keyboard Shortcuts labels sit on the dialog
  surface (`466c24da9`). The sweep of the remaining dialogs on `md3-v143` (Temperature, Flow rate, Pressure
  advance, Retraction test, the three Export items, Setup Wizard, the gear menu, AI ink scanner) found CJ-019
  and otherwise only probe false positives in English and Cantonese; the Export items and the gear menu open
  popups that the capture route paints black, so they have probe data and no image. Correction: the bilingual
  pass had no probe data at all (its dump path was 272 characters, past the 260 limit) and the driver counted
  the missing dumps as zero findings; the driver now dumps through a short folder and reports a missing dump.
- The update feed was stuck: a main build became the latest release only if `main` had not moved while
  it built, so every build after `md3-v143` was published as superseded. From `904ccc37a` a main build
  becomes latest when its commit is newer than the latest release's. The ready notice is now a banner
  that stays until the user acts, with Restart to install update, Release notes and a notice that
  updates are not code-signed, and an installed copy re-checks every six hours (issue #46). Placeholder
  hints are bilingual too (`f0fb0c297`). Notification links are bilingual when the pair fits a line of the
  notification (on `main` after this note; see ROADMAP).
- Verified from released packages with nothing added (2026-09-29): `md3-v148` (`3a935ed9f`) starts and
  every import of its 40 files resolves; CJ-014 (`md3-v148`) and CJ-015, CJ-017, CJ-018 (`md3-v150`,
  `74641b8c0`) have before and after captures. The `md3-v150` captures also showed two regressions of this
  task's own: every kit button English only in bilingual mode (from `efaa98db2`, which pinned any control
  with a minimum width) and CJ-016 still cut (`d27eadfdb` counted on the dialog growing); both are fixed in
  `00b14ca67`, and CJ-019's fix was corrected in `f3aab6af1` (a centred field drew its unit under the entry).
  The bilingual sweep's missing-dump reporting (`e5a7e12ad`) and the probe's visibility rules (`2906c2820`)
  were fixed on the way; the earlier bilingual sweep had no probe data (correction on Discussion #44).
- `md3-v151` (`ca2b6e101`, 2026-09-29) is the first release published as latest by the newer-than-latest
  rule. Its package matches `RELEASES` (SHA-1 `6c6031131b79e06836825c9d4442f18fda5d7239`), every import of
  its 40 files resolves, and its Preferences probe dumps list the "Update automatically" row in all three
  modes, so the automatic updater ships in it. Its bilingual Preferences showed a new defect, CJ-021: every
  page grew a sideways scrollbar and the controls at the end of each row moved out of sight. The decorator
  let a label count on the dialog growing inside a page that scrolls, paired the labels Preferences wraps to
  320 DIP on one unwrapped line, and counted a stretching label's spare room twice. Fixed in `2e80091ef`,
  which also sends back the paired labels of a page that still needs more width than it shows
  (fixed-unverified until a release carries it). Preferences searched for "Update automatically"
  shows the new row, switched on, in all three modes (`scripts/md3/capture-preferences-search.py`,
  since the row is below the fold and the hidden desktop cannot scroll). The Cantonese capture showed
  a wrapped description starting its second line with "。": the label wrapper counted only characters
  above U+4E00 as CJK. `c7309b889` makes it follow the CJK punctuation rules and never split an emoji.
  The `md3-v151` Cantonese probe dumps also showed CJ-022: a catalog answers the empty message with its
  header, and the Cantonese fallback to the English catalog did not refuse an empty string, so every
  settings field without a unit carried "Project-Id-Version: ..." as its unit (two spin fields drew their
  number 0 px wide) and every `_L("")` in the source showed the header, such as the description of
  Preferences > User "Auto-fill previously logged-in accounts.". `c591f1b39` skips an empty message in
  every direct catalog lookup (contract test `ui-md3/tests/empty-message-lookup.test.mjs`, and a case in
  the hand-built `language_mode_tests`).
- The same `md3-v151` Prepare captures showed CJ-023 and CJ-024: the section strip (Ink / Process /
  Objects) docks left of the sidebar body at 128 DIP inside the same pane, and no pane width counted
  it, so the full process-settings tree got 334 of its roughly 417 px and every value field ran past
  the edge; the Process title kept a 56 DIP minimum and read "打印設…" in Cantonese. `11cf45423`
  adds the strip to every pane width and lets the title be as wide as its text.
- `md3-v153` (`1757d880f`, 2026-09-29) is verified from its package (SHA-1
  `3a97afd5d4e083e92a40c72d2c62310e66dcd8c2`, imports resolve): the splash reads its release date in all
  three modes, captured through the splash's own bitmap hook, and CJ-020 is verified. A first Smart
  home capture raced the repaint of an auto-wrapping label and showed its paragraph English only; a
  second run showed both languages (noted in the screenshots README).
- `md3-v154` (`00b14ca67`, 2026-09-29) is verified from its package (SHA-1
  `8ac42b12ec13fd2e814690414882e9926cdd0a3f`, imports resolve): CJ-016 and CJ-019 are verified, and kit
  buttons read "OK · 確定" and "Close · 關閉" again in bilingual mode. The same sweep found two things
  on Temperature calibration, both fixed in `32a36b134`: its units read "Â°C", because twelve narrow
  literals with a degree sign, "mm³" or a separator went into wxString through the Windows code page
  (`ui-md3/tests/wx-narrow-literals.test.mjs` now scans for them), and its bilingual section header
  read "SETTINGS · 設", because the header measured itself with GDI and one whole-string extent but
  paints with GDI+ glyph by glyph (CJ-025).
- `md3-v155` (`c7309b889`, 2026-09-29, package SHA-1 `00332a4f71ff225d1efc073bb3fb2b9243778bc1`, matching
  its `RELEASES`) did not verify CJ-021: bilingual Preferences > General still scrolls sideways, its rows
  681 px wide in a 560 px page. The fit rules of `2e80091ef` never ran on the funny-level and emoji rows,
  whose helpers built their own "English · 廣東話" line; `dd95aace8` hands those pairs to the bilingual
  registry (`ui-md3/tests/preferences-funny-rows-bilingual.test.mjs`). The same commit fixes the layout
  probe's row judge, which counted every sizer border twice, so every `oversubscribed` figure taken before
  it is inflated (`ui-md3/tests/layout-probe-row-judge.test.mjs`); the bottom button row it flagged in
  bilingual Preferences fits exactly (783 of 783 px). The same captures showed CJ-026: on every
  Preferences page opened after the first (User, 3D, Other), each stacked description's Cantonese line
  is drawn under the next row's title, because a page keeps its size when its dialog lays out and its
  own sizer never ran; `a07353987` lays out the page around every label the decorator changes. Seen
  once, to re-check on the next release: the bilingual Other capture shows the search field without its
  hint, while the other four pages show "Search settings · 搜尋設定".
- `md3-v156` (published 08:14 UTC, not latest) targets `2e80091ef`, an ancestor of `md3-v155`'s target,
  and carries the same Squirrel package version, `2.8.4155`, with different bytes. The packaging step
  took the number as "highest md3 release plus one" long before the release job assigns the tag, so
  builds queued behind one another share it, and Squirrel installs nothing when the feed's version
  equals the installed one: the later of two such latest releases would never arrive by itself.
  Hosted builds now take the number from the workflow run number, which only grows in push order
  (`.github/workflows/build_bambu.yml`, contract in `ui-md3/tests/md3-conversion-contracts.test.mjs`);
  the one-click local build keeps its own rule. Builds that were already queued still packaged under
  the old rule.
- `md3-v157` (`11cf45423`, 2026-09-29, latest, package `2.8.4156`, SHA-1
  `1d14417aa7037d47d7b7e5c1b2de75172dde4dab` matching its `RELEASES`, every import resolves, splash painted
  in all three modes) verifies CJ-022, CJ-023 and CJ-024 and the Cantonese line break before "。". The
  Cantonese Prepare dump shows the "10" and "1" spin boxes 89 px wide (0 px on `md3-v151`) and no label
  carrying the catalog header (8 on `md3-v151`). The bilingual "Update automatically" description shows
  its Cantonese below the English, and the bilingual Other page shows its search hint, so the empty hint
  of one `md3-v155` capture did not reproduce. CJ-026 is still visible on `md3-v157`; its fix came later.
- `md3-v158` (`32a36b134`, package `2.8.4158`, SHA-1 `8613eadca952103e32a2cb2bfbd348b02b18113e` matching
  its `RELEASES`, every import resolves, splash painted in all three modes) verifies CJ-025 and the unit
  fix: Temperature calibration reads "SETTINGS · 設定" and "°C", Max flowrate "mm³/s", and What's new
  separates its dates with " · ". The same sweep found CJ-027, the What's new date hint cut in all three
  modes; the probe does not measure placeholder hints, so the sweep reported no finding. `1af648025`
  sizes each date field to its hint and lets the date row wrap.
- `md3-v159` (`d8fe5047a`, published 09:50 UTC as latest) carries package `2.8.4158`, the same version as
  `md3-v158` before it: an installed `md3-v158` does not take `md3-v159` by itself. Both were packaged
  under the old "highest release plus one" rule; `363181692` (run #607 on) numbers packages by run.
  Its package verifies (SHA-1 `83b29ae59437103fc7599578eb048838055aad01`, imports resolve), and its What's
  new lists 160 versions and 1307 changes, newest v154, every entry in Cantonese in Cantonese mode.
- `md3-v160` (`dd95aace8`, published 10:20 UTC as latest, package `2.8.4159`, SHA-1
  `57a99f72f9cb99efd1ff7e299be5c3b581838678` matching its `RELEASES`, every import resolves, splash painted in all
  three modes) verifies CJ-021: bilingual Preferences > General has no sideways scrollbar and its widest row
  ends at 556 px in the 560 px page. The provenance line under each Funny level slider still shows English
  with its Cantonese in the tooltip; `4d5bfc93f` wraps it. CJ-026 is still visible here; its fix came later.
- `md3-v161` (`a0e408559`, published 10:51 UTC as latest, package `2.8.4608`, SHA-1
  `a2c80a7ef125f3167baa06e891f124832e2f8f58` matching its `RELEASES`, every import resolves, splash painted in all
  three modes) is the first run-numbered package: `2.8.4608` after `md3-v160`'s `2.8.4159`, so installed
  copies move forward again. It verifies CJ-026 (stacked descriptions no longer drawn under the next row on the
  bilingual 3D and Other pages) and keeps "What does this change? · 呢個會改變啲乜？" paired. It also carries the
  upstream `v02.08.04.61` merge, which starts and draws every captured page in all three modes.
- `md3-v162` (`9b1337ccc`, published 11:26 UTC as latest, package `2.8.4611`, SHA-1
  `b62ab87ee23cb36518731316e8a560d2ced0a3df` matching its `RELEASES`, every import resolves, splash painted in all
  three modes) carries every fix of this line up to `9b1337ccc`. It verifies CJ-027 (What's new shows its whole
  date hint; the chips take a line of their own), the Funny level lines stacked in bilingual mode ("Not stored
  yet; ..." over "未儲存；..."), hint measurement in the layout dumps (354 hints in the bilingual sweep, none cut),
  and rising package versions (`2.8.4159`, `2.8.4608`, `2.8.4611` for three latest releases in a row). Language
  audit: Prepare 8 labels paired, 9 with the Cantonese in the tooltip, 0 English-only; Preferences > General 58
  paired, 15 in the tooltip, 0 English-only. Full dialog sweep: bilingual 20 dialogs, no finding; English 20 and
  Cantonese 19 dialogs, the same two with findings: Model Creator (CJ-028, its form outgrew the fixed 720 x 780
  dialog; fixed in `13dd18236` by a scrolling form) and Smart home's Close button (CJ-029, 59 px against a 70 px
  minimum; open, the moment its minimum grows is not established). The sweep harness did not open Show Tip of the
  Day in English and Cantonese, nor About in Cantonese.
- CJ-029 cause found in the source (2026-09-29): a kit Button that reaches its first paint unstyled adopts the
  Outlined style there (18 DIP padding each side instead of the 10 px it was measured with, medium label font), so
  its minimum grows after the parent's sizer has placed it, and nothing laid the Smart home footer out again outside
  bilingual mode. `e5faf503d` makes the first paint queue one layout of the parent when the style changed the minimum
  (`ui-md3/tests/button-first-paint-layout.test.mjs`). Waiting for a release to verify Smart home in English and
  Cantonese.
- `md3-v165` verified (2026-09-29): target `e5faf503d`, package `2.8.4614`, SHA-1 `bb7984ac...`, every import resolved;
  splash, pages and searches in three modes; a full sweep of 20 dialogs and the six top menus in each mode with no
  finding; the language audit found no English-only label on Prepare or Preferences > General. CJ-029 verified (Close
  70 px in English, 64 px in Cantonese). CJ-028 verified for the form and key row; its four footer buttons still capture
  as blank boxes at full size, now CJ-030 (open, cause not found; the same boxes are in the `md3-v162` captures).
  Evidence: `docs/screenshots/md3-everything/*--md3-v165.png` and the key-row pair, cropped to leave out folder paths.
- Canvas capture (2026-09-29): on the real graphics driver PrintWindow gets a blank 3D canvas, so no capture of an
  unmodified release package had shown a gizmo panel, a notification or the Daily Tips panel (the earlier canvas
  captures staged Mesa's software OpenGL beside a local build). `a40082726` adds the probe command
  `canvas-png <path>`: the canvas reads its frame back after the ImGui pass and before the buffer swap and writes the
  PNG through a `.part` file. `scripts/md3/sweep-dialogs.py` now sweeps Show Tip of the Day as a `canvas:` entry (it
  opens no window) and finds About in Cantonese mode by the fixed words of "&About %s"; tried on `md3-v162`, the
  Cantonese About opens with no finding. Tests: `canvas-frame-capture.test.mjs`, `sweep-dialogs-menus.test.mjs`.
- In-app changelog (2026-09-29): exported up to `md3-v164` (170 releases, 1,355 entries); the 43 new commits were
  drafted in Cantonese in a batch and reviewed line by line, 32 of them rewritten for sense or Hong Kong usage.
- Context menus (2026-09-29): every context menu is the Material one. `MD3::EnableTextContextMenus` (an event filter
  installed by `GUI_App` at startup) answers every text entry's menu request with Undo, Cut, Copy, Paste, Delete and
  Select all, never Cut or Copy for a masked field; the kit fields let the right-click through; the copyable device
  labels use `MD3::PopupMenu`; the wiping dialog's web page has no browser menu; What's new's year field is the kit
  `SpinInput`. `scripts/md3/check-context-menus.py` found the system menu on `md3-v162` (keyboard request on the Smart
  home and Preferences fields, nothing on a right-click) and fails on it. It also showed that the dialog sweep's gear
  entry had measured a 160 x 243 popup instead of Preferences on every release so far; the sweep now waits for the
  dialog, and captures the six caption bar menus as `menu:` entries. Tests: `context-menus.test.mjs`,
  `check-context-menus.test.mjs`.
- Last native-looking fields (2026-09-29): the appearance editor's three decimal fields are `AppearanceDecimalField`
  (the kit `TextInput` with two kit chevron steppers, same ranges and steps; the steppers are named with the new
  catalogue strings Increase and Decrease, Cantonese 增加 and 減少); the colour picker's HEX and any-format fields sit
  in the kit `TextInput`; the object list's rename editor is a Material filled field. `md3-conversion-contracts`
  refuses `wxSpinCtrl` and `wxSpinCtrlDouble`. Tests: `appearance-decimal-field.test.mjs`, `kit-text-fields.test.mjs`.
- Message boxes (2026-09-29): 22 system message boxes had come back with later features (workspace panel 15,
  appearance editor 6, ink map swap 1) although the parity register marked the sweep done. `md3_message_box()` in
  `MsgDialog.{hpp,cpp}` takes wxMessageBox's arguments and returns its values on the Material `MessageDialog`, so each
  site only changed its name; `GUI_App::show_message_box` uses it too. The five fatal-path boxes (GUI_Init twice,
  GUI_App fatal, critical and first language load) stay native. `message-boxes.test.mjs` refuses any other.
- Tooltips (2026-09-29): `style_tooltips_md3()` in `GUI_App.cpp` removes the visual style of wx's shared tooltip
  control and gives it the Material plain tooltip's colours (InverseSurface, InverseOn), margins, the kit's small font
  and Windows 11 small rounded corners, once the main window exists and after every theme change.
  `scripts/md3/check-tooltips.py` hovers a Smart home button on a hidden desktop and judges the tooltip by its colour.
- Missing include (2026-09-29): `8c1e4a5ab` made the appearance editor call `md3_message_box()` and `MessageDialog`
  with no include path to `MsgDialog.hpp` (the forced precompiled header does not include it), so
  `AppearanceEditorPopover.cpp` cannot compile in that commit or any later one before `784d86ff3`, which adds the
  include. `dialog-header-includes.test.mjs` follows every source's quoted includes along the compiler's search path
  and fails when a file that uses a Material dialog cannot reach the header.
- Stock dialogs (2026-09-29): `TextEntryDialog`, `NumberEntryDialog` and `MultiChoiceDialog` in `MsgDialog.{hpp,cpp}`
  take the stock wx arguments on the MsgDialog shell with kit fields; `BusyInfo` is a rounded SurfaceContainerHigh
  panel painted before the blocking work. They replace 11 stock calls (appearance editor, workspace panel, Plater
  copies, clone, reload and replace, the layer range settings chooser, compatible presets, the web view's developer
  prompts), and `GetSingleChoiceIndex` uses the kit `SingleChoiceDialog` everywhere. Every ink colour goes through
  `pick_filament_color()` (`wxExtensions`): the Material picker, opaque, with the app config's sixteen recently used
  colours as quick picks; the three `wxColourDialog` sites are gone. `stock-dialogs.test.mjs` refuses the stock
  dialogs; only the developer-only log window stays (compiled out of releases).
- Native controls (2026-09-29): a disabled kit Button shows its tip in `ButtonDisabledTip` (the Material plain
  tooltip) instead of `wxTipWindow`; the web panel's cloud-page notice is `MD3InfoBanner` instead of `wxInfoBar`; the
  Workspace panel uses `TextTabbar` + `wxSimplebook`, `wxDataViewListCtrl` tables, the kit `ListBox` with the new
  `EnableChecks()`, and `wxGenericCalendarCtrl` in Material colours. `TextTabbar` lost its legacy white, grey and
  brand green. `md3_style_data_view()` (`wxExtensions`) styles the Workspace tables, Config profiles, Export, Version
  history and the notification centre. `native-controls.test.mjs` refuses the native classes. Still native with a
  group box: `wxStaticBoxSizer` in 8 files, the option groups outside settings tabs, and the bed shape page chooser.
- Group boxes and standard buttons (2026-09-29): `MD3GroupBox` (`Widgets/StaticGroup.{hpp,cpp}`) is a `wxStaticBox`
  whose `PaintForeground()` draws an OutlineVariant outline and a Head_14 title, the same hook `StaticGroup` already
  overrides; it replaces every native group box (option groups outside tabs, bed shape, calibration wizard pages, Save
  preset, the unsaved changes comparison, the ink picker preview, the Plater's sliced info). `StaticGroup` takes the
  Material roles. The bed shape dialog chooses its page with the kit `ComboBox` over a `wxSimplebook`, without fixed
  white or raw red. Bed shape, System info and the full comparison use kit OK and Cancel buttons with the standard ids
  in place of `CreateButtonSizer()` / `CreateStdDialogButtonSizer()`. The never-called native preset tree in
  CreatePresetsDialog is gone. `native-controls.test.mjs` refuses all of these.
- Scrollbars (2026-09-29): `MD3ScrollBars` (`Widgets/MD3ScrollBars.{hpp,cpp}`) draws the kit scrollbar for a window
  whose native scrollbar calls are forwarded to it: `SetScrollbar`/`SetScrollPos`/`GetScroll*` record the scroll
  helper's position, page and range instead of calling Windows, `MSWGetStyle()` drops `WS_HSCROLL`/`WS_VSCROLL`, and
  `MSWWindowProc()` offers each message to `Before()`/`After()`, which reserve a 10 DIP strip per shown bar in
  `WM_NCCALCSIZE` (so the client area shrinks like it did for a native bar), paint it on `WM_NCPAINT` and `WM_PAINT`,
  claim it as `HTBORDER` in hit testing, drag the thumb with `wxEVT_SCROLLWIN_THUMBTRACK`/`THUMBRELEASE`, and page with
  `PAGEUP`/`PAGEDOWN` on a 350 ms then 50 ms timer. Showing or hiding a bar calls `SetWindowPos(SWP_FRAMECHANGED)`,
  which brings the same `WM_SIZE` a native bar brings. `MD3ScrolledWindow` replaces all 84 `wxScrolledWindow`
  constructions and subclasses (56 files), and the kit `ListBox` now creates its window from its own constructor body
  so the overrides apply from the start. The owner must be created through its own `Create()`, never through a base
  constructor, or Windows gets a scrollbar style before the override exists. The layout probe writes `scrollbars`
  (`native_v`, `native_h`, `kit_v`, `kit_h`) for every window. `scrollbars.test.mjs` and the include guard cover it;
  not yet in a release.
- Context menus verified (2026-09-29): on `md3-v169` (`087fe6f70`, package `2.8.4620`, SHA-1 `7e63bc7e…`),
  `scripts/md3/check-context-menus.py` got the Material menu for 8 of 8 requests per mode in English, Cantonese and
  bilingual (right-click and keyboard, two Smart home fields and two Preferences fields); the full sweeps found no
  layout finding in 20 dialogs per mode, and the language audit found no English-only label. Captures are in
  `docs/screenshots/md3-everything/` under the md3-v169 section.
- Table scrollbars (2026-09-29): `MD3DataViewCtrl` and `MD3DataViewListCtrl` (`Widgets/MD3DataView.{hpp,cpp}`) do
  the same forwarding for tables. ObjectList, AuxiliaryList and DiffViewCtrl derive from `MD3DataViewCtrl`, and the
  seven `wxDataViewListCtrl` tables are `MD3DataViewListCtrl`. `wxDataViewCtrl::MSWWindowProc` is private, so both
  call `wxDataViewCtrlBase::MSWWindowProc` and add the `DLGC_WANTARROWS` it added, keeping the arrow keys for the
  selection. The Objects list's ink editor leaves room for the kit bar.
- Text box scrollbars (2026-09-29): `TextAreaEditor` (`Widgets/TextArea.{hpp,cpp}`) is the multi-line editor for
  `TextArea`, the settings' G-code fields (`Field.cpp`, `Builder<TextAreaEditor>`) and the regex builder's sample and
  results. A Windows edit control sets and draws its own bar, so the editor creates it without `WS_VSCROLL`/`WS_HSCROLL`
  (a rich one also without `ES_DISABLENOSCROLL`, bit `0x2000`, which a plain edit uses for `ES_NUMBER`), lets it keep
  scrolling itself, and after every message that can move the text reads `EM_GETFIRSTVISIBLELINE`, `EM_GETLINECOUNT` and
  `EM_GETRECT` / `GetCharHeight()` and hands them to `MD3ScrollBars::SetScrollbar()`. `MD3ScrollBars::SetScrollHandler()`
  routes the strip's drag and page to `EM_LINESCROLL` / `EM_SCROLL` instead of a wx scroll event. `m_syncing` guards the
  re-entry the `EM_GET*` queries cause.
- HTML view scrollbars (2026-09-30): that entry once said no Windows scrollbar was left in the GUI sources. It was wrong:
  `wxHtmlWindow` is a `wxScrolledWindow` of its own, and nine of them in seven dialogs (the message box body when it holds
  a table or a link, System Information, About, the setup wizard, Helio's terms, the version policy notice, Send system
  information) still drew the Windows bar. `MD3HtmlWindow` (`Widgets/MD3HtmlWindow.{hpp,cpp}`) is MD3ScrolledWindow's
  arrangement for `wxHtmlWindow`; wx lays an HTML page out by forcing the bar on and then letting it hide, which reaches
  the kit strip as a range of -1 that it already shows as an empty track. `scrollbars.test.mjs` refuses a new
  `wxHtmlWindow`. Still open from the same audit: the object settings table is a `wxGrid` with Windows bars, and a few
  native combo boxes, buttons and text fields remain (tracked for the next change).
  `scripts/md3/scan-scrollbars.py <dump folders>` lists every shown window with a Windows bar in a release's
  layout-probe dumps (exit 1), or says the build predates the `scrollbars` field (exit 2).
- Closeout cleanup (2026-09-29): the linked worktree of the auto-updater lane
  (`BambuStudio-claude-auto-updater`) and its branch `claude/auto-updater` (`37b3fce78`, contained in `main`, no copy
  on the remote) were removed after an archive of the repository to the maintainer's cloud folder was written and
  read back (4,468,361,508 bytes, 151,602 entries). The other worktrees and the primary checkout's untracked
  `fonts/` folder were kept: none is proven to belong to this work.
- Upstream Bambu Studio `v02.08.04.61` (tagged 2026-09-29, seven commits on `v02.08.04.57`) is merged in
  `a0e408559` without conflicts: error dialog buttons act on mouse-up, the progress dialog no longer
  yields on Windows (upstream's fix for hangs after sending a print or loading a project from the device
  page), a macOS-only WebView change, and `version.inc` at `02.08.04.61`. The network agent version
  stays `02.08.04.57`, as upstream left it. The official baseline diagnostics still compare against the
  official `v02.08.04.57` release on purpose.
- Privacy of the capture evidence (2026-09-29): capture profiles had lived under the Windows user
  profile, so two public Config profiles captures (`md3-v143`, `md3-v150`, added in `e92b7fa2d`) showed
  the account name in the data folder, and twelve layout dumps from 2026-09-06/07 recorded it in the
  download folder field. The captures were taken again in the operating system public-profile directory, the
  dumps' folder value is redacted, `prepare-capture-datadirs.py` refuses a root inside the profile,
  and `ui-md3/tests/evidence-privacy.test.mjs` guards the text evidence. The old files remain in the
  repository history; removing them there needs a history rewrite and a force push, which has not
  been done and needs the owner's decision.
- Release jobs share one concurrency group, and GitHub keeps one running and one waiting: a newer build
  that finishes while one waits cancels the waiting release job. The `b5cde7521` build passed but its
  release was cancelled that way on 2026-09-29, so not every push gets a release when pushes come fast.
- Not verified: behaviour in a running application in any of the three modes (no captures from a released build
  yet), and human review of the agent-drafted Cantonese.

## Dependency security alerts (issue #47, 2026-09-29)

Scope: the 17 open Dependabot alerts (9 high, 8 moderate) that every push reported. The full record,
including how to triage the next alert, is
[`docs/features/releases/dependency-security-alerts.md`](docs/features/releases/dependency-security-alerts.md);
the tracking issue is [#47](https://github.com/Ding-Ding-Projects/BambuStudio/issues/47).

- None of the seven flagged packages ships. The built device page bundles 36 runtime packages (React,
  Radix UI, TanStack Router, i18next, immer, zustand and their helpers); every flagged package is a build,
  lint or test tool, and no vulnerable function is called with outside input.
- Three security pins in `src/slic3r/GUI/DeviceWeb/device_page/package.json` (`pnpm.overrides`) held
  versions inside an advisory range and were raised one patch release each: `js-yaml` 4.3.2 and `nanoid`
  3.3.18 in `75fc64c69`, then `undici` 7.29.1 in `9eb6ee5d2`. `pnpm-lock.yaml` was regenerated with pnpm
  10.12.1 `--lockfile-only`; only those packages changed.
- All 17 alerts are dismissed: 13 as `not_used` (the unused npm `package-lock.json`, vitest's unused plugin
  path, the manually run `tests/web-e2e` harness) and 4 as `inaccurate` (#2, #19, #10, #17: the lockfile on
  `main` no longer holds the flagged version).
- Verified locally with the Node 22.22.2 and pnpm 10.12.1 from `../node-cache`: the frozen install passed and
  all 16 files of `dist/` (4,079,543 bytes) were byte-identical before any pin moved, after `75fc64c69` and
  after the `undici` pin; `pnpm run test:a11y` passed 7 of 7; four of the five dependency-free tests passed.
  The C++ app was not built locally.
- Verified on the hosted runner and in the shipped package: the `device_page_build` step of runs
  [36611172274](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36611172274) (`75fc64c69`,
  build passed, its release job was cancelled while waiting behind a newer one) and
  [36614198573](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36614198573) (`46792f02a`)
  logged "Lockfile is up to date" and built the page. The second run then failed in
  `AppearanceEditorPopover.cpp` (`C2065 MessageDialog`, `C3861 md3_message_box`), a file this work never
  touched: the errors came from `8c1e4a5ab` and `784d86ff3` repaired them. Releases
  [`md3-v170`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v170) (`784d86ff3`) and
  [`md3-v171`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v171) (`85a1d9e86`) carry
  all three pins (`md3-v169` from `087fe6f70` has the first two), and the CycloneDX inventory of
  `md3-v171` lists all 16 device page files with the same SHA-256 values as the local build from before
  any pin moved.
- Found on the way:
  - The repository's dependency graph reported "disabled", so Dependabot never rescanned pushes and
    fixed alerts never closed by themselves. With the maintainer's approval it was switched back on at
    22:03 UTC through `gh api -X PUT repos/Ding-Ding-Projects/BambuStudio/vulnerability-alerts` (alerts
    and the graph only; the organization's "GitHub recommended" configuration was not attached because
    it would add CodeQL runs). Its snapshot still dated from 2026-08-11 afterwards, so every September
    alert had been matched against August lockfiles; the next push that changes the device page
    manifests should refresh it.
  - With the graph back on, three advisories published that afternoon raised #25 (auto-dismissed), #26
    and #27 on `undici` 8.9.0 in the unused npm lockfile; #26 and #27 are dismissed as `not_used`. The
    pnpm pin already holds 7.29.1, the first fixed 7.x release for both.
  - An auto-triage rule dismisses low-impact alerts on development-scope packages within a second
    (#4, #5, #8, #9, #22, #23, #24, #25); check those against the lockfiles too, which is how the
    `undici` pin was found.
  - `tests/buildSpoolFromTray.test.ts` failed with `ERR_MODULE_NOT_FOUND` from `68f42a887` until
    `0a0bb64c1` (an extensionless import in `src/features/filament-manager/constants.ts`), independently
    of this work; all five DeviceWeb tests pass since `0a0bb64c1`.
  - A local pnpm check in a path deeper than about 180 characters fails on Windows (`ENAMETOOLONG` in the
    patched `minimatch` step, then `ERR_PACKAGE_IMPORT_NOT_DEFINED` from `vite`); run it inside the
    repository's own `device_page` folder, as the build does.
- Open: the graph's refresh of the device page manifests (next manifest-changing push), whether to
  remove the unused npm `package-lock.json` (it keeps raising alerts now that the graph is on), and
  vitest 4.x (the only way to clear GHSA-82fw-gwwq-j7x9 at the source).

## Faster hosted Windows builds (2026-09-29)

Scope: shorten the hosted Windows build. Full record:
[`docs/features/releases/windows-release-supply-chain.md`, "Build cache"](docs/features/releases/windows-release-supply-chain.md#build-cache).

- Cause, from run [36631880242](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36631880242)
  (`bb78abee1`): "Build slicer Win" took 72 minutes of the 80-minute build job. sccache cached 99 of 795
  compile requests; the other 696 use the precompiled header (`/Fp` 693, `/Yc` 3), which it cannot cache.
- Change (in source, not yet run on GitHub): the build-time stamp moved from `libslic3r_version.h` (in
  every object's includes and the precompiled header) to `libslic3r_build_time.h`, which three sources
  include. `scripts/ci/Restore-BuildCache.ps1` restores the last `main` build tree from the draft release
  `build-cache-windows` before the compile, and `scripts/ci/Save-BuildCache.ps1` saves each successful
  `main` push build there in 7-Zip parts of at most 1,500,000,000 bytes. The steps use the owner token
  `TOKEN_GITHUB`, passed down with `secrets: inherit`. Any problem means a build from scratch, never a
  failed build; `[cold build]` in a commit message forces one.
- Checked: `ui-md3/tests/build-cache.test.mjs`; a local run of both scripts against a stand-in `gh` (34
  checks, including every fallback); a Ninja file whose steps only write files (no compiler), confirming that after the 7-Zip
  round trip only changed sources and their dependents rebuild; a stand-in runner showing that the
  background save must start hidden and log for itself (started with redirected output, it held the
  step's output open for 20 seconds after the step exited); and a live round trip of every `gh
  release` command the scripts use on the (still empty) draft `build-cache-windows`, which anonymous
  visitors cannot see.
- First set saved: run [36645906111](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36645906111)
  (`84b96e720`, run number 633) built from scratch, as its own commit message asked, and its background save finished
  within the packaging steps: a 6,786,436,758 byte tree in one part of 672,688,710 bytes, plus the manifest and
  `windows-build-latest.json`, in the draft `build-cache-windows`. Its compile step took 55 min 52 s.
- First warm build: run [36739933076](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36739933076) (`eff5fe381`, run number 634). Restore step 68 s, notice
  "Build cache: restored the tree built from 84b96e720b8516895bf6b74b0429f46592b3639d (run 633); 23 files changed
  since." Compile step 3 min 4 s with 10 compile requests (795 before the cache); build job 12 min 44 s (80 min 16 s
  before). It published `md3-v176` (package `2.8.4634`) and saved its own tree as the next set, one part.
- One warm run is one measurement. A change to a widely included header still rebuilds every source that includes
  it. If a warm build ever looks stale, push with `[cold build]` and compare.

## Executable path buffer in the file association code (issue #49, 2026-09-29)

Scope: `GetModuleFileNameW` takes its buffer size in characters, but `is_associate_files`,
`GUI_App::associate_files` and `GUI_App::disassociate_files` passed `sizeof(app_path)` for a
`wchar_t app_path[MAX_PATH]` (520 bytes), so Windows could write an executable path of 260 characters or more
past the end of the buffer. The handoff record is [#49](https://github.com/Ding-Ding-Projects/BambuStudio/issues/49).

- `d49b4ea68` takes the path from `current_executable_path()` in `associate_files` and `disassociate_files`
  (the helper the automatic update code already used, which grows its buffer until the path fits) and drops
  the lookup from `is_associate_files`, which never read it. The registry values written are unchanged.
- `ui-md3/tests/module-file-name-size.test.mjs` scans every C and C++ source under `src/slic3r/GUI` (comments
  and literals blanked, arguments split by counting brackets) and fails on a `sizeof` byte count passed to
  `GetModuleFileName`, `GetModuleFileNameW`, `GetModuleFileNameEx` or `GetModuleFileNameExW`. It failed on
  `GUI_App.cpp` lines 323, 9424 and 9447 before the change (3 of 5 tests passed) and passes after it.
- Verified: `node --test` 255 of 255 at `d49b4ea68` and 304 of 304 at `9409f33ae`; Build BambuStudio passed
  in [run 36609309787](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36609309787), which
  published [`md3-v168`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v168) (target
  `d49b4ea68`, package `2.8.4617`, all five assets download). The C++ app was not built locally.
- Open: file association in a running application (associate, then disassociate `.3mf`, `.stl` and `.step`)
  was not re-checked on `md3-v168`; it rewrites the current user's file associations, so run it on a test
  machine.

## Native controls on the kit, and prompts that can be dismissed for good (2026-09-30)

- `md3-v178` was built from scratch on request (`[cold build]` in `9a0a18064`, run 36784220441) and published.
- Seven conversions of native controls that a release still showed, each reviewed for compile and behaviour before
  it was committed: five dialogs get the kit caption instead of the native title bar (sign-in, dispenser humidity,
  texture add-ink chooser, Add to Library prompt, recorded-ink notice); the save-as replace box, export progress card,
  command palette and DLL warning; the last bare single-line editors and the Height range buttons; image and swatch
  tiles as kit Buttons; the printer connection buttons and the network lookup list; the Parameter Table grid and the
  search popups with the kit scrollbar; ScalableButton as a kit Button with hover, focus and disabled states. Each
  carries its own `ui-md3/tests/lane-*.test.mjs`.
- The sync prompt ("Sync now / Later") and the new-ink prompt have "Don't show again"; the answers are kept in
  `sync_ams_info_choice` and `hide_new_filament_prompt` and cleared by Preferences, Reset all warning dialogs.
- Not compiled locally; the hosted build of this push is the first compile of all of it. ScalableButton is used
  widely, so its conversion is the one to watch in the build and in the first captures.
- Unfinished and not merged, saved as tags on the remote: `preserve/tpu-display-rename-20260930` (the display-only
  rename of the material type TPU-AMS that the owner chose) and `preserve/preview-capture-driver-20260930` (a Preview
  capture driver). Both stopped at a usage limit before their checks ran.

## Preview overlays, ink wording and installer shortcuts (2026-09-30)

- **Preview overlays (issue #51), `856d92a2c`.** Full record: [`docs/features/gcode-preview/preview-overlays.md`](docs/features/gcode-preview/preview-overlays.md).
  The legend dock reports its width and the notification column, the error banner and the slicing card stop left
  of it; the status chip starts right of the plate strip; the All Plates Stats tile paints its glyph and label
  above the wash; the view-mode combo and the time estimation card span the dock; the Ink Grouping card measures
  its content; the Objects list is created without the native header and the system frame; the four plate
  dropdowns follow the row width with the old 12 em as the minimum.
  - Checked: `ui-md3/tests/preview-overlays.test.mjs` and `native-controls.test.mjs` (8 new checks, 6 of them seen
    failing on the previous sources); `node --test` 320 of 320. Compiled by run [36747308882](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36747308882) and published as `md3-v177` (package `2.8.4635`).
  - Not checked: no capture of the Preview tab exists from a release yet. The clipping inventory rows CJ-031 to
    CJ-034 are `fixed-unverified`; CJ-035 (plate type at the default sidebar width) is open.
  - The report came from an installation built on 2026-07-30 (file version 02.08.01.55), not from a current
    release. Two of its eleven items were already fixed in current releases; one is by design (the Preview accent).
- **Ink wording, `4ef3a9394` and `3bb44bc5d`.** 94 English overrides and 19 Cantonese values;
  `scripts/i18n/check_ink_overrides.py` starts from the extracted template and `Test-InkTerminology.ps1` runs it.
  The second commit routes the text that skipped the catalogue (dispenser name tables, names a printer reports,
  undo names, web pages, the device page) through it, with short context wording where the space is narrow.
  Left on purpose: the material type TPU-AMS (stored in presets and 3MF files; the owner is asked), text the
  printer or cloud sends, dated history. The narrow-space widths are estimates from the source, not measured.
  Correction: the message of `4ef3a9394` says 93 messages reached the screen in the upstream words. They did not:
  `LanguageModeService::finish` runs `vocabulary()` over every translated string in every mode, a whole-word
  rewrite, so they already read ink, as a word swap ("a ink"). The overrides give the grammar and put the wording
  in the catalogue; the Cantonese fixes and the text that skipped the translation layer were the visible part.
  The message cannot be changed without rewriting published history, so the article records the correction.
- **Installer shortcuts, [issue #52](https://github.com/Ding-Ding-Projects/BambuStudio/issues/52).** On an installed `md3-v173` the shortcut named
  Bambu Studio MD3 started `bambu-regex-worker.exe`, and the application's own shortcut was named BambuStudio in a
  Start Menu folder "Bambu Research": no executable in the package was marked as aware of the installer, so it
  made a shortcut for every one. The launcher is now marked aware (`040904B0` block), handles the install events
  itself and makes its own shortcuts, and `Verify-HostedSquirrelInstall.ps1` reads them back after the hosted
  install ([record](docs/features/windows/app-updates.md#shortcuts-and-install-events)). In source; the next
  release run is the first real install of it.

## Plate settings stacked rows and the caption title follow (2026-10-03)

- **Stacked plate settings rows (clipping inventory CJ-036, issue #51 item 3), `6994caf6f`.** Full record:
  [`docs/features/gcode-preview/preview-overlays.md`](docs/features/gcode-preview/preview-overlays.md). An options
  group can opt its single row-wide option rows into a stacked layout (`OptionsGroup::stack_full_width_label`):
  the label takes a line of its own and the field the next line, row-wide. The Plate Settings page sets it, so
  the two longest plate names (about 21 and 26.5 em) fit the dropdown at the default 344 DIP sidebar, where the
  row beside a 14 em label left about 17 em. `OG_CustomCtrl` computes row heights before the fields exist, so a
  stacked row measures its real field in `CtrlLine::update_visibility` (after `Page::activate` built it) and on
  rescale; label, buttons and field centre in their own band, and `label_band` is zero for every other row.
  - Checked: `ui-md3/tests/plate-settings-stacked-rows.test.mjs` (7 checks, 6 seen failing on the previous
    source; removing the Tab flag line or the init fallback turns it red) and `native-controls.test.mjs`;
    `node --test ui-md3/tests/*.test.mjs` 427 of 432 on this host (the dim-sum online check needs `gh`, the
    offline render needs a Chrome sandbox).
  - Not checked: no compile on this host (Linux); the hosted build on the push is the compile check. No capture
    of the stacked rows exists; CJ-036 is `fixed-unverified`.
- **Kit caption follows the dialog title, `ad910deb2`.** Full record:
  [`docs/features/design-system/native-controls.md`](docs/features/design-system/native-controls.md#dialog-captions-follow-their-title).
  A caption adopted with no literal follows the dialog title on idle, comparing against the title it last applied;
  `MD3DialogCaption::SyncTitle` applies it in the same paint. `FeedDirectionDialog` adopts without the `Confirm`
  literal (the window title carries it until a tray is mapped) and syncs after its three `SetTitle` calls;
  `DeviceErrorDialog`, `ParamsDialog` and `ExtrusionCalibration` gain the idle follow with no change.
  - Checked: `ui-md3/tests/dialog-caption-title-sync.test.mjs` (2 checks, both seen failing before; the old
    literal turns it red), `lane-dialog-caption`, `dialog-header-includes`, `lane-message-boxes-frames`,
    `md3-conversion-contracts`.
  - Not checked: no compile here; the load dialog needs a two-extruder printer to capture.
- **Records trued up.** README clipping counts (37 rows: 25 verified, 12 fixed in source, none open), the parity
  register header (the Status column is current), ROADMAP (CJ-035/036, the TPU rename merged in `2adc83c`, the
  CJ-030 cause in `108259a2a`, the two dialog follow-ups), and the issue #24 item below.

## Branch and worktree cleanup (2026-09-29)

- `0d883d9fe` records 21 older `codex/*` branches as merged with `-s ours`: `git cherry` showed every one of their
  commits already on `main` as an identical patch, so the tree did not change (the commit carries `[skip ci]`).
- Deleted only after an ancestry check against the pushed `main`: 39 local branches, 9 remote branches and one clean
  agent worktree. A verified archive of the Git directory and every worktree was taken first.
- Kept on purpose:
  - `main` and the four branches that workflows trigger on (`codex/official-feature-reapply`,
    `codex/official-native-reapply`, `codex/hosted-startup-stack`, `codex/hosted-behavior-verifier`);
    - Update, 6 October 2026: no workflow triggers on or is gated to these four branches any more. Their
      workflows now run only by manual dispatch from `main`.
  - `codex/workspace-core`, `codex/workspace-history-repair` and `codex/print-setup-quick-swap` (local only): each
    has one commit whose content `main` may hold in a later form, so its author should review it before it is merged
    or deleted;
  - three unfinished agent checkpoints on the remote (`worktree-agent-a24267613001f90e0`,
    `worktree-agent-a28cd0c64451603b9`, `worktree-agent-a470984c061728c07`: an offline documentation browser, bulk
    actions, scheduled settings), never merged;
  - branches and worktrees still open in other sessions.
- Pushing any branch to this repository runs the Windows build and publishes a release, so preserved work that must
  not ship stays local or goes to a tag, never to a new branch.

`docs/reapplication/source-manifest.csv` gives the selected path inventory and
source/official blob IDs. `docs/reapplication/loader-adapters.md` records the
project-loading changes and focused hosted regression cases. The full old-tree
patch was not used as a completion verdict. Official macOS and Linux source
files were retained. Generated translation binaries, untracked fonts, old
captures, legacy NSIS source-repair files, and old build output were excluded.

## Verification

At `acd4c0489`, [run 36349497764](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36349497764)
completed successfully. It passed 10 contract checks and 36 driver checks,
including parsing and manifest negative cases. These checks establish the
hosted diagnostic route's stated contracts, not native application behavior.
The separate [production run 36349494073](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36349494073)
failed during CMake configuration at `CMakeLists.txt:224`, before C++
compilation. A hook-copying repair subsequently reached `main` at `73d50e270`;
no production package verdict follows from that source edit. The follow-up
[production run 36350056149](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36350056149)
passed configuration, then failed at native compilation with MSVC `C1041`
while opening the shared `mcut.pdb`. The command already included `/FS`;
the cause of the PDB access failure is not established.

[Four-case diagnostic run 36348272737](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36348272737)
recorded natural startup exit `0x80070057` in all four cases, with teardown
verified and zero screenshots. It did not establish the native crash cause or
prove that a saved 3MF loaded. No private project path or filename is part
of this public record.

[Startup trace run 36350457096](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36350457096)
at verifier `548ab63d86f88db31e348316c9520d037e250180` passed its five
focused Python checks and PowerShell parsing, but the trace failed. It used
the verified `md3-v125` package `2.8.4124` and the same installed executable
hash recorded below. CDB could not attach because the selected process was
already exiting (`NTSTATUS 0xC000010A`). No attach or breakpoint marker was
observed. Natural process exit remained `0x80070057`; owned process, holder,
debugger stop, and named-desktop teardown were verified. The owner decryptor
validated two restricted entries, a behavior report and debugger log. There
are zero images and no usable stack. Raw diagnostics remain restricted.
The encrypted bundle SHA-256 is
`a7cc5390cc3b3a5814b8f7d53eeef632a1daa81af45809a359cb20ebc971288f`.
The workflow's failed verdict is preserved; successful encryption is only
partial diagnostic transport, not application verification.

[`md3-v129`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v129)
is a non-draft release targeting earlier source `c7cb11752a65810e4b02f4124b4c4b22c8438218`
and contains package version `2.8.4128`. It does not package the fresh
official-source candidate or the newer `73d50e270` source. The native
behavior, file-opening fix, installed current
package, fresh GUI captures, and localized Features page remain unverified.

### Earlier candidate record

The earlier production [run 36346636917](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36346636917)
started for then-current `main` commit `e2c7d6ab6d55354b48504618c1486285c043d63a`
and was in progress at that earlier handoff. Run
[36345894046](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36345894046)
was in progress at that earlier observation. It later completed with a failure
in the `Build slicer Win` step; its release publication job was skipped. Run
[36345306787](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36345306787)
also remained in progress at that earlier observation. The independent
[diagnostic run 36345897684](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36345897684)
at `0ff1ffdbd` used the installed `md3-v125` executable identified by SHA-256
`f430f31a60486e27debc97cf0e41926072420dbf8683cd0503c6485510d9ef03`.
It recorded natural startup exit `0x80070057` after 20 seconds at
2026-09-27 19:54:58 UTC. Holder identity, desktop identity, and teardown were
validated; it produced no image, matching log, or matching Windows Error
Reporting record. The later four-case diagnostic supersedes that narrow
observation. The startup cause remains undetermined.

`md3-v127` targets `6a45418f` and its production run `36338478333` succeeded,
but it predates the fresh official-source candidate and was not marked latest
at the last API check. `md3-v125` remains the latest-designated release; it
targets `c5df6199e1a83b1c94be12e999c0b322fded8730`. Neither release
verifies the fresh `e2c7d6ab6` source. The source review of native model and
loader changes is not a packaged application or GUI verdict. The public
fixture is parsed as nine model objects, including `flowrate_m5`; its
verification does not infer load success from a filename.

All builds, tests, installation, and GUI checks for this pass are hosted. No
new package, feature interaction, native DPI tuple, or privacy-reviewed image
has been verified for `e2c7d6ab6`. The localized feature guide remains
unpublished. Existing hosted jobs and ownership-uncertain files must be
preserved.

## Next actions

1. Investigate the repeated `C1041` in production runs `36350056149` and
   `36350518177`, and inspect the workflow associated with the eventual
   documentation-only successor. Investigate the MSVC/sccache debug-information path;
   do not assume adding `/FS` fixes a command that already contains it.
2. Move debugger attachment earlier while preserving exact process identity
   and hidden-desktop isolation, then compare official and candidate 3MF
   opening under isolated profiles, including `loader-adapters.md` rollback cases.
3. Establish the cause of the installed startup exit from a genuine trace or
   matching report; the exit code alone does not identify the source defect.
4. Drive requested features in the exact built package, measure native DPI,
   and capture and review fresh pixels before claiming GUI verification.
5. Publish the localized feature guide and release links only for verified
   behavior, then update distribution records with the exact release source.
6. When a release carries `3a935ed9f` (payload DLLs): confirm it starts with no DLL added, capture the
   splash date in the three modes, take the after captures for CJ-014 to CJ-019, rerun the dialog
   sweep with the probe's `truncated` field, and, once a second release follows, install the older one
   and watch it update and restart (issue #46).
7. The updater's runtime check needs an isolated Windows account or machine: Squirrel installs per user
   under `%LOCALAPPDATA%\BambuStudioMD3`, and the development machine's own installed copy
   (`app-2.8.4142`, which is `md3-v143`, the release that cannot start) must not be replaced by a test.
   Installing `md3-v148` or later there by hand fixes that copy; a copy with the updater then updates
   itself from the next release, which is itself a check.

## Preservation boundary

All completed changes above reached remote `main`. Task-owned checkouts were
clean at the preservation inventory. The three older conflicted checkouts,
ownership-uncertain entries, and untracked fonts remain preserved. No local
build, test, installation, rendering, GUI drive, power action, job cancellation,
or destructive cleanup was performed. No new behavior claims or feature
guide were published. Existing workflow handles must be retained and allowed
to finish. This is an incomplete handoff, not a release-completion claim.


## Historical pre-reconstruction handoff

The following record is retained from `c5df6199e1a83b1c94be12e999c0b322fded8730`. Its dated statements describe that earlier baseline; the current reconstruction status above and its verification record take precedence. Unfinished entries are preserved, not newly adopted into the current scope.

<details>
<summary>Earlier record</summary>

# HANDOFF — read this first

> [!IMPORTANT]
> **Current task state, 2026-09-27 02:28 UTC:** The current source and hosted
> installation verifier reached remote `main` at
> `181de2e669aa3b7b243a206372790fd543515ccb` (verified with `git ls-remote`).
> The source includes upstream `v02.08.04.57`, the requested print, LAN,
> camera autoplay, fan, Model Creator, portable-history, workspace, calendar,
> Cantonese, and Prepare sidebar tab changes. The direct
> `DevMappingNozzle.h` include in `SendMultiMachinePage.cpp` is at `fbb5e75`;
> the Model Creator opening change is at `022b159`; the three-tab sidebar
> and its 128 DIP rail are at `93d92e1` and `830b9e1`; localization is at
> `bfcf0bc`. The isolated hosted Squirrel installation verifier is at
> `181de2e`.
>
> [`md3-v120`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v120)
> is a non-draft, superseded release targeting `fbb5e75`, with the five
> expected asset names. It predates the Model Creator and sidebar changes.
> [Main run 36287411091](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36287411091)
> was still in `Build slicer Win` at its last check for `181de2e`.
> [Branch run 36285563594](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36285563594)
> was still compiling at its one-hour observation bound and was left running.
> The prior main run `36284305193` was likewise left running at its bound.
> No terminal success verdict for the intended current-source candidate was
> recorded in this handoff. Its release, isolated installed-version receipt, real
> GUI behavior matrix, and genuine current-build captures remain unverified.
> The localized Pages feature guide is deferred until release verification;
> the detachable camera widget remains a separate unimplemented follow-up.
> No local native build or change to the user's installation was made.
> `ROADMAP.md` lists the remaining checks.
>
> At this preservation checkpoint, the primary worktree has no tracked
> changes. Pre-existing `.claude/worktrees/` and `fonts/` files have uncertain
> ownership and were left untouched. The `upstream-build-web`, `upstream-gui`,
> and `upstream-preferences` worktrees have unresolved merges with 38, 40, and
> 55 conflicted paths respectively; their owners must resolve and preserve
> those changes before any integration or cleanup. No cleanup archive was
> created and no worktree was removed.
>
> A dedicated public screenshot gallery was not published. The existing Pages
> screenshot manifest contains 18 files with matching hashes, but its capture
> date, timezone, and exact source commit are unavailable. The larger native
> inventory has 167 entries marked done and 127 pending without per-image
> hashes. No image from this inventory was promoted as new release evidence.
> Earlier sections below are historical records and must not be read as the
> current release or current repository state.

> [!NOTE]
> **Requested next task, not implemented here:** Add a desktop widget for the
> full live camera stream. Prefer a detachable, resizable view in the existing
> wxWidgets application, with an optional always-on-top mode. Reuse the current
> camera playback and authentication path instead of creating a second camera
> session. The next owner should verify that the existing player can move into
> a separate top-level window, and record a concrete limitation before choosing
> a companion runtime. Keep printer switching, manual stop, reconnection,
> connection cleanup, privacy, keyboard access, and window-state persistence
> explicit. This is a handoff item only. There is no widget code, build, or
> runtime verification in the current release candidate.

> [!IMPORTANT]
> **Current build repair, 2026-09-25 (America/Toronto):** `main` was verified on the
> remote at `1601ab8c0d5fbc1029342009953258f12233ac0a`. Preferences now uses
> stable tab IDs instead of the removed `TabStrip::SetSelection` API
> (`2db0346091d1c24aa7ff739e1cbc118c713a08f5`), Command Palette's article
> loop is closed (`a02c52bbfbe4d5ede2daf4b8d59410b8c4dc3089`), and preset
> export uses an existing fallback bitmap (`b53fad13cdbea61fceb7896f2b926bf9f023908d`).
> The local Release build exited 0. Its `BambuStudio.dll` SHA-256 is
> `E942B5D328E6E8DD4BDC9B4E08AA3534830A3C5362248FD3D50482C3F8403CEA`.
> A hidden-desktop launch opened Preferences and switched from Appearance to
> General. Genuine captures and privacy review are in
> [`docs/screenshots/preferences/tabstrip-fix/`](docs/screenshots/preferences/tabstrip-fix/).
> [Issue #38](https://github.com/Ding-Ding-Projects/BambuStudio/issues/38) carries
> the before/after images. The hosted
> [Windows build and release run](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/36210592947)
> was still in progress when this note was written. Its terminal build, package,
> release, and downloadable-asset verdicts must be read from the run and release
> pages. The older sections below describe historical baselines and may predate
> this repair.

You are taking over work on **this fork of BambuStudio** (`Ding-Ding-Projects/BambuStudio`),
a Windows desktop 3D-printing slicer written in C++ with wxWidgets. This file is written
to be self-contained: it assumes you know nothing about previous sessions. Everything
below was reviewed through **2026-07-30** unless it says otherwise. The Pages dim-sum contract was
updated on **2026-08-09** to a one-in-ten startup draw backed by published public-catalog photos;
there is no opt-out, and old stored opt-out values are migrated away.

---

## 1. The 60-second summary

- The fork is **Windows-only**. macOS and Linux support was deleted from the tree.
- CI **works and publishes releases again**. The latest verified baseline before issue #16 is
  `md3-v27`, built from `efb1689d` by green hosted run `30313911327`.
- There is a **skill that launches and drives the app headlessly** on this machine:
  `.claude/skills/run-bambustudio/`. Use it for every "does it actually work" check.
- The interactive app and GitHub Pages landing now share an eleven-image WebP showcase under
  `ui-md3/assets/showcase/`; its behavior and deployment contract are documented in
  `docs/features/design-system/generated-visual-showcase.md`.
- **Testing the crash? Read §6.95 first** — it is written for the agent on the machine that actually
  has the printer, and it lists exactly what to collect.
- No open PRs and no open branches. Two open issues: #15 is waiting for the requested secret-history policy
  choice, while #16 has a complete local implementation, green focused build/tests, and cross-host
  transport evidence. Its full GUI build and English native clipping review are also complete; the
  bilingual/live-HA/hardware/remote evidence sequence remains in §7.1.
- The whole of the previous §7 to-do list is **finished** (see §5.3). Two of its five items were
  diagnosed wrongly by the previous session; §5.3 records what was actually true.
- **2026-07-30:** `master` had not compiled since the accessibility merge, and CI was separately red
  on a stale i18n tripwire — both fixed, `md3-v80` shipped. The Prepare sidebar was cutting the
  process settings off the right edge with no scrollbar able to reach them; fixed and captured
  (§6.9). **A reported crash and a "model has no data" tab failure remain unreproduced and open —
  see §7 item 0d before claiming either is fixed.** The crash reporter turned out to be disabled
  three ways over, which is why no crash ever left evidence; that is fixed and **merged**
  (`e445d1a19`, branch CI green), so the next crash writes a stack trace to
  `<data_dir>/log/crash_*.log`. **Ask the user for that file.** No open branches.

---

## 2. Machine facts you cannot guess

These cost previous sessions hours. Do not re-derive them.

| Thing | Value |
| --- | --- |
| Repo path | Resolve from the active checkout with `git rev-parse --show-toplevel`. |
| Visual Studio | VS 2022 Build Tools 17.14 at `%LOCALAPPDATA%\material-virtualbox-toolchain\BuildTools`, installed by `build.bat` (2026-09-05). The earlier VS 18 Enterprise path no longer exists on this host. |
| MSBuild | `%LOCALAPPDATA%\material-virtualbox-toolchain\BuildTools\MSBuild\Current\Bin\MSBuild.exe`. A bare MSBuild run cannot regenerate the projects (CMake needs pkg-config on PATH); regenerate through `build.bat /s`. |
| Windows SDK | The generated tree selects **10.0.26100.0** (installed by `build.bat`). |
| Prebuilt deps | `deps\build\BambuStudio_dep\usr\local`, built by `build.bat` (attempt 6, 2026-09-05). |
| App logs | `%APPDATA%\BambuStudioInternal\log\studio_*.log*` |
| App config | `%APPDATA%\BambuStudioInternal\BambuStudio.conf` (e.g. `"dark_color_mode": "1"`). **Ends with a `# MD5 checksum` line.** A stale checksum only logs a warning, but **malformed JSON makes the app silently fall back to `BambuStudio.conf.bak`** — so a botched hand-edit looks exactly like "the app ignored my setting". Edit with a real JSON serializer and recompute the checksum over everything up to and including the last `}`. |
| GPU | NVIDIA GeForce RTX 3050. The app starts on the real driver on a hidden desktop; GL canvases come back blank through `PrintWindow` on that route, so canvas captures use the Mesa pair in `install-dir\mesa`. |
| Display | The current primary display reports **1920 x 1080**. Treat this as a point-in-time host fact and recheck before drawing layout conclusions. |
| Python | The vendored venv is absent on this host. The cheap Lowlevel CLI lives in the sibling checkout at `%USERPROFILE%\Documents\GitHub\lowlevel-computer-use-mcp\.venv\Scripts`; set `LLCU_VENV` to that `.venv` for `driver.py`. Plain `py -3` runs the `scripts/md3/*.py` helpers. |

**Shell gotchas on this box** (these silently produce wrong results):

- `cmd` does **not** resolve executables from the current directory. Always call `.exe`/`.cmd`
  files by absolute path, and use `cmd /c "cd /d <dir> && call C:\full\path\to\thing.bat"`.
- Git-bash `printf` eats backslashes in the **format** string: `printf 'C:\Unescaped\...'` fails with
  "missing unicode digit for \U". Write `.cmd` files with a **quoted heredoc** (`<<'EOF'`) instead.
- Git-bash mangles `git show origin/master:path/to/file` (the colon). Use PowerShell for that,
  or `git show 'origin/master:path' -- ` quoted carefully.
- Python's `Path.write_text` converts `\n` to `\r\n` on Windows. For `.cmd` files that already
  contain `\r\n`, this produces `\r\r\n`, and the stray `\r` **poisons `set` variable values**.
  Write bytes instead.

---

## 3. How to build

### 3.1 Rebuild after editing one or a few GUI/source files (the normal case, ~10–40 min)

The real code lives in `build\src\Release\BambuStudio.dll` (~148 MB). `bambu-studio.exe` is only
a ~173 KB launcher. Rebuilding the `BambuStudio_app_gui` project pulls in everything.

The final issue #16 Release build produced a 151,299,584-byte DLL at
`2026-07-28 08:15:46 -04:00`, SHA-256
`41BB1BFC754E3184C5908E2145A93E3640D3866E59380F32EEFF7A76F418E972`.
That hash predates the GUI accessibility wave and must not be used as evidence for it. The current
accessibility DLL metadata is recorded in §6 only after the exact final rebuild completes.

Create a temporary `.cmd` with the checkout's resolved absolute path:

```bat
@echo off
cd /d <absolute-checkout-path>
"C:\Program Files\Microsoft Visual Studio\18\Enterprise\MSBuild\Current\Bin\MSBuild.exe" build\src\BambuStudio_app_gui.vcxproj /p:Configuration=Release /p:Platform=x64 /m:2 /v:minimal
```

Invoke it as `cmd.exe //d //c "<absolute-temp-cmd-path>"` and capture stdout/stderr. Git Bash
rewrites bare `/p`, `/m`, and `/v` switches, so do not call MSBuild directly from Bash. Then
**always check for compiler, linker, CMake, and MSBuild errors explicitly** and verify
`build\src\Release\BambuStudio.dll` advanced; an old DLL is not a successful current build.

### 3.2 Three build traps that will waste your time

1. **`LNK1104: cannot open file ...BambuStudio.dll`** means **the app is still running** and
   holding the DLL. Stop it first (`driver.py stop`, see §4), then rebuild. This exact error
   ended one build in this session after a 37-minute compile.
2. **Never edit source files while a build is running** in the same tree. MSBuild's FileTracker
   gets corrupted and *later* builds exit 0 while silently skipping compiles and links. If you
   suspect it, delete the target's `.obj` and rebuild, then verify the `.obj` timestamp actually
   moved.
3. After a build, verify `BambuStudio.dll`'s timestamp advanced. MSBuild can leave the thin
   `bambu-studio.exe` stale at exit 0; the **DLL** is what matters.

### 3.3 The narrow display found a real bug — read this before dismissing a layout as "just this host"

The bottom action bar rendered **"Slice pl"** and *no Print button at all*. That was written off
twice as an artefact of the 832 px screen. It was not.

`update_prepare_action_bar_content()` sized the canvas-alignment spacers to the **full** sidebar
width (344 px). Those spacers are **proportion-0** sizer items; the tool row is **proportion-1**.
When a row cannot fit every minimum, `wxBoxSizer` takes its degenerate branch
(`sizer.cpp:2253`): it pays the **fixed** items in full first (`:2257-2269`) and gives the
proportional ones only what is left (`:2274-2286`). So the spacer took its 344 px and the tool row
was truncated to the remainder — short by 214 px, which cascaded down three nested sizers and
reached the Slice pill as a **92 px** window and the Print pill as a **0 px** one.

Two things make this hard to see, and both misled this session:

- **It never looks like overflow.** wx truncates the straddling item and allocates **zero** to
  everything after it (`GetMinOrRemainingSize`, `sizer.cpp:2162-2190`), so every child still
  reports a rect *inside* the frame. Measuring the children and concluding "nothing overhangs, so
  nothing is clipped" is exactly the wrong inference — the starved control is simply gone.
- **A zero-width control leaves no trace.** The Print action was absent from every capture for
  hours without anyone noticing a button was missing rather than merely narrow.

Fixed in `MainFrame.cpp`: the spacers may claim only what the row does not need — cosmetic
alignment with the 3D canvas never outranks a primary action — plus a `BOOST_LOG_TRIVIAL(warning)`
when the row is still over-subscribed, so the next starved control says so instead of vanishing.
Before/after at 846 px: `docs/screenshots/md3-conversion/action-bar-{before,after}-starved-row.png`.

---

## 4. How to RUN and DRIVE the app (this is the important part)

There is no usable interactive desktop and no GPU on this machine. You cannot "just run it".
Use the committed skill.

```
.claude/skills/run-bambustudio/
  SKILL.md        ← read this; it documents every command and every trap
  driver.py       ← the harness
  cube.stl        ← 20 mm test cube
  popovercap.py   ← for transient popovers only
```

**To press a button or menu item, use `press.py` — press by NAME, not by pixel:**

```bash
"$PY" "$D/press.py" menus                    # every menu item + its live command id
"$PY" "$D/press.py" press "Version history"  # opens File > Version history...  (verified)
"$PY" "$D/press.py" controls --filter ink    # labelled child controls
```

This solves what the previous handoff listed as the top blocker ("no known way to open a
topbar menu item programmatically"). Menu ids are `wxID_ANY` allocations that **shift between
builds** — `Version history...` was 849 in one build and 888 in the next — so `press.py`
enumerates them live and caches per frame hwnd. Never hardcode one. Two details make it work
and are easy to break: the frame must be parked at **(-183, -6)** while discovering menus (at
its normal position the owner-drawn strip opens nothing), and **ctypes silently swallows
exceptions raised inside an `EnumChildWindows` callback**, yielding an empty list instead of
an error. Both are documented in `SKILL.md`.

Quick start:

```bash
PY="$PWD/vendor/lowlevel-computer-use-mcp/.venv/Scripts/python.exe"
DRV="$PWD/.claude/skills/run-bambustudio/driver.py"

"$PY" "$DRV" launch                                  # ~1-3 min: waits for "finished init opengl"
"$PY" "$DRV" windows                                 # find the frame (title "Untitled - BambuStudio")
"$PY" "$DRV" ss --hwnd <H> --out shot.png            # screenshot, then LOOK at it
"$PY" "$DRV" open --model .claude/skills/run-bambustudio/cube.stl
"$PY" "$DRV" ahkclick --hwnd <H> --x 975 --y 760     # click "Slice plate" (client coords)
"$PY" "$DRV" stop                                    # ALWAYS do this before rebuilding
```

**Verified working end-to-end**: launch → load cube → click Slice → the sliced Preview with the
gcode legend appears in the screenshot.

Traps the driver already handles, listed so you do not "fix" them back:

- The headless desktop **dies when its last process exits**, so the app runs in the wrapper
  `cmd`'s foreground (no `start`).
- hwnd-addressed calls **fail from the normal desktop** (`IsWindow` fails cross-desktop). Every
  such call is relayed by launching the tool *on* the headless desktop.
- **AutoHotkey never exits** without `ExitApp`, and its runtime errors open **invisible** dialogs
  on the headless desktop. Scripts must try/catch to a result file.
- `ahkclick` uses **client** coords; plain `click` uses **desktop-screen** coords (the frame sits
  at about (136, 95)). Custom wx buttons ignore plain clicks — use `ahkclick`.
- **Transient popovers die if you spawn another process on the desktop while one is open** (it
  steals focus). "Click, then list windows from another process" therefore always reports nothing,
  which reads as "the popover never opened". The click, the WinEvent catch, the repaint and the
  `PrintWindow` must happen in **one** on-desktop process — that is what `popovercap.py` is for.
  Point it at the **control's own hwnd**, not the containing panel: a raw `WM_LBUTTON*` posted to a
  panel does not fire these custom wx controls.
- **WebView2 panes never render** in captures (Home tab, Setup Wizard body come out blank). To
  see those, render the bundled page with headless Edge instead:
  `msedge --headless=new --disable-gpu --screenshot=out.png --window-size=1200,766 file:///.../resources/web/homepage3/home.html`
- Topbar menus are **custom-drawn**: AHK `MenuSelect` fails ("unsupported menu") and clicking the
  menu labels via `ControlClick` did **not** open them in this session. Opening a menu item
  programmatically is still an **unsolved problem** — see §7.

---

## 5. What changed in this session (all of it)

### 5.0.2 Session of 2026-07-28 (latest) — the UI kit stopped calling a CDN

**What was wrong.** `ui-md3/design-system/ui_kits/bambu-studio/index.html`, published at
`/app/design-system/ui_kits/bambu-studio/`, loaded React, ReactDOM and `@babel/standalone` from
unpkg and compiled its own inlined JSX in the visitor's browser on every load. Three third-party
requests and a 2.7 MB compiler on a site whose documentation opens by promising neither — and with
unpkg unreachable the page served `<div id="app"></div>` and stopped. Nothing caught it: the layout
gate's third-party assertion only ever looked at the landing page. The file's own header also
credited an "assembler" that did not exist anywhere in the tree; the `.jsx` sources and the
assembled page were kept in step by hand.

**What is now true.**

- React 18.3.1 and ReactDOM 18.3.1 UMD production builds are vendored under the kit's `vendor/`,
  with their MIT licence. No Babel ships at all.
- `ui-md3/scripts/jsx-transform.mjs` compiles the JSX at build time — a dependency-free compiler for
  the subset the kit uses, which **throws** on anything outside it rather than guessing.
- `ui-md3/scripts/assemble-ui-kit.mjs --check|--write` is the missing assembler, wired into the
  Pages workflow beside `assemble-index.mjs --check`.
- `App.jsx` now aliases `useState` to `useAppState`. Babel used to rewrite `const` to `var`, which
  hid the fact that `Components.jsx` and `App.jsx` both declared a top-level `const { useState }`.
  Compiled as real `const` in two classic scripts that share a global scope, the second is a
  `SyntaxError` that kills every script after it. The assembler now fails the build on any such
  collision.

**Evidence.** All twelve sources compile to a program **byte-for-byte identical to Babel's own
output** (verified by printing both through Babel's printer). Driving both builds through fourteen
states — the initial render, all nine workspaces, the Print-plate dialog, its dismissal, and the
version-history drawer — the compiled page **with the network cut** produced DOM identical to the
old CDN page **online**, in all fourteen. New regression gates: `assert-pages-layout.mjs` now sweeps
every published page rather than the root, and `ui-md3/tests/offline-render.test.mjs` loads the
composed site in headless Chrome with every off-site host blackholed. Both fail on the pre-fix page
and pass on this one. Full local run: 77 static cases, 11 transform cases, the 444-case runtime
suite, and the offline suite — all green.

Documentation: [`docs/features/pages/deployment-and-layout-gate.md`](docs/features/pages/deployment-and-layout-gate.md)
and the kit's own README.

### 5.0 Session of 2026-07-28 — the GitHub Pages site was rebuilt

**What you are inheriting.** `https://ding-ding-projects.github.io/BambuStudio/` is no longer a
single scrolling landing page. It is a tabbed static application built from
`ui-md3/landing.html` + `ui-md3/site/`, and it now carries the same obligations as the desktop app.
Full documentation: [`docs/features/pages/`](docs/features/pages/README.md).

| Commit | What |
| --- | --- |
| `f3ff11044` | Rebuilt the site: eight browser-style tabs, bilingual copy at five funny levels per language, the shared regex builder, the changelog viewer over 34 real releases, notifications, settings, and the original dim sum surprise. |
| `aea1327cd` | Gated the deploy on 444 measured runtime layout cases; replaced the workflow's inline `rsync`/`python3 -m http.server` with `compose-site.mjs` and `serve.mjs`; updated `i18n.test.mjs` for the new shape (this was issue #25). |
| `2b2b7ce45` | Fixed 29 defects confirmed by a twelve-agent adversarial review of the new site. |
| `8f4dba64e` | Fixed the prototype's eight defects from issue #24: 143 icon spans made decorative, `role="switch"` on preference toggles, real dialog semantics in `app/dialogs.js`, a title bar that no longer clips its window controls, and all ten search fields wired. |
| `beeb8703a` | Restored case-sensitive regex search: `SearchField.searchFlags()` returns filter-ready flags and an empty string verbatim, so a consumer can no longer substitute `'i'` for "no flags". |
| `30d3f884e` | Title-bar collapse rules given `!important` (the prototype's inline styles beat them otherwise) and `capture-app.mjs` added. |
| `bfd87cafa` | Removed the changelog freshness gate — every release CI publishes made the committed file stale and would have blocked the next Pages deploy. It is regenerated at deploy time now, with the committed file as the fallback. |
| `b6718eac0` | Renamed the site and prototype's material vocabulary to **ink** / **Ink Dispenser** (display text only), and repaired the Cantonese the English-side rename had silently broken. |
| `65fcd2bc0` | Retook all 23 captures; `capture-app.mjs` was still querying `input[placeholder="Search filaments"]`. |
| `5340bd466` | Reworked the `release` Pages trigger, which had failed **12 times out of 12** and never once done what it claimed. Added the first test that reads the workflow. **Still unverified** — see §5.0.1. |
| `d61e4e47f` | Gave the release dispatcher its own concurrency group so it cannot cancel a deploy and then replace it with nothing. |
| `0b900b73b` | Renamed the **published MD3 UI kit** at `/app/design-system/` — 61 matching lines across eight files that three earlier terminology passes had all walked past. |
| `d9159322e` | Widened the sweep from the kit to the whole design system; the typography specimen page used real product strings as its samples. |
| `da17ee1a7` | Fixed everything a twelve-agent adversarial review found: a GitHub behaviour I had documented backwards, a guard that exempted whole lines, a sweep reading two of five published extensions, and workflow assertions that were comment-satisfiable and vacuous on CRLF. |

**Issues closed this session:** #25 (the `i18n.test.mjs` assertion that broke master — fixed before it
was filed) and #24 (the prototype's eight defects, each closed with measured evidence). #16 and #15
are untouched and remain the concurrent session's.

#### 5.0.1 All three event paths are verified — and why the run history looks otherwise

| Path | Evidence |
| --- | --- |
| `push` → deploy | **Verified.** Many green runs, most recently `da17ee1a7`. |
| `workflow_dispatch` → deploy | **Verified.** Run `30404583829`: `deploy` ran, `redeploy-on-release` **skipped**. |
| `release` → dispatch → deploy | **Verified** by `md3-v62`, tagged at `d9159322e`. |

The release path proved out like this, and it is the only release run in the repository's history
that has not failed — 17 release runs, 16 failures, 1 success:

```
00:09:57  release md3-v62 (tag at d9159322e, contains the fix) -> run 30410305947  success
            redeploy-on-release : success, 3 steps
            deploy              : skipped
            log                 : "Dispatched a master-ref Pages deploy for md3-v62."
00:10:07  workflow_dispatch at master -> run 30410314986  success (deployed)
```

**Why the Actions tab is full of red release runs anyway**, and the trap to inherit: **a `release`
event runs the workflow file as it existed at the tag's commit.** Releases tagged at commits older
than `5340bd466` run the *old* workflow and fail the old way — zero steps, ~2 seconds, no log — no
matter what `master` says. `md3-v58` (`6d1ad69de`), `md3-v59` (`2dd74cfef`), `md3-v60`
(`a00319851`) and `md3-v61` (`a90d72989`) all did exactly that *after* the fix landed. The same rule
explains the original 12-of-12: eleven releases published while `master` carried the `release:`
trigger produced zero release runs, because their tag commits predated the trigger.

So before treating a red release run as a regression, check whether its tag predates the fix:

```bash
gh release view <tag> --json targetCommitish
git merge-base --is-ancestor 5340bd466 <sha>   # exit 0 = post-fix = should have dispatched
```

**Three claims in this file were wrong earlier and are worth knowing as a pattern**, because the
same mistake recurred four times: a check that was sound about what it read, wrapped in a claim
written wider than what it read. "No user-facing filament remains" came from grepping one file;
"72/72 published files clean" came from an audit filtered to three of the seven published
extensions (it never opened the `.jsx` that was shipping the label `Filament`); the file counts in
the correction to that were estimates rather than counts. The guards now strip identifiers and
re-test the residue instead of exempting whole lines, pin real tree sizes instead of floors, and
every number is counted. The full record, including the corrections, is
[discussion #22](https://github.com/Ding-Ding-Projects/BambuStudio/discussions/22).

**Things that will bite you if you do not know them:**

- **The tab strip must not debounce with `requestAnimationFrame`.** A page that is never painted —
  a background tab, a headless capture, the deploy gate — never runs rAF callbacks, so the strip
  would stay frozen in its pre-font-load state, which is "everything overflowed". It uses a timer.
- **No `text-overflow: ellipsis` and no horizontal scroller anywhere in `ui-md3/site/`.** The
  runtime gate fails any element whose `scrollWidth` exceeds its width, and both of those hide a
  clip rather than fix it. Long strings wrap.
- **Where the prototype lives is stamped, not sniffed.** `compose-site.mjs` rewrites
  `<meta name="bambu-app-base">` to `app/` for the published tree. A `github.io` hostname test got
  the local preview wrong — which is exactly the copy the layout gate serves.
- **`ui-md3/index.html` is generated.** Edit `app/screens/*.template.html`, then run
  `node ui-md3/scripts/assemble-index.mjs --write`. `--check` runs in the Pages workflow.
- **`site/changelog.data.js` is generated**, and deliberately **not** gated on freshness. CI
  regenerates it at deploy time from the Releases API with the committed file as the fallback.
  Gating on staleness looked tidy and was a trap: every release CI publishes makes the committed
  file stale by definition, so the next Pages deploy would fail until a human regenerated it.
- **The prototype's collapse rules need `!important`.** Every element in `ui-md3/index.html`
  carries an inline `style="display:flex"`, and an inline style beats a stylesheet rule without it.
  A responsive rule that looks correct in the diff can do absolutely nothing.
- **`ui-md3/index.html` is stored with CRLF.** A search-and-replace whose pattern spans two lines
  will silently never match. Prefer single-line edits, and verify the result rather than the diff.
- **The `github-pages` environment on this fork accepts deployments only from `master`**, and a job
  gated on that environment at any other ref is rejected *before its first step* — three seconds,
  zero steps, no log, conclusion `failure`. That is what made the `release` trigger fail 12 for 12
  without anyone noticing: a `release` event runs at the **tag** ref. Anything that must deploy off
  a non-`master` ref has to dispatch a `master` run instead, which is what `redeploy-on-release`
  does. `ui-md3/tests/site.test.mjs` now asserts that shape.
- **A `release` event runs the workflow file as it existed at the TAG's commit**, not as it exists
  on `master`. This is the part that makes the run history confusing: fixing a release-triggered
  workflow does **nothing** for releases whose tags point at older commits, and they keep failing
  the old way until they drain. `md3-v58` (tagged `6d1ad69de`) and `md3-v59` both failed exactly
  that way *after* the fix landed. The same rule explains the earlier gap: eleven releases published
  while `master` carried the `release:` trigger produced zero release runs, because their tag
  commits predated it. So the fix is only proven once a release tagged at a commit **containing**
  it publishes — until then, treat it as unverified.
- **`GITHUB_TOKEN` CAN dispatch a workflow.** An earlier version of this file said the opposite;
  that was wrong. GitHub's recursive-trigger prevention explicitly exempts two events:
  `workflow_dispatch` and `repository_dispatch` "always create workflow runs", even when signed
  with `GITHUB_TOKEN`. The job needs `actions: write`, which is the real requirement. `TOKEN_GITHUB`
  is the owner PAT this repository has (`RELEASE_TOKEN` and `ORG_TOKEN` are org-convention names it
  does not define at repository scope), and it leads the chain only so a dispatch is attributed to
  the owner rather than to `github-actions[bot]`.
- **The material vocabulary is display-only.** `ink` and `Ink Dispenser` are what a user reads;
  `filamentRows`, `?view=filament`, `.bbsflmt` and the native `.po` msgids keep upstream spelling
  because bindings and file formats match on them. But `ui-md3/app/i18n.resources.js` is the
  exception that will catch you: it is keyed on the **rendered English string**, not on a msgid, so
  renaming display text without renaming its keys makes every lookup miss and fall back to English
  — silently, with nothing anywhere reporting a problem.

**How to verify the site locally** — see
[`docs/features/pages/deployment-and-layout-gate.md`](docs/features/pages/deployment-and-layout-gate.md).
The runtime suite needs Chrome or Edge and takes about three minutes.

### 5.1 Pushed to `master` (already live)

| Commit | What |
| --- | --- |
| `e2d2f4566` | **CI fix.** `scripts/ci/Test-WindowsNativeVisual.ps1` contained raw Cantonese text, but `scripts/ci/Test-BuildFromSourceHelpers.ps1` deliberately parses that file under Windows PowerShell 5.1's ANSI decoding *and* asserts it is byte-level ASCII. Every CI run failed with a ParseException at lines 307–308. The CJK strings are now assembled from explicit code points; output is byte-identical (verified by comparison). |
| `42f7c097b` | **CI fix.** Commit `fa0f0d6ce` added tests using `Slic3r::GUI::DeviceWeb::LatestRequestGate` but never committed the header. Every build died with C1083. Header reconstructed from the tests' contract and verified by compiling + running both test scenarios standalone. |
| `e429048f2` | Replaced blank README/wizard screenshots with genuine captures. Refs issue #5. |
| `2bc2131dc` | Added the `run-bambustudio` skill described in §4. |

**Why releases had stalled:** every run after `md3-v10` failed on the two bugs above. `md3-v11`
shipped an *old* commit simply because an older queued run finished last — the workflow's
supersession labelling was correct, nothing was mixed up. After the fixes, `md3-v12`, `v13`,
`v14`, `v15` all published. **`md3-v14` is Latest.**

### 5.2 On branch `windows-only-and-recovery-hardening` → **PR #13** (CI-green, unmerged)

| Commit | What |
| --- | --- |
| `b365c13f5` | **The fork is now Windows-only.** ~4,200 deletions. |
| `450077be1` | FadeIn hardening + documentation. |
| `477569225` | Restored a CI job that commit `b365c13f5` accidentally deleted. |

**Windows-only removal, in detail** — deleted: `BuildLinux.sh`, `BuildFedora.sh`, `BuildMac.sh`,
`DockerBuild.sh`, `DockerEntrypoint.sh`, `DockerRun.sh`, `Dockerfile`; `src/platform/osx/` and
`src/platform/unix/`; all 10 Objective-C++ `.mm` files; the macOS Homebrew deploy workflow; every
macOS/Ubuntu step in `build_bambu.yml` and `build_deps.yml`; mac/linux branches in four
CMakeLists files; the `SLIC3R_FHS` option and its generated header; GTK / webkit2gtk / GStreamer
/ Wayland / DiskArbitration wiring. `CMakeLists.txt` now **fails immediately** if configured on a
non-Windows system. `src/BambuStudio.cpp` resolves the resources dir directly instead of through
a four-way platform `#ifdef` chain.

**Deliberately NOT done:** `__APPLE__` / `__linux__` blocks *inside* shared source files remain
(~200 files). They compile out on Windows. Removing them is a separate, riskier sweep with no
functional gain. Do not start it casually.

**The FadeIn fix** (`src/slic3r/GUI/Widgets/MD3Motion.cpp`): `FadeIn` applied `WS_EX_LAYERED` with
**alpha 0** and depended entirely on a `wxTimer` to raise it. If that timer never runs, the window
stays fully transparent **while remaining modal and still consuming input** — which is exactly
what the two user reports ("Ctrl+F palette cannot be closed", "regex builder does not pop up")
look like from outside. Entrances now start at a 25% alpha floor, and if `wxTimer::Start` fails
the window jumps straight to opaque. **This is a robustness fix, not a confirmed root cause.**

**The CI job that got deleted and restored** — worth understanding, because it is how you know a
CI run is real: the job graph is
`build_all.yml` → `build_check_cache.yml` (*Check Cache*) → `build_deps.yml` (*Build Deps*) →
`build_bambu.yml` (*Build BambuStudio*). The `build_Bambu` job at the tail of `build_deps.yml` is
the link between the last two. When it was accidentally removed, the run showed *no application
build at all* and Publish failed on an installer that had never been built. **If you ever edit
these workflows, re-check that `Build BambuStudio` still appears in the job list.**

### 5.3 Session of 2026-07-27 (overnight) — §7's list is now finished

Everything the previous §7 listed is done. What it said was wrong in two places; both are
corrected below, because acting on the old text would waste hours.

| Item | Outcome |
| --- | --- |
| 1. Merge PR #13 | Already merged (`29902b4aa`) before this session. |
| 2. Dark-mode Version-history labels | **Fixed — but the diagnosis was wrong.** See below. |
| 3. Crash-backup preservation | **Verified live end-to-end**, including the Cancel branch. |
| 4. FadeIn hypothesis | **Refuted.** Both surfaces open fully opaque. |
| 5. Issue #5 blank crops | **All 14 gizmo crops were blank**, not 2. Recaptured; issue closed. |

**Item 2 — the labels were never the problem.** Pixel-sampling a live capture showed the two
"black-on-white" labels painting correctly dark (`#202127`) while the **`StaticBox` card underneath
them** painted `#F0F0F0`. Two stacked causes, both now fixed in the widget so every themed card in
the app benefits:

- `StateColor::setColorForStates()` only **updates** a state entry that already exists and returns
  `false` otherwise. `StaticBox`'s constructor seeds only `border_color`, so
  `SetBackgroundColorNormal()` was a **silent no-op on every card without an explicit
  `SetBackgroundColor()`**, and `doRender()` fell through to its `count()==0` fallback.
- That fallback fills with the plain `wxWindow` background, which `Create()` seeds once from the
  parent — the light surface for any card built before a theme is applied. `SyncWindowBackground()`
  now keeps it in step.

See `docs/features/design-system/themed-surface-colors.md`. Before/after captures are committed.

**Item 4 — refuted, and two harness traps explain the reports.** The Ctrl+F palette (642x502) and
the regex-builder popover (393x608) both open opaque and fully populated. What made them *look*
absent: a raw `WM_LBUTTON*` posted to a panel does **not** fire these custom wx controls (post to
the control's own hwnd, or use `ahkclick`), and **any process spawned on the headless desktop while
a popover is open focus-kills it** — so "click, then list windows from another process" always
reports nothing. That is exactly why `popovercap.py` exists.

The capture also caught a real defect, now fixed: every regex-builder flag row drew its text twice
(clipped ghost text inside the 44 px checkbox plus the real label), because `CheckBox` is a
`wxBitmapToggleButton` — a native MSW `BUTTON` — and `addFlag()` called `SetLabel()` on it.

**Item 5 — the scope was bigger than recorded.** All 14 gizmo crops were bare rail background
(min luminance 178, zero dark pixels), not just two. Also, two crop names are **aliases of one
gizmo each**: `color-paint` == `mmu-segment` and `support-paint` == `fdm-support`, which is why
those two looked like the only casualties. Recaptured in **light mode** (matching the rest of that
matrix) with a model loaded, since the rail only renders with an object in the scene. A sweep of
all 241 committed captures now reports zero blank images. Issue #5 closed.

**Item 3 — verified, and the fixture recipe is worth keeping.** Load a model, wait for the backup
`.3mf`, hard-kill the process, delete the stale `lock.txt`, point `app/last_backup_path` at that
directory, relaunch, click **Cancel**. Result: the backup directory is deleted and the
`Recovered unsaved project` commit survives carrying the identical 8662-byte `.3mf`. Two traps cost
real time here and are documented in `docs/features/workspace/project-version-history.md`: a
dead-pid `lock.txt` makes `has_restore_data()` return false from its `catch (...)`, and a
**hand-edited `BambuStudio.conf` with malformed JSON is silently ignored in favour of
`BambuStudio.conf.bak`** — the file ends with an MD5 checksum line, so edit it with a real JSON
serializer and recompute the checksum.

### 5.4 Session of 2026-07-28 — bug + clipping sweep, and the MD3 stock-UI purge

Two audits (38 and 42 agents), four fix waves, every patch adversarially reviewed. All of it is
pushed and ancestry-proven. **The full GUI Release build is clean** and the app runs on it.

**Crash recovery had four defects, and the previously recorded diagnosis was wrong.**
`docs/features/workspace/project-version-history.md` blamed `has_restore_data()`'s `catch (...)`.
Probing Win32 directly disproved that: `OpenProcess` on a free pid returns **`NULL`** (error 87),
not `INVALID_HANDLE_VALUE`, so for a dead pid the name comes back empty, the comparison does not
match, and the `catch` is never reached. What was actually wrong:

- the sentinel guard tested the wrong value, so a null handle reached `GetModuleFileNameEx` and
  then `CloseHandle`;
- Windows **reuses freed pids**, so relaunching after a crash could hand the new instance the
  crashed one's pid — the app then compared itself against itself, concluded another instance
  held the backup, and silently offered nothing. This is the likeliest explanation for the
  2026-07-27 observation;
- `load_string_file()` sat outside the `try`, so an unreadable lock threw out of
  `has_restore_data()` into the startup handler;
- **worst:** `Plater` discarded `preserve_unsaved_backup_in_history()`'s bool, so when preserving
  failed its "stays restorable" snackbar never fired, the user read the ordinary prompt, clicked
  Cancel, and `remove_all()` ate the only copy.

> [!IMPORTANT]
> **A severity claim was withdrawn.** The sentinel bug was first written up as crashing the app
> under strict handle checking. That was reasoned, not measured — and measuring it did not support
> it: a probe ran the old and the fixed guard under `ProcessStrictHandleCheckPolicy` and **both
> survived**, as did a control that closed a garbage non-null handle, proving the policy was never
> armed. The regression test built on that probe could not fail either way and was **removed**
> rather than left green. The sentinel fix is correctness and hygiene, not a crash fix.
> `tests/libslic3r/test_crash_restore.cpp` now records which of its cases actually discriminate.

**Fourteen more native defects** were confirmed by adversarial verification and fixed: two
`FilamentScanner` use-after-frees (a stack-allocated modal dialog with a detached 180-second
thread posting `CallAfter` on a raw `this`), an invisible keyboard focus ring on every dialog's
default action (`Primary` on a `Primary` fill), ~1.33:1 snackbar contrast, `StaticBox` flooding its
own rounded corners so every pill drew as a rectangle, `CheckBox` glyphs baked at construction,
`StateColor` missing a dark pair for `Surface`, a colour picker `Fit()` before its label had text,
a resizable dialog with **no visible close control**, a non-wrapping label truncating the real
libgit2 cause, and a command palette scrolling 52px against a 53px row pitch until the selection
left the viewport entirely.

**MD3 stock-UI purge.** The parity register said all 128 gaps were done. A fresh six-lens audit
found **33 more across 26 files, three contradicting rows marked `done`**. 34 were closed across
19 files. `FanControl` was the worst: 1161 lines with **zero** `MD3::Role` references, and its fan
toggles were PNGs in a `wxStaticBitmap` — not controls — so that popup was **mouse-only** with no
role, name or state. Row `gizmo-rail-svg-icons` is now correctly marked **partial**.

**Two conversions were reverted on principle**, and both reverts matter more than the conversions:

- the Smart Home volume control kept its native `wxSlider`, because the MD3 `Slider` could not be
  reached by Tab and had no `wxAccessible`. `Slider` has since been fixed (§7 item 2);
- `2DBed`'s X/Y axis arrows went back to pure red/green. Axis colours are **exempt data**, and the
  3D gizmo still draws pure RGB, so the conversion would have desynced the 2D preview from the 3D
  scene it mirrors.

Also: the release codename roster grew from 97 to 217 Hong Kong dishes (styles 40 → 71), append-only
and enforced by `scripts/ci/Test-ReleaseCodenames.ps1` — codenames are assigned **by index**, so an
insertion renames every later release and contradicts published immutable ones. And chocolatey's
third-party downloads now retry, after a SourceForge timeout failed a whole Windows build with zero
compile errors.

### 5.5 Earlier session — how the two features above were built

- **Crash-backup preservation** (`Plater::priv::preserve_unsaved_backup_in_history`, in
  `src/slic3r/GUI/Plater.cpp`): when the app starts and finds an unsaved crash backup, it commits
  that backup to the local Git-backed project history **before** showing the "restore your last
  unsaved project?" prompt, because declining the prompt runs
  `boost::filesystem::remove_all` on the backup directory. **Now verified live — see 5.3 item 3.**
  - The snapshot is staged under a real `.3mf` filename because the backup file is literally
    named `.3mf`, which has *no extension* by path rules, and the engine validates extensions on
    both the identity path and the snapshot path.
  - The commit future is `.get()`-ed because **that future carries the only error report** —
    dropping it hides failures completely.
- **ProjectHistoryDialog dark mode** (`src/slic3r/GUI/ProjectHistoryDialog.cpp`): `apply_theme()`
  re-seeds label backgrounds as well as foregrounds, because `Label`'s constructor caches its
  parent's background colour and the dialog builds its layout before any theme is applied. That
  fix is correct and still needed — but it was **not** what caused the remaining light plates.
  Those were the `StaticBox` bugs in 5.3 item 2. The previously suspected `WM_CTLCOLORSTATIC`
  explanation was wrong; do not go looking for it.

---

## 6. Current state of the world

```
branch:          fix/gui-accessibility-wave; 13 feature commits plus the current native repair are
                 still branch-only. origin/master remains the integration baseline until final push.
local build:     the post-key-pair focused Release GUI library compile and full
                 BambuStudio_app_gui link exit 0 with only the existing C4099/LNK4098 warnings.
                 DLL 150,811,136 bytes, 2026-07-30 00:44:51 -04:00, SHA-256
                 1EECBBFFBB5AB87AF2A90050220E3B4A93E816291F5C29DF4276078CABF22530.
runtime smoke:   exact-final-binary Lowlevel MCP verification is pending. Older intermediate captures
                 are not proof; one file named as sliced still visibly says "Not sliced".
local tests:     all three native accessibility contracts pass; DeviceWeb accessibility/behavior,
                 changed-file lint, TypeScript, Vite, owned-web/MD3, and 726 native / 184 DeviceWeb /
                 168 legacy localization checks passed earlier in this delivery branch.
open issues:     #16 (HA handover evidence pending). #15 was refused and closed as not planned because
                 it explicitly requested retaining secret material in Git history.
open PRs:        none
```

### 6.1 GUI accessibility delivery evidence (2026-07-30)

- `SwitchBoard` exposes one grouping object with two radio-button children, reports selected and
  enabled states through `wxAccessible`, and preserves the existing `1 = left` / `0 = right`
  asynchronous command contract with the real control ID and event object.
- Its minimum size is measured from both translated labels; representative Safety/Print/AMS/Status
  callers can grow instead of clipping against legacy maximum widths.
- Arrow keys and Home/End select endpoints immediately. Space/Enter/Numpad Enter arm once and commit
  only on the matching key-up; focus loss clears the armed key. This prevents OS key repeat and a
  mismatched key release from alternating the choice or emitting duplicate commands.
- The Ink Dispenser settings gear uses the shared focusable Button command event; the stale mouse
  overload that caused the full Release unresolved external has been removed.
- The maintained contracts are `native_shared_controls_accessibility_contract`,
  `native_gui_accessibility_contract`, and `native_accessibility_contract`; all three pass. The
  repaired `libslic3r_gui` project compiles and the full Release app links through MSBuild 18.7.8
  with `/m:2`.
- The exact post-key-pair DLL is **150,811,136 bytes**, timestamped
  `2026-07-30 00:44:51 -04:00`, SHA-256
  `1EECBBFFBB5AB87AF2A90050220E3B4A93E816291F5C29DF4276078CABF22530`. Lowlevel MCP captures,
  default-branch integration, remote ancestry proof, and hosted workflow/release state remain in the
  current-state block above. Do not reuse an intermediate hash or a capture whose visible state
  contradicts its filename.

### 6.2 Two machine limits that will bite you

- **`MSBuild /m` (unbounded) runs this box out of memory.** A parallel GUI build died with
  `C3859: Failed to create virtual memory for PCH` and `C1076: compiler limit: internal heap
  limit reached` — 220 of them — while agent processes were also running. `/m:2` completes.
  Neither error is a code error; do not go looking for one.
- **A full GUI build takes ~2.5 hours, so do not use it as a syntax check.** Compile a single
  file with the real settings instead:

  ```
  MSBuild build\src\slic3r\libslic3r_gui.vcxproj /t:ClCompile /p:Configuration=Release
    /p:Platform=x64 /p:SelectedFiles="<abs path>.cpp" /p:DebugInformationFormat=None
  ```

  `DebugInformationFormat=None` matters: without it two `cl.exe` racing on the shared
  `libslic3r_gui.pdb` fail with `C1041`, which looks exactly like a real error and is not.

This handoff records local implementation evidence; exact pushed revisions, hosted runs, and
release verdicts are maintained in
[issue #16](https://github.com/Ding-Ding-Projects/BambuStudio/issues/16). The repository convention
remains that completed work lands on `master` and every push builds and publishes a release. A remote
`codex/windows-reinstall-backup-20260726-174428` branch contains an explicit WIP snapshot with a
unique commit; retain it unless its work is reviewed and safely integrated—do not delete it merely
to make the branch list look tidy.

---

## 6.9 Session of 2026-07-30 — master did not compile, and the sidebar ate the process settings

**`master` had not compiled since the accessibility merge.** `SwitchButton.cpp` defined
`SwitchBoard::Accessible`, `on_key_down()` and `activateSegment()` that the header never declared —
16 errors, all in that one file. A concurrent agent pushed a fuller fix (also adding
`AcceptsFocus`/`AcceptsFocusFromKeyboard`, `MSWWindowProc`, `DoGetBestSize`) while this session was
working, so the redundant local commit was dropped and the tree reset onto theirs. Verified by a
clean local build and by CI publishing **`md3-v80`** from the identical tree.

CI was *also* red for a second, unrelated reason that never reached the compiler:
`scripts/i18n/Test-LanguageModes.ps1` pinned DeviceWeb English resources at **178** while the tree
ships **184**. The six new keys are present and translated in both locales with matching keys and
placeholders — a stale tripwire, not a resource defect. Already fixed upstream too.

> [!WARNING]
> Two `Windows build and release` runs failed at **`Test Windows release inputs`**, *before*
> `Build slicer Win`. So CI never reached the compile break at all, and a green pre-build gate is
> not evidence that the tree compiles. Check which step failed before concluding anything.

**The Prepare sidebar was cutting the process settings off at the right edge.** The full process
tree is the settings-tab layout reparented into a 344 dip sidebar; its option rows are label + value
field and neither half reflows. Measured live: the `Layer height` row lays out **1234 px wide inside
a 348 px sidebar**. The body was created `wxSHOW_SB_NEVER` for the horizontal bar with an x-scroll
rate of `0`, so the clipped values were not merely off-screen — **nothing could scroll to them**.

The header row above it had failed the same way the Print button did (§3.3): over-subscribed, so
`wxBoxSizer` paid the fixed items in full and handed **zero** to what straddled the boundary. The
`Process` title and the Compare-presets button were *absent*, not clipped. This is now the second
time that failure mode has cost this project a visible control — when a row looks cramped, measure
the children's widths before assuming everything is merely narrow.

Fixed in `Plater.cpp` / `Plater.hpp`, all verified live at 846 px on the real Release build
(`2421f9268`, plus the grow-only follow-up):

- `update_sidebar_scroll_body()` grows the **virtual width** when content genuinely cannot compress,
  and the body has a real horizontal scrollbar to grow into. Anything that *can* reflow still gets
  the client width, so the compact cards are unchanged. A re-entrancy guard was added because
  `SetVirtualSize()` can add/remove a scrollbar, resizing the client area and re-entering the helper
  through the sidebar's own `EVT_SIZE`.
- `Plater::request_sidebar_width()` widens the dock to 480 dip in Advanced mode — **weakly**: capped
  at 55% of the frame, never below the density default, `grow_only` so a sidebar you dragged wider is
  left alone, and the sash stays draggable with the dragged width persisted by the existing idle
  handler. It shrinks back only on the explicit flip to Simple.
- The width is re-asserted on the first **laid-out** size event. The `priv` ctor runs before the
  frame has a width, so a request made there clamps to the compact default; the function returns
  `false` while the frame is too small to size against, and the caller retries instead of latching.
- Advanced mode gained its own settings-search pill on the **Simple settings** bar (same
  `OptionsSearcher` and regex builder as the compact card's, whose field is hidden with the card).
- **Object manipulation now starts hidden** and appears on selection. With nothing selected it was
  twelve en dashes under a header, costing a screenful of sidebar height.

Evidence: `docs/screenshots/sidebar-process/` (before/after pairs), documented in
`docs/features/prepare/process-settings-sidebar.md`. The 3D canvas starts at **x=348** before and
**x=461** after; `Object manipulation` is absent from `press.py controls` until something is selected.

> [!IMPORTANT]
> **Two of the reported symptoms are NOT fixed and were not reproduced.** See §7 item 0d.

**Watch out — two shadowing traps in `Plater.cpp` cost two build cycles here.** `Plater::priv::priv`
takes a parameter named **`q`** that shadows the member `Plater *q`, and the AUI block declares a
local `auto &sidebar` that shadows the member `Sidebar *sidebar`. A lambda in that scope must reach
both through `this->`, or you get `C3493: cannot be implicitly captured`.

**Also worth knowing:** `press.py controls` only enumerates *labelled* children, so custom-drawn
controls (the `Global`/`Objects` `SwitchButton`, search-field placeholders) never appear — their
absence from that list is not evidence they are missing. Crop the capture instead.

---

## 6.95 READ FIRST IF YOU ARE ON THE MACHINE WITH THE PRINTER

The 2026-07-30 session could not reproduce the reported crash **because this build host has no
printer bound and no network plugin**, and every strong suspect it found lives in code that only
runs when those exist. If you are the agent on the user's other machine, you can settle in ten
minutes what cost that session a day.

**Collect these, in this order:**

1. **`crash_*.log`.** The crash reporter was disabled three ways and is now merged and CI-green
   (`e445d1a19`). After the next crash, get
   `%APPDATA%\BambuStudio\log\crash_*.log` (release build) or
   `%APPDATA%\BambuStudioInternal\log\crash_*.log` (internal build). It carries the exception code,
   registers, loaded modules and a **call stack**. This single file replaces all the guesswork below.
2. **Which binary.** Installed release (which `md3-v*` tag?) or a local build? A release installer
   uses data dir `BambuStudio`; an internal build uses `BambuStudioInternal`. The 07-30 session
   found **no logs at all** on the days the user reported crashing, which is why it suspects the
   crashes happen on a different machine or build than the one it could test.
3. **Network plugin + sign-in state.** Help ▸ check the plugin, and whether the user is signed in.
   This matters more than it sounds — see below.

**The leading theory, and what makes it testable there:**

`GUI_App::getAgent()` returns `m_agent`, which is **only ever constructed under
`if (create_network_agent)`**. If the network plugin fails to load, it is null for the *entire
session*. A sweep of all 155 `getAgent()` call sites found **8 that dereferenced it unchecked**, all
in device/media/model-mall code — the live-view camera URL, the go-live camera URL (on the HTTP
server thread), LAN bind detect, and the model-rating flow. Two run on non-UI threads, where a null
dereference is an access violation with no handler and nothing in the log. Fixed in `4e31b2e6d`
and `7e1ebbf28`; the audit now reports zero unguarded.

Every one of those needs a **bound printer** to reach, which is exactly why a host with none sails
past them. The user's config has a `Bambu Lab X1 Carbon`.

The same null agent is also why the Ink/Device tabs read **"No Data"** — that string is the Filament
Manager's empty state in the DeviceWeb locales (`en.json:59`, `SpoolTable.tsx:269`), rendered when
there is no agent. **One root cause would explain both reported symptoms.** Confirming the plugin
state is therefore the highest-value single check on that machine.

> [!WARNING]
> **Do not report any of this as "the crash is fixed" without a stack trace or a reproduction.**
> This session already had to withdraw one reachability claim (§7 item 0d) for being reasoned
> rather than measured, and §5.3 records an earlier severity claim withdrawn for the same reason.
> The fixes are real; their connection to the user's specific crash is not established.

> [!NOTE]
> **Build state:** commits from `95fd064c0` through `4e31b2e6d` were pushed with local build
> verification **incomplete** — the local rebuild was stopped in favour of CI at the user's
> instruction, after a CMake change forced a full libslic3r rebuild. Confirm the CI runs on master
> from 2026-07-31 are green before building on top of them. Touched: `Plater.cpp`, `GUI_App.cpp`,
> `MediaPlayCtrl.cpp`, `HttpServer.cpp`, `ReleaseNote.cpp`, `StatusPanel.cpp`.

---

## 7. What to do next

0d. **THE CRASH ITSELF IS STILL OPEN — start here.** It was not reproduced, so it is not fixed.
   Two of the three things reported around it *are* addressed: the app no longer refuses to reopen
   afterwards (`bbcf1630b`, below), and a crash will finally leave a stack trace once
   the crash reporter is merged and green. The crash itself has not been found. The user
   reported, in their words: *"it keeps crashing … when opening model or changing a lot of settings
   at the same time"*, *"when it crashes it refuses to open until i open it a few times"*, and
   *"switching tabs do not work and say model has no data"*.

   **Why there was never any evidence — this is the actionable finding.** The crash reporter exists
   in this tree and was switched off in *three independent ways*:
   - `SET_DEFULTER_HANDLER()` commented out in `bambustu_main()` (`src/BambuStudio.cpp`), for both
     release and internal builds;
   - `CBaseException::set_log_folder(data_dir())` commented out (`GUI_App.cpp`), so the filter had
     nowhere to write even if installed;
   - `src/BaseException.cpp` and `src/StackWalker.cpp` were **in the tree but compiled by no
     target**, so uncommenting either line alone only earns a link error.

   That is why a crash left no dump, no stack and no marker: the process simply stops mid-line,
   which is indistinguishable from being killed.

   > [!IMPORTANT]
   > **All three are now enabled and MERGED** (`e445d1a19`). The work went to a branch first
   > precisely because those legacy files had never been compiled here; branch CI run
   > `30589807507` came back **green** (built, linked, release published), so the merge rests on
   > evidence. **A crash now writes `<data_dir>/log/crash_<when>_<n>.log`** with the exception
   > code, registers, loaded modules and a call stack. It does **not** stop the crash — it makes
   > the next one diagnosable. **Ask the user for that file.**

   **What was already ruled out here (do not redo):**
   - Opening `cube.stl`, slicing, and Preview all work. **32 tab switches** across
     Prepare/Preview/Device: clean. **10 rounds** of advanced/simple flips plus every segment
     (Quality/Strength/Support/Others): clean. **12 modal open/close cycles** (`Version history`)
     with a model loaded, to fire the sidebar's 250 ms timer inside nested modal event loops:
     clean. `procdump -e -ma -w` attached throughout produced **no dump**, and both app instances
     stayed alive every time.
   - Racing the **background slicing worker** against config changes (8 rounds of Slice-plate
     followed immediately by category switches, no wait): clean.
   - Loading a **dual-filament 3MF** (`resources/calib/pressure_advance/auto_pa_line_dual.3mf`) —
     chosen because it forces a filament-count change *and* a whole-config apply at once, the
     closest thing to "changing a lot of settings at the same time": clean.
   - Testing constraint worth knowing: **this box supports only two concurrent app instances.** A
     third dies pre-log at the GL gate (`bs-out.txt` empty, no studio log, no process) because two
     llvmpipe contexts already exhaust software GL here. `driver.py open` spawns an instance, so
     with two already up it silently fails. That is a local resource limit, **not** an app defect —
     do not chase it. `single_instance` is `false` in this config, so it is not the instance check
     either.
   - **A real defect was found here by inspection and fixed** (`e897d6b3b`), though it is not
     proven to be *the* crash. `refresh_process_card()` runs off the 250 ms `m_manip_timer`, and
     every `ShowModal()` spins a nested event loop in which that timer keeps firing — so the
     function re-enters. Its `process_card_refreshing` flag (which tells the field handlers "this
     value came from the config, not the user") was set true on entry and cleared
     **unconditionally** on exit with no re-entrancy check. A nested tick therefore cleared the
     flag while the outer pass was still assigning values, so every remaining
     `SetValue()`/`SetSelection()` in that outer pass was treated as a **user edit** →
     `tab->load_config()` wrote settings nobody touched → that raised another config change → which
     scheduled another refresh. Phantom writes plus a self-feeding loop, and the window it needs is
     "a modal is open while settings are being applied" — i.e. both reported triggers. Now it bails
     out when a refresh is already in flight and restores the flag via RAII; the timer body takes
     one tick at a time.
   - **A genuine out-of-bounds crash WAS found and fixed on the model-load path** (`95fd064c0`).
     `Sidebar::on_filament_count_change()` did `choices[0]->GetDropDown().Invalidate()` whenever
     `num_physical == 1`, without checking `choices` was non-empty. With mixed filaments that
     matters: `physical_indices` collects only non-mixed slots, so `num_physical` is **0** when
     every slot is mixed; the tail of the same function then calls
     `remove_unused_filament_combos(num_physical)`, which pops `combos_filament` with **no floor of
     one** and at 0 empties it outright. The next call in with a single physical filament clears
     the `num_physical == choices.size()` early-out (0 != 1), reaches that line, and reads `[0]` of
     an empty vector — a garbage pointer dereferenced immediately by `->GetDropDown()`. In Release
     that is an access violation **on project load**, which is exactly when filament counts change.
     Now guarded with `!choices.empty()`.
     > [!WARNING]
     > **A reachability claim was withdrawn — read this before citing the fix.** It was first
     > written up as reachable through ordinary filament editing, via
     > `on_filaments_delete()` → `remove_unused_filament_combos(size - 1)` emptying the vector when
     > the last filament is deleted. **That is wrong.** `Sidebar::delete_filament()` returns early
     > on `combos_filament.size() <= 1` (Plater.cpp:5470), so the physical filaments cannot be
     > deleted down to zero. And `add_custom_filament()` appends a mixed slot at
     > `new_idx == total`, so adding mixed filaments never converts the existing physical ones —
     > `num_physical >= 1` always holds through the UI. Reasoned, not measured, and measuring it
     > did not support it. Same failure mode as the withdrawn sentinel claim in §5.3.
     >
     > What survives: this is a **latent** out-of-bounds worth guarding, not a demonstrated
     > user-facing crash. The one route not closed off is a project whose `filament_is_mixed` marks
     > every slot mixed — `check_mixed_filament_integrity()` only *flags* such slots as broken, it
     > does not refuse them, so a hand-edited or corrupt 3MF still reaches
     > `on_filament_count_change()` with `num_physical == 0`. Unverified.

     Pinned by `tests/sidebar_filament_combos/` (`a81a00fe0`), which asserts the guard, the call-site
     count, and that `remove_unused_filament_combos()` still has no floor of one. **Mutation-checked
     for real:** removing the guard fails the contract, restoring it passes.
   - Audited and clean in the same area: `update_filament_row_badges()`,
     `update_mixed_filament_list()` (all parallel-vector reads are size-checked), and the
     `combos_filament[0]` in the ctor (a `push_back` precedes it).
   - None of the above is *proven* to be the user's crash — it was found by auditing, not by
     reproducing. Do not close the crash on it; do ask for a `crash_*.log` now that one gets written.
   - No stale `wxSingleInstanceChecker` lock in `<data_dir>\cache\` and no zombie `bambu-studio.exe`
     after a run, so the "refuses to open" symptom did not reproduce either.
   - Log truncation is **not** proof of a crash: `driver.py stop` kills the process and truncates
     the buffered log identically. Six of eight older logs end mid-line for that reason. The
     2026-07-28 20:12 log that ends inside `_save_model_to_file` is a **27-second** session, which
     fits a kill far better than a crash.

   **Code paths audited and cleared (do not re-audit these):**
   - `blend_color_multi()` (`FilamentMixer.cpp:115`) and `blend_mixed_color()` (`Plater.cpp`) —
     the parallel colour/ratio vectors are bounds-guarded on both sides.
   - `has_restore_data()` (`bbs_3mf.cpp:9674`) — already hardened by the earlier session (§5.3):
     `load_string_file()` is inside the `try`, empty process names never compare equal, and pid
     reuse is handled. Not a candidate any more.
   - `Sidebar::on_filament_count_change()` / `update_mixed_filament_list()` — `physical_indices[i]`
     is bounded by `num_physical`, and the mixed-filament option reads are all size-checked.

   **The strongest untested lead:** `%APPDATA%\BambuStudioInternal\log\` holds **no logs at all from
   2026-07-29 or 07-30** despite the user hitting crashes on those days. Either they are running a
   *different* build, or it dies before the log opens (`instance_check()` runs before `wxEntry()`
   and before boost log is initialised — an early exit there produces exactly "won't open, no
   log"). **Establish which binary they actually run before anything else.** Note a release
   installer uses data dir `BambuStudio`, not `BambuStudioInternal` — and no plain `BambuStudio`
   dir exists on this host, so the reported crashes probably did not happen on this machine.

   **The "refuses to open" half IS fixed** (`bbcf1630b`, on master, CI running at session end).
   `instance_check()` discarded `send_message()`'s return value and returned `true` — terminate —
   regardless. So when the single-instance mutex is held by something that cannot answer (a process
   wedged mid-crash, one still starting, one already tearing its windows down), the launch found no
   window, handed off to nobody, and **exited anyway**. Every attempt did that until the stale
   holder released the mutex: exactly *"try it a few times and eventually it opens"*. And because
   this runs before `wxEntry()` and before boost log exists, it left **no log entry at all**, which
   also explains the missing logs above. Now the hand-off decides: if nothing took it, the instance
   starts normally and logs why. The bare blocking `SendMessage(WM_COPYDATA)` — which hangs startup
   forever against a wedged instance, same silent non-start by a different route — is now
   `SendMessageTimeout` (`SMTO_ABORTIFHUNG`, 5 s), and `l_bambu_studio_hwnd` is cleared before each
   scan so a handle from a previous enumeration can never be messaged.

   > [!NOTE]
   > That fix was pushed with **local build verification incomplete** (the branch switch invalidated
   > the CMake cache and forced a full libslic3r rebuild, which was stopped in favour of CI). It is
   > a single self-contained `.cpp` change using Win32 calls already present in that file. Confirm
   > run `30593749021` is green.

   The re-entrancy guard added to `update_sidebar_scroll_body()` is a **defensive** fix for a
   plausible recursion (`SetVirtualSize` → scrollbar → `EVT_SIZE` → repeat, which both reported
   triggers would cross). It is **not** a confirmed crash fix and must not be written up as one.

   **"Model has no data" — FOUND, and it is not a crash.** The earlier "no such string exists"
   note was wrong because it only searched C++ and the native `.po` catalogs. The tabs the user
   says "do not work" (Ink / Device / Project) are **WebView2 surfaces**, so the string lives in
   the DeviceWeb locales:
   - `"No Data"` — `device_page/locales/en.json:59`, rendered by
     `src/features/filament-manager/SpoolTable.tsx:269`
   - `"Not signed in — no data available"` — `en.json:164`, rendered by
     `FilamentManagerPage.tsx:566`

   Both are the **empty state of the Filament Manager**, shown when there is no signed-in account
   or no network agent. This host's log shows exactly why:
   `NetworkAgent::initialize_network_module ... can not Load Library` → `unload_network_module` →
   `WebViewPanel::ShowNetpluginTip: bValid=0` → `no plugins currently`. So "switching tabs doesn't
   work and says no data" is **the network plugin not being installed / not signed in**, a separate
   issue from the crash. Confirm with the user whether they are signed in and whether the network
   plugin installed, before treating it as a defect.

   **A null-deref found while reading that path and fixed** (`7e1ebbf28`): `sLocalBindFunc()` did
   `wxGetApp().getAgent()->bind_detect(...)` with no null check. Its caller `InnerLoad()` validates
   the agent, then spawns this onto a `boost::thread` — so the check and the use are on different
   threads at different times. `m_agent` is deleted and nulled during teardown, and is only ever
   constructed under `if (create_network_agent)`, so it stays **null for the whole session whenever
   the network plugin fails to load** — the state this host runs in. A null deref on a background
   thread is an access violation with no handler and nothing useful in the log. Note this path only
   runs for users with a **stored `user_access_dev_ip` + `user_access_code`** (i.e. a previously
   LAN-bound printer), which is a plausible reason it never fires on this box and might on the
   user's. Still unproven as their crash.

0e. **The Pages dim-sum surprise is implemented; native-app and release coverage still need a fresh
   inventory.** The static site now performs one fresh 10% draw on eligible repeat visits, names the
   dish in English and Traditional Chinese, and loads only a published `catalog-v1` release photo
   from `Ding-Ding-Projects/dim-sum-photos` with no referrer. It never appears on first run, never
   blocks startup or steals focus, auto-dismisses, has no opt-out, and removes the retired stored
   opt-out during migration. Do not restore repository-bundled or generated consumer images.



**Pages/site work owed (see §5.0 and §5.0.1):**

0. ~~Confirm the `release` → dispatch path~~ — **done**, proven by `md3-v62` (§5.0.1). Nothing in
   the Pages workflow is unproven now. Red release runs from tags older than `5340bd466` are the
   pre-fix queue draining, not regressions; check the tag's commit before reacting.
0b. **`README.md` and `ROADMAP.md` still describe the renamed native screens by their old labels**
   (`Filament` cards, `AMS` dialogs, the wizard's filament page). The native UI, DeviceWeb, the
   prototype, the site and the design system have all moved to ink / Ink Dispenser; those two files
   have not, so they document a UI that no longer exists. Judge each line — `FilamentPicker` is a
   class name and stays, and completed ROADMAP history should not be retroactively rewritten.
0c. The published UI kit loads React and Babel from **unpkg.com**, so it makes third-party requests
   and renders nothing if that CDN is blocked — unlike every other page on the site. A separate
   session was started for this.

Items 1 and 2 of the previous list are **done** (see §5.4). What remains, in priority order:

1. **Native captures are still owed for everything changed on 2026-07-28.** The GUI build is
   clean and the app runs, but almost none of the reskinned surfaces have been photographed.
   Highest value first, all through `.claude/skills/run-bambustudio/`:
   the **fan control popup** (the biggest single reskin, and its toggles are now real controls —
   verify they take focus), the **Slice/Print dropdowns** (`SideButton` defaults + `SideMenuPopup`
   surface), the **measurement gizmo chips in dark mode**, and the **2D bed preview in dark mode**
   — that last one has an explicit open question recorded in `2DBed.cpp:88-100`: the slab sits at
   1.05:1 against its backdrop by arithmetic, and the fix that raises it costs grid contrast. A
   capture is the only thing that settles it.
2. **Re-do the Smart Home volume slider conversion.** It was reverted because `Slider` could not
   be reached by Tab and exposed no screen-reader role. Both are fixed now (`2283f5dc8`), so the
   swap is safe — but `tests/home_assistant/home_assistant_ui_performance_contract.cmake:86`
   anchors on the literal string `m_volume->Bind(wxEVT_SLIDER`, so that contract must be updated
   in the same change or CI goes red. Keep what it is really asserting: that volume dispatch
   happens inside the debounce callback, not before the slider hook.
3. **Finish `gizmo-rail-svg-icons`** (register row remains **partial** until native evidence).
   The conservative closure overlay is now present in the working tree: 34 existing SVG resource
   keys have MD3-token artwork, with no C++ or behavior change. Static inventory/XML/palette/
   geometry/source-link checks pass via `scripts/validate_md3_gizmo_assets.py`; Windows build,
   light/dark/DPI runtime captures, operation checks, and the two bounded investigations remain
   outstanding. Do not mark the row done from static review alone; use
   `CODEX_HANDOFF_BAMBUSTUDIO_MD3.md` and `ACCEPTANCE_MATRIX_BAMBUSTUDIO_MD3.md`.
4. **Issue #24 — 8 verified `ui-md3` defects** (4 accessibility, 1 clipping, 3 search/regex).
   Fixed in `8f4dba64e` (recorded above); nothing left here.
5. **Verify and deliver "Add my printers to Home Assistant"** (issue #16) — see §7.1.
6. **Issue #15 is waiting on the user**, not on you: whether app-data secrets are redacted,
   committed with disclosure, or encrypted. Do not start it by guessing.

### 7.0 Two traps this session paid for — do not repeat them

- **Do not edit source files while an audit or review agent is reading them.** Three verifiers
  reported findings as "refuted — this code does not exist" when what had actually happened was
  that the fix landed mid-audit. The verdicts were worthless and the time was wasted.
- **A green patch is not a correct patch.** Of eleven fixes, four passed compilation and failed
  adversarial review — one of them *introducing* a dark-mode regression while fixing a contrast
  bug (a white error link brightened to `y=1.1`, which `IM_COL32` packed with no clamp so the
  carry landed in blue and painted the underline magenta). Wave B repeated the pattern: a
  conversion added `overflow: hidden` to a compressible flex item, i.e. introduced a clipping
  defect inside a task whose entire purpose was removing them. **Review every patch, including
  the ones that compile.**

### 7.1 Item 3 in detail — Home Assistant printer handover (IMPLEMENTED; VERIFICATION PENDING)

**Current boundary:** the code, focused tests, cross-host probe, documentation, localization source,
and Windows workflow wiring are complete. The focused Release targets are built and green; the full
Release GUI build and English native 720×760/520×480 clipping review are also complete. Native
bilingual capture, live Home Assistant paths, and physical-printer success remain acceptance
conditions. Remote publication and hosted Pages are verified; Windows CI/release evidence is tracked
separately in issue #16 because this record must not predict a running job. Do not call the feature fully
runtime-verified, shipped, or issue-complete until every applicable boundary has observed evidence.

The companion
[`Ding-Ding-Projects/ha-bambulab`](https://github.com/Ding-Ding-Projects/ha-bambulab) now pins
Home Assistant 2025.1.4 plus its matching fixture package. Its canonical Ubuntu workflow passes
**93/93** in 3.36 seconds at
[run 30359258358](https://github.com/Ding-Ding-Projects/ha-bambulab/actions/runs/30359258358),
and published the tested root-content
[`v3.0.7` HACS package](https://github.com/Ding-Ding-Projects/ha-bambulab/releases/tag/v3.0.7).
Hassfest is green. The separate HACS repository validator remains red because neither fork nor
upstream declares a license; choosing terms requires owner authority and is tracked in
[companion issue #1](https://github.com/Ding-Ding-Projects/ha-bambulab/issues/1). Live Home
Assistant/physical-printer verification remains pending.

**Implemented Path B — explicit service call with a Home Assistant long-lived token:**

- `SmartHomeDialog` collects accessible printers from `get_local_machinelist()` first and
  `get_user_machinelist()` second, deduped by serial. Inclusion requires access rights, serial, LAN
  address, and access code.
- The visible **Add my printers to Home Assistant** action discloses the exact fields being copied
  and states that access codes are credentials. The decision dialog uses **No** as its default.
- `HomeAssistant::add_printers()` posts each printer to
  `POST /api/services/bambu_lab/add_printer` with
  `{serial, host, access_code[, name]}` and reports processed/failed request counts on the UI thread
  (a 2xx may be an idempotent already-configured result). One import remains single-flight, but its
  requests run in four-wide waves; 32 dead endpoints therefore consume at most eight 30-second
  timeout waves instead of about 16 minutes of serial waiting.
- Progress and results use non-blocking notifications with dialog-status fallback. Failures expose
  the serial and HTTP status but never echo a response body that may contain credentials.
- Every Home Assistant bearer request now goes through `HomeAssistantTransportPolicy`: HTTPS is
  accepted; HTTP is accepted only for localhost or an explicit IPv4 loopback. Clear-text LAN HTTP,
  malformed URLs, unsupported schemes, and URL user information are rejected before networking.
  These requests also disable redirects and libcurl verbose tracing so credentials cannot be
  replayed by a redirect or printed in a protocol trace.

**Implemented Path A — temporary local discovery without a Home Assistant long-lived token:**

- **Share for discovery for 5 minutes (no Home Assistant token)** is off by default, never
  persisted, starts only through the user's toggle, and automatically turns itself off after five
  minutes.
- Every sharing window gets a fresh URL-safe capability with more than 240 random bits.
- `HomeAssistantSharingService` binds `GET /bambustudio/printers` to the RFC1918/shared IPv4 address
  on the ordinary default route (not a multicast-preferred host-only virtual adapter) and an
  operating-system-selected port, then advertises
  `_bambu-slicer._tcp.local.` PTR/SRV/TXT/A records. TXT contains `pairing` and `name`.
- The service resolves the real prefix length for that interface and answers mDNS only for usable
  senders on the exact advertised link. Network, broadcast, public, loopback, and link-local
  senders are rejected. Query admission is burst eight/refill one per second before allocation;
  replies are deduplicated, queued to eight, and paced 50 ms apart.
- The HTTP endpoint requires exactly one matching Bearer header before it asks for printer data.
  It caps header bytes, target length, timeout, concurrent sessions, response size, printer count,
  and field lengths; strips unknown fields; uses no-store/nosniff/close headers; and returns generic
  errors without reflecting sensitive values.
- Turning the toggle off, closing the dialog, reaching the five-minute expiry, or destroying the
  service closes sessions, stops serving, sends a zero-TTL mDNS goodbye, and discards the pairing
  capability.
- This path is clear-text LAN HTTP. The pairing capability is visible in mDNS to the broadcast
  domain, so the UI/docs instruct users to use a trusted LAN and keep the window brief. It is not a
  claim of encrypted transfer.

**Local build, native UI, and focused verification completed on 2026-07-28:**

- The Windows SDK 10.0.26100.0 Release build completed `home_assistant_tests` and
  `home_assistant_sharing_probe`. The test binary passed **30 cases / 267 assertions**, and all five
  `home_assistant_*` CTest entries passed.
- The full `BambuStudio_app_gui` Release build exited 0 after **3,387 seconds**; its first no-change
  rebuild exited 0 in **8.3 seconds**. After the clipping build described below, the final nonvisual
  import-scheduling and cancellation-cleanup changes compiled and linked in **214.808 seconds**; the
  final no-change rebuild exited 0 in **8.544 seconds**. The resulting DLL is 151,299,584 bytes,
  timestamped `2026-07-28 08:15:46 -04:00`, with SHA-256
  `41BB1BFC754E3184C5908E2145A93E3640D3866E59380F32EEFF7A76F418E972`.
- Lowlevel MCP headless review at 720×760 and the declared 520×480 minimum found a real clipping
  defect: `make_responsive_action` forced text actions such as **Close** and the media controls
  into 44-DIP widths. After removing that shrink, `SmartHomeDialog.cpp` rebuilt and the DLL linked
  successfully in **141 seconds**; a no-change build exited 0 in **8.0 seconds**. The two primary
  corrected captures were recaptured from the final `41BB1B…` DLL. The media-action close-up uses
  the preceding `EBF646…` DLL; the later build changes only printer-import scheduling and
  alert-light cancellation cleanup, not `SmartHomeDialog` or `MsgDialog` layout.
- Genuine before/after evidence lives under `docs/screenshots/smart-home/`:
  `dialog-720x760-before-text-action-fix.png`,
  `dialog-720x760-after-text-action-fix.png`,
  `dialog-520x480-before-text-action-fix.png`,
  `dialog-520x480-after-text-action-fix.png`, and
  `dialog-520x480-media-actions-after-fix.png`. The corrected **Close** and media actions remain
  readable at both reviewed sizes. These captures are English; bilingual native capture remains
  pending.
- On the GPU-less Mesa llvmpipe headless host, cold first-run launch took **37.427 seconds** and a
  subsequent launch took **32.339 seconds**. These are environment observations, not production
  benchmarks. The app remained responsive with no hang at about 523 MB after 13.74 minutes and
  about 549 MB after 6.26 minutes; the latter observation included three incidental Version
  History windows.
- `home_assistant_sharing_probe` runs the production service with a synthetic TEST-NET printer for
  second-host mDNS/HTTP verification without printing its token or payload. A second LAN host
  observed PTR/SRV/TXT/A, completed one authenticated bounded fetch, and observed the zero-TTL
  goodbye.
- That pass caught a real false-LAN selection: the multicast route preferred a host-only WSL
  adapter. Auto-detection now follows the ordinary default route, while the multicast flood test
  correctly sends real multicast rather than nondeterministic unicast into a shared Windows port.
- The Cantonese catalog check passed 718 entries, the static Pages/i18n/clipping suite passed 21/21,
  and the browser Pages matrix passed all 156 combinations of 13 physical widths, four zoom levels,
  and three language modes. Template assembly is synchronized. Native bilingual Smart Home capture
  remains pending.
- Performance bounds now include a 4 MiB entity-state body, at most four query domains, 512 parsed
  backend entities, 256 rendered matches, and persisted-list inspection capped at 256 segments,
  64 KiB, and 256 bytes per value with at most 32 active unique entries. Path B imports at most four
  printers concurrently, so the 32-printer cap takes no more than eight timeout waves. A failed
  two-attempt light restore retains its generation-specific recovery scene rather than deleting it;
  cancellation after scene creation but before a flash deletes the unused scene, and the focused
  regression records the exact create/delete sequence and shutdown timeout.
- `.github/workflows/build_bambu.yml` builds both targets and includes `home_assistant_tests` in the
  maintained CTest gate.
- `docs/features/windows/smart-home.md` is the user/maintainer behavior and security guide.
  `docs/features/api/home-assistant-printer-discovery.md` plus focused and master Postman
  collections document the transient endpoint.

**Do this next, in order:**

1. Capture the native bilingual Smart home dialog with `.claude/skills/run-bambustudio/` through
   Lowlevel MCP headless mode. Check the wrapped “don't show again” footer, stacked actions,
   credential disclosure, No-default confirmation, transport rejection, sharing status, keyboard
   reachability, focus, and clipping.
2. Verify Path B end-to-end against a real Home Assistant with `bambu_lab:` configured. Never place
   a real token or access code in a command line, log, screenshot, issue, Discussion, or Git.
3. Verify Home Assistant's real Path A confirmation card. Cross-host PTR/SRV/TXT/A discovery,
   authenticated fetch, and goodbye are already observed; the synthetic probe is not a real-printer
   import.
4. Verify a physical-printer success path when hardware is available; do not substitute the
   synthetic TEST-NET transport probe for that result.
5. Update `ha-bambulab/docs/verification.md` only with observed evidence. Ensure both repositories'
   remote default branches contain the exact verified commits, post the native screenshot and
   evidence to issue #16, record the observed hosted CI/release verdict there, and close #16 only
   after every acceptance condition is proven.

**Definition of done for issue #16:** the Path B button works end-to-end against a real Home
Assistant and physical printer; Path A's production service is observed across hosts and produces
the companion integration's real discovery card; native UI screenshots are posted to the issue;
both repositories are pushed; hosted checks have an honest recorded state; and no credential
appears in any retained artifact.

---

## 8. Rules this repo is run by (do not skip)

- **An auto-commit daemon runs on this machine.** It periodically commits *all* uncommitted
  changes in this repo and pushes `master`. Never leave half-finished work in the tree expecting
  to commit it later with a clean message. Commit deliberately and promptly.
- **Never claim a build or CI run succeeded before it reports.** Check the log, check the job
  list, and say "running" when it is running.
- **Screenshot evidence must be genuine**: from the real built binary, through the project's own
  capture harness. Never a mockup, never a different surface passed off as the fixed one.
- Commit messages are **bilingual**: concise English subject, playful Hong Kong Cantonese in the
  body.
- Every user-facing surface must follow Material Design 3, provide the three language modes
  (English / Cantonese / bilingual), use non-blocking toasts for anything informational, and
  route every search bar through the shared regex builder. See `docs/features/` for per-feature
  documentation and `.claude/skills/` for tooling.

---

## 9. Where documentation lives

- `docs/features/README.md` — index of categorized feature docs.
- `docs/features/windows/windows-only-platform.md` — the Windows-only policy in detail.
- `docs/features/workspace/project-version-history.md` — the Git-backed history feature,
  including the crash-backup preservation behaviour described in §5.3.
- `docs/features/pages/README.md` — the published GitHub Pages site: tabs, language modes and
  funny levels, the regex builder, the changelog viewer, and the current 447-case layout gate.
- `docs/screenshots/README.md` — the screenshot matrix index.
- `docs/screenshots/pages/README.md` — captures of the published site, and how to retake them.
- `.claude/skills/run-bambustudio/SKILL.md` — how to run and drive the app. **Read this before
  trying to test anything in the UI.**

---

## 10. One-click local Windows installer build

`OneClickBuildInstaller.cmd` now provides the local bootstrap → dependencies → Release app →
payload → verified Mesa fallback → SBOM → NSIS → SHA-256 path. Its implementation is
`scripts/windows/Invoke-OneClickBuild.ps1`, its static contract test is
`scripts/ci/Test-OneClickBuild.ps1`, and its operator guide is
`docs/features/releases/windows-one-click-build.md`. The installer remains unsigned and is launched
only when the caller explicitly supplies `-Install`.

---

## 11. `wgtMsgPanel` LinkLabel build repair (2026-09-02)

### Scope and root cause

The `c2d7d36c7d455b7ca5088b617708e0294ac61721` control-conversion commit changed
`wgtMsgPanelItem::m_wiki_link` from `wxHyperlinkCtrl*` to `LinkLabel*`, but
`src/slic3r/GUI/DeviceTab/wgtMsgPanel.h` did not include or declare `LinkLabel`. MSVC first stopped
at line 41 with `error C2143: syntax error: missing ';' before '*'`; the later undeclared-member
diagnostics were a cascade.

### Landed repair

- `1a855ea0d1adbb04d324a31ff9ba9c402e7d098b` replaces the obsolete wx hyperlink include with
  `slic3r/GUI/Widgets/LinkLabel.hpp` and adds a focused source contract.
- `48e9378cd071c34302c8b4333de392a3ca8c5c15` makes that contract require the owning include as
  the first nonblank directive after `#pragma once`, before the converted member. Read-only break
  probes verified that a late include and an include inside `#if 0` both fail the contract.
- `node --test ui-md3/tests/md3-conversion-contracts.test.mjs` passed 12 tests with 0 failures.
  Before the source repair, the new focused test failed as intended (11 passed, 1 failed).

### Hosted verification and release

- Run [`33695532981`](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/33695532981)
  succeeded for the source repair and published immutable release
  [`md3-v100`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v100).
- Final-tip run [`33696115604`](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/33696115604)
  succeeded at `48e9378cd071c34302c8b4333de392a3ca8c5c15` and published immutable, non-draft,
  non-prerelease release
  [`md3-v101`](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v101),
  **Bambu Studio MD3 v101, Beancurd Skin Roll 腐皮卷**.
- The final workflow recorded `2026-09-02T23:39:52Z` to `2026-09-03T01:38:56Z`, duration
  `02:59:04`. All five release-asset endpoints returned HTTP 200 with their expected filenames and
  content lengths. `Setup.exe` is intentionally unsigned.

### Public records and remaining work

- Issue [#28](https://github.com/Ding-Ding-Projects/BambuStudio/issues/28) contains the start,
  diagnosis, red-to-green proof, commits, workflow evidence, release inventory, and finished
  handoff; it is closed as completed.
- Discussion [#29](https://github.com/Ding-Ding-Projects/BambuStudio/discussions/29) is the rolling
  progress record. Announcement [#30](https://github.com/Ding-Ding-Projects/BambuStudio/discussions/30)
  records the v101 release.
- This was a compiler-only repair with no visible application state, so no screenshot applied.
  The separate light and dark capture matrix for the converted controls remains open in
  `ROADMAP.md` and the parity register.
- The pre-existing Home Assistant issue #16 remains separate and unchanged.

## 12. Every element Material Design 3, every clipping defect fixed (2026-09-05/06)

### What landed

- Own CMake pipeline behind `build.bat` (`scripts/windows/Invoke-OneClickBuild.ps1`); the upstream
  `build_win.bat` is retired. Thirteen attempts on this host: 1 to 5 were bootstrap defects in the
  script (all fixed in-tree), 6 and 7 built the unmodified baseline, 8 and 10 to 13 built the
  converted tree, 9 went red on one missing `wx/glcanvas.h` include in `LayoutProbe.cpp`.
  Configure runs only when the CMake cache is missing or `BAMBU_RECONFIGURE=1`, because
  `libslic3r/CMakeLists.txt` stamps the build time into a generated header and any configure is a
  full recompile.
- Stock control conversions: 548 `wxStaticText` to kit `Label`, 7 `wxRadioButton` to
  `LabeledRadioButton` + `RadioGroup`, multi-line `wxTextCtrl` to `TextArea`, `wxListBox` to
  `ListBox`, 11 `wxBitmapButton` to icon `Button` / `RadioBox`, static-bitmap triage closed,
  `Button` Material by default, 207 legacy palette runs to variants. Eight compile defects from the
  merge fixed in `68b0107da`, `df80dba36`, `cc6affdc1`, `bbc9db5cf`.
- Runtime layout probe (`src/slic3r/GUI/LayoutProbe.{hpp,cpp}`, gated on `BAMBU_LAYOUT_PROBE`,
  triggered by `WM_COPYDATA` dwData 2 from `scripts/md3/send-layout-probe.py`, which must itself run
  on the hidden desktop). Records carry `on_screen` and the canvas emits `gl_item` rectangles for
  the scene toolbar and gizmo rail (`GLCanvas3D::get_toolbar_item_rects()`). Reader:
  `ui-md3/tests/layout-probe-report.mjs`.
- Clipping inventory `docs/features/design-system/clipping-inventory.md`, rows CJ-001..CJ-010,
  guarded by `ui-md3/tests/clipping-inventory.test.mjs`. Verified from real captures: CJ-005
  (starvation class), CJ-006 (Device placeholder heading, CSS), CJ-007 (split-button chevrons),
  CJ-008 (ink swatch badge regression from the sweep itself), CJ-009 (Home caption bar stuck at
  787 px: `wxAuiToolBar::Realize` resizes to content unless `wxAUI_TB_NO_AUTORESIZE`; both
  `BBLTopbar` constructors now pass it), CJ-010 (the preset combo's stock cog on the Printer card,
  shown at zero width outside every sizer; hidden). CJ-001..004 are the high-DPI rows: fixed and
  guarded, unverifiable on this 96 dpi host.
- CJ-011 (`baabd4e17`): every kit `SearchField` painted its 44 px regex and builder buttons over the
  44 px pill's outline and reserved an empty clear slot; buttons are 40 px and the clear slot is
  reserved only while shown. CJ-012 (`3f4d8ffeb`, verified on attempt 23): with Advanced settings
  open every sidebar row was laid out 1271 px wide inside a 479 px scroller behind a horizontal
  scrollbar. `wxBoxSizer::CalcMin` scales the largest proportional minimum by the total
  proportion, and the ParamsPanel header had its title at proportion 1 (56 px) beside stretch
  spacers of 2, 1 and 12 (56 x 16 + fixed = 1271); `update_sidebar_scroll_body` honours the content
  minimum as the virtual width. The header now has a fixed title and one stretch spacer. Rule for
  the next reader: a proportional item with a minimum next to stretch spacers inflates the sizer
  minimum; keep stretch spacers to one, or give the proportional item no minimum.
- Upstream v02.08.02.61 merged (`5a08b703d` on `md3-upstream-merge`, integrated `3886fd482`):
  34 conflicted files, resolved keeping every Material Design 3 surface; Preferences.cpp taken
  whole from this fork (upstream rewrote its layout; its WebView devtools toggle is a follow-up).
  The merge reintroduced four stock controls and one legacy-palette dialog, all converted in
  `5d52a8e53`. Rule: after any upstream merge run `node --test ui-md3/tests/` first; the four
  contracts that went red name the exact sites.
- Update check (`GUI_App::check_new_version`) reads this fork's GitHub releases and compares
  `published_at` with `SLIC3R_BUILD_TIME` (three-hour margin); the Bambu Lab feed and the beta
  channel are no longer consulted. See docs/features/windows/app-updates.md.
- Every process setting is shown by default (`get_mode()` always advanced; header switches and
  the Simple/Advanced flip removed, `67328e94f`).
- Build script: the device_page pnpm steps run under CI=1 (`c127ab158`); without it pnpm waited
  on a terminal for over fifteen minutes in the console-less one-click build.
- GitHub Actions answered HTTP 422 for a dispatch on 2026-09-06; by 2026-09-07 03:38Z it was
  publishing again on every push (correction recorded below). At that time the last hosted run
  (`34006586101`) failed on a `GetLogicalHeight` call removed in `68b0107da`. Releases from here
  are manual: build.bat /s, build-installer.bat /s, then gh release create with the line-count
  table from scripts/ci/Measure-LineCount.ps1 (fixed for cp1252 consoles in `60ed72397`).
- Local hook: .git/hooks/pre-commit piped unquoted filenames into grep; fixed locally with
  `-z | xargs -0` (the hook is not tracked).
- Attempt 27 (`07335a340`, DLL `a0392d4affee9d77`) is the first green build of the merged tree;
  attempts 24 to 26 found the pnpm wedge and eight merge compile slips, each fixed in its own
  commit. Evidence from it: `prepare-full-tree-default--...--after.png` (fresh profile, full tree,
  no Simple/Advanced control), `gizmo-rotate-panel--...--after.png` and `gizmo-move-panel--...--
  after.png` (software-GL route; only the first rail item clicked per launch activates its gizmo,
  so capture one panel per launch). The update dialog cannot be captured until a release newer
  than the running build exists.
- CJ-013 (`92cd7bce7`, verified on attempt 28): the category pill strip overflowed and the settings
  tree lived in a 144 px inner scroller at the default sidebar width. TabCtrl pill mode now flows its
  items onto further rows (relayoutPills) and ParamsPanel::fit_page_to_content sizes the page to
  its content and tells the sidebar, which hosts the tree at proportion 0, so the sidebar body is
  the only scroller. Rule: a scroller inside a scroller is a defect here; measure with the probe
  (page scroller rect vs best) rather than by eye.
- Capture matrix `docs/screenshots/md3-everything/`: 132 before (baseline payload `9e8d005b0`) and
  132 after (attempt 13, `80734696c`) across 12 tuples (en / yue_HK / bilingual x light / dark x
  comfortable / compact), 24 probe dumps per build under `probe/`. Runner
  `scripts/md3/capture-tuple.py`; datadirs from `scripts/md3/prepare-capture-datadirs.py`.
- Full recapture of the 294 tracked screenshots: manifest `docs/screenshots/recapture-manifest.json`
  (recipes from `scripts/md3/fill-recapture-recipes.py`), orchestrator `scripts/md3/recapture.py`,
  report `artifacts/recapture-report.json`. See the manifest's `provenance` for the payload.

### Machine facts learned (corrects §2)

- The host has an NVIDIA RTX 3050; the app runs on the real driver on a hidden desktop. GL canvases
  capture blank through `PrintWindow` on that route; canvas crops need the Mesa pair staged in
  `install-dir/mesa`.
- Only a 96 dpi display exists; 125/150/200% tuples cannot be produced here.
- Cross-desktop rule: `IsWindow`, `SendMessage`, `press_keys` and `resize_window` by handle all fail
  from the visible desktop against a window on a hidden one. Launch the sender or use a background
  `mouse_click`, which does cross.

### Open

- Gizmo rail, scene toolbar and preview overlay register rows still need runtime evidence from the
  Mesa route (crop-gl rows in the recapture manifest).
- Issues #32, #33 and #34 were deleted by an owner (2026-09-05/06); the current handoff record is
  issue #35 (opened 2026-09-07).
- Hosted release from the final tip: md3-v106 "Char Siu Cheung Fun" published 2026-09-07 by hand
  from `a3b121673` (build attempt 30, `BambuStudioMD3-2.8.2106-full.nupkg`, unsigned Setup.exe
  SHA-256 `3b5fe0424ca602deed99c0e39f8f3d77ddab73d4197347a8d14d32222f71db9b`, six assets, download
  verified HTTP 200). Correction: GitHub Actions was enabled again by then and the per-push
  workflow independently published md3-v107 (`a467e28ef`), md3-v108 (`a55930919`), md3-v109
  (`a3b121673`, the same commit as the manual md3-v106) and md3-v110 (`a0902033a`), each with
  package version 2.8.2-build61 because the workflow did not yet pass the release number; that is
  fixed in `5ee2219bc` (the build job derives the highest existing md3-v tag plus one and passes
  `-ReleaseNumber`). That first attempt failed on the hosted runner (`-match` in the new loop
  rewrote `$matches`, so packaging received a tag number); `7a036286c` captures the product
  version first. Hosted run 34154014720 on `7a036286c` is green (02:39:56) and published
  md3-v111 "Big Chicken Bun" with `BambuStudioMD3-2.8.2111-full.nupkg`, the first hosted release
  whose package version carries the release number. The after-capture matrix and line count in
  the v106 notes were measured at `a3b121673`; the v106 notes carry the same correction.
- Done 2026-09-06: the Squirrel package version now carries the release number
  (`Invoke-SquirrelPackage.ps1 -ReleaseNumber`, resolved by `Invoke-OneClickBuild.ps1` from the
  parameter, `BAMBU_RELEASE_NUMBER`, or `gh release list`), fixing the identical `2.8.2-build61`
  package version of md3-v104 and md3-v105.
- Open (found 2026-09-07 during the md3-v106 pass): the software-OpenGL copy of the payload
  (`install-dir-mesa`, Mesa 26.1.3 `opengl32.dll` + `libgallium_wgl.dll` beside the exe) exits
  within ten seconds of launch on the build host, before any frame, on a fresh and on a reused
  `--datadir`; the Mesa DLL hashes are identical to the build's hash-pinned set and the real-GPU
  payload (`install-dir`) runs for minutes. No Application event-log crash record was written.
  Root cause (2026-09-07, build attempts 31/32): Mesa reads GALLIUM_DRIVER / LIBGL_ALWAYS_SOFTWARE
  through its C runtime environment copy; without them Mesa 26 picks another gallium driver and
  the process exits within seconds. The self-heal relaunch passed those variables only to its
  child, so every later plain start with the copied pair died. Fix: `GUI_App::OnInit` now calls
  `OpenGLManager::apply_bundled_softgl_environment()`, which relaunches once with the llvmpipe
  environment when the pair sits beside the exe and no driver was chosen (setting the variables
  in-process was proven insufficient on attempt 31). Verified on attempt 32: the launcher hands
  over to a child that stayed alive with the main frame rendered
  (`docs/screenshots/md3-everything/evidence/softgl-relaunch-main-frame--build32.png`).
- Fixed 2026-09-07 (build attempt 35): Setup.exe reported "Installation has failed" on a machine
  with an earlier install. Squirrel's log: it could not delete
  `app-2.8.1-build55\resources\fonts\Roboto-Regular.ttf` because the Windows Font Cache Service,
  fontdrvhost and Chrome held it. The app registers its bundled faces session-wide on purpose
  (GDI+ crashes on FR_PRIVATE faces), and a session font inside the versioned install folder
  stays mapped by other processes after the app exits, so no installer or updater can replace
  that folder. `Label.cpp` and `MaterialIcon.cpp` now copy each face to `<data_dir>\fonts` and
  register the copy (Restart Manager proof: zero holders on the payload's fonts while the app
  runs, holders only on the staged copies). Machines already locked need a sign-out or reboot
  (or a Font Cache Service restart) once before the next Setup.exe succeeds.

---

## 2026-09-18 repository closeout handoff

- Inventory and fetch completed in the primary checkout. `main` was fast-forwarded from
  `69de7d38dc829646eea0b847ca9f7bae0bd96802` to `5014d08562b1de7f2198a2e1134eb4d378cb670f`,
  incorporating the `AGENTS.md` vocabulary-discipline update from `origin/main`.
- Completed export work from `worktree-agent-a83c1d2b35b074967` was integrated into `main` in
  merge commit `7df4f534c4c80274355b9d3fe7ebae9a715756e5`. The merge preserved the export
  dialog, dataset, format, test, documentation, and build registrations.
- Conflict decisions: `GUI_Factories.cpp` and `Tab.cpp` retain both the appearance and export
  includes; `tests/CMakeLists.txt` retains `super_confirm`, `changelog`, and `export_everything`;
  `Tab.cpp` keeps the newer `SuperConfirmGate` delete flow from `main` and adds the export control
  beside it. The older modal delete path was not reintroduced because it would weaken the newer
  destructive-action contract. All unmerged index entries and conflict markers were removed.
- The primary checkout has no staged or unstaged source changes. The untracked
  `.claude/worktrees/` directory is generated linked-checkout storage and is intentionally not
  staged as source. It contains the linked checkouts listed below.
- Four checkpoint branches remain intentionally preserved and pushed because they are not ancestors of
  `origin/main`: `worktree-agent-a24267613001f90e0` at `1498551fea628cef31a1a0f0acad041a5ce03c27`,
  `worktree-agent-a28cd0c64451603b9` at `dcc5c09265f3f49399c3efff7e69a889426f4c73`,
  `worktree-agent-a470984c061728c07` at `29209a60bca2125ce6bd9b7d16b1270ae39a535a`, and
  `worktree-agent-a83c1d2b35b074967` at `df60f7d1d2a01bd63e5af2a405d6ad3f9acdad4b`.
  The export branch is now integrated, but its source ref remains preserved until the archive and
  ancestry checks authorize removal.
- `worktree-agent-a2c028be23ca8b092` is locked by an active process and is retained even though its
  tip is already an ancestor of `origin/main`. The remaining completed, clean, ancestor branches and
  their linked checkouts are candidates only after the external archive is verified and ownership
  is confirmed by the closeout pass.
- No Git stashes were present. No local conflict entries remain. No build, installer, release, or
  unrelated product work was run during this closeout.

### Archive and cleanup result

- The first archive attempt, `BambuStudio-20260918T170234Z.7z`, returned exit code `1` because four
  tracked paths were absent on disk. It was not used as deletion evidence.
- The verified archive was stored in an owner-managed backup folder outside this checkout.
  It is 4,838,688,295 bytes and passed `7z t`; the read-back listed 191,804 files and 11,467
  folders, including 611 `.git` administrative entries. The four absent tracked files are listed
  in the closeout log and were excluded only because they did not exist on disk.
- After archive verification and ancestry proofs against pushed `origin/main` at
  `2b058b95ce138f0fe04152535ff848adb1842b8e`, these 11 clean redundant linked checkouts and local
  branches were removed: `a0105905c86c50ce9`, `a0f70928641ad0755`, `a1ca11d4e1a10f6a4`,
  `a4a18b5a32117547f`, `a67df19625f3bae6a`, `a7fadd855e01844a`, `a83c1d2b35b074967`,
  `a89c4bc7767da0773`, `ac6d63cb45f27b994`, `ae23d1c6043a8e08e`, and `afd570dc82b037965`.
  The pushed `worktree-agent-a83c1d2b35b074967` ref was deleted after its merge proof.
- Retained by design: checkpoint branches `worktree-agent-a24267613001f90e0` at
  `1498551fea628cef31a1a0f0acad041a5ce03c27`, `worktree-agent-a28cd0c64451603b9` at
  `dcc5c09265f3f49399c3efff7e69a889426f4c73`, and `worktree-agent-a470984c061728c07` at
  `29209a60bca2125ce6bd9b7d16b1270ae39a535a`, plus the locked active
  `worktree-agent-a2c028be23ca8b092` at `5d61f48d40bc15c66593b8c151152c70fa72d72f`.
  Their linked checkouts are clean, but the three checkpoint branches are unmerged and the locked branch
  is active, so none is removable in this pass.
- The final documentation commit is `7281bd15da7cda27e8fff73bab253521a6027954`; after this
  handoff refresh, `git ls-remote origin refs/heads/main` was verified at the same SHA.

</details>

The fixed 1920x1080 standalone provisioning helper is independently reviewed at
5d3a42fd32e29a77e2cc3df683eac3c50ed01993. Its hosted apply/scale/restore verdict
failed in 37090148387 before mutation at capture_original_resolution for all
three scale jobs. Fixed-phase diagnostic 24c1340e is reviewed for a changed
observation; exact native cause remains unproved. Minimum-resize source is preserved on feature/preview-layout at
187e55fa1518e7f66b636f9f29c2e7d8c149350d; it must not run at the known 1024x768
mode, which cannot fit the required above-minimum starting frame. No interactive
clamp, product DPI or current-candidate pixel proof is claimed.

## Display diagnostic continuation, 2026-10-03 02:49 UTC

Run 37090623816 failed all three resolution-enabled jobs before display mutation
at capture_original_resolution. The phase alone did not distinguish a failed
enumeration from an invalid returned header. Candidate
596075b89b4dda30001c6076386204e653964c2e has two independent source reviews
and records enum success, buffer capacity, returned size and extra-data count
as bounded nullable values. Acceptance and restoration are unchanged.
The next diagnostic uses only 125% because this pre-input path is shared.
The full matrix remains required after the root cause is established.
Product builds 37088514258 and 37088918536 remain in progress; no current
combined package or rendered correctness verdict exists.
Current account allowance is 50% remaining. No cleanup or deletion occurred.

## Observed mode-header compatibility repair, 2026-10-03 02:54 UTC

Run 37091086128 failed before mutation and established the exact mismatch:
enumeration succeeded, allocation 220 bytes, returned dmSize 188, extra data 0.
Two independent source reviews accepted 8cb9889507c593db9e11ef1afcb8af823abfc09e.
Only known public sizes 188 and 220 are admitted; the complete allocation and
actual returned header remain unchanged. Every consumed field ends by byte 188.
Identity, valid-field, nonpersistent change and recovery checks are unchanged.
The existing hosted lifecycle suite now expects seven cases, including five
invalid fixtures and both supported-layout preservation checks. Hosted results
and real resolution application/restoration remain pending. The next attempt
uses only 125%; broader scale and installed UI claims remain unverified.

## Verified standalone resolution, 2026-10-03 UTC

Run 37091384649 passed at 7bd7420c7972aa186d246c76c93265600d8cd2ee.
Seven hosted contracts passed in 11738 ms. The standalone probe measured
1920x1080 and 125%/120 DPI, then restored 1024x768 and 100%/96 DPI.
Both worker trees terminated; supervisor restoration was verified and disposal
was not required. The checked-in bounded receipts retain original-byte hashes.
This is not application-rendering proof. Runs 37091590432 and 37091591864
now observe 150% and 200% separately at the same source.
The minimum-resize combination is being implemented with a durable input-state
marker: process termination cannot stand in for button release or desktop
restoration. Native product build 37088514258 has reached Squirrel packaging.

## Restricted minimum-resize integration, 2026-10-03 UTC

Candidate 25b8668f0a848f04c8eff9f3241adb59d2132f33 has two independent
source acceptances. Fixed 1920x1080 provisioning is restricted to minimum-resize,
scale 1 and measured-minimum. Durable invocation-bound input markers block both
normal and independent recovery until button, frame, desktop and native teardown
proof agree. Process exit alone cannot clear uncertainty. The hosted contract
source now expects nine cases; execution and installed interaction remain pending.
The workflow opt-in defaults false and preserves earlier baseline invocations.

Higher-scale attempts did not pass: 37091590432 stopped at validate_foreground
before input; 37091591864 expanded the selector but found no 200% option. Both
verified 1920x1080 and restored the original resolution and 100%/96 DPI, with
contained termination. These observations do not prove unsupported scales.

## Hosted contracts and publication queue, 2026-10-03 UTC

Run 37091873727 passed 9/9 contracts in 12288 ms at85ca11b4f865f4a9d01e584426a3d958cca8919b,
with verified cleanup and no Settings mutation. Combined installed minimum
interaction and pixels remain pending.
Build 37088514258 passed compilation, packaging and upload, but its publication
job111113206485 was canceled because a higher-priority waiting request entered
the same concurrency group. Its completed installer artifact11262825115 remains
available; no redundant product rebuild is required for publication recovery.
Reviewed repair072c51cc7040c1d5d04ea875a6142ae6cb41f250 sets queue:max, preserving
up to100 pending jobs with running-job cancellation still disabled. Additional
arrivals beyond that bound are canceled. Historical reruns retain their original
workflow and are not repaired retroactively. Do not rerun the old single-pending
release while another pending publisher would be replaced.

## Encrypted scale-option diagnosis, 2026-10-03 UTC

Two independent source reviews accepted5c80f0c58457b95e358dd76a56ad8a76f0aab5cd.
An explicit standalone-only diagnostic opt-in captures the owned Settings HWND
before selector input and after expansion. Positive dimensions up to8192 are
checked before bitmap allocation and again afterward. Bounded read-only control
geometry and pixels use the established recipient encryption with authenticated
source/run/phase/dimension/helper/tool/image bindings. Only four named encrypted
files join the fixed public receipt upload inventory; no raw PNG or native
identity is uploaded. Actual rendering, decryption and interpretation are pending.

## Diagnostic reader and capture observability, 2026-10-03 UTC

Run 37092218449 restored the display after the 200% match_option failure,
but both capture phases returned unavailable. No encrypted files were produced.
Reviewed source 546d376d2b25595f31595a295c38b55505638812 adds fixed diagnostic
stage codes and a bounded administrative reader. The reader requires PowerShell
7.5, preserves authenticated timestamp strings, rejects nonobject roots and
scalar coercion, uses existing DPAPI custody, and verifies exact source/run/phase,
AAD, ciphertext and image identity before exclusive output creation. Two
independent source reviews accepted the corrected candidate. No decryption or
pixel review has occurred. A changed hosted diagnostic is the next step.

Build 37088918536 also lost its waiting publisher to the old queue rule;
compilation and packaging succeeded and its uploaded package remains preserved.
The matching 35d1074fa publisher 37089433015 was still in metadata validation at
the latest observation. Source inspection identifies serial per-file attribution
without intermediate progress or a short timeout, but cannot identify the live
suboperation. A pending publisher is not a successful installed runtime result.
Main integration, final combined runtime evidence and archive/cleanup remain open.

## Source-identity observation refinement, 2026-10-03 UTC

Run 37092723192 passed 9/9 lifecycle contracts in 12007 ms, then both diagnostic
captures stopped at source_identity before capture. The 200% option was still
unobserved; resolution, scale and both contained process trees were restored.
No encrypted images exist for this run. Source 4e0ce0b7f627aacee3a91f1732ef48c3b30732a5
has two independent source acceptances for fixed substage and bounded scalar
observations. The underlying identity cause remains unproved. No raw output,
paths, environment values or exceptions enter the public receipt.

Publisher 37089433015 remained in metadata validation at 03:20:24 UTC; its
one-hour observation limit expired with publication unverified, without canceling
or rerunning it. Build 37092713387 for 7fb8a6a328772f04a159c0c989f2146aada152d4
passed automation contracts and was compiling at its latest observation.
All nine BambuStudio worktrees were clean and no stash existed at inventory.
All source tips remain retained; none is eligible for completed-main cleanup.

## Focused contained-source reproduction, 2026-10-03 UTC

Run 37093133090 stopped both diagnostic phases at source_process_exit. Directory
and run identity were valid; termination was verified, output was empty and the
helper returned -1. This does not prove that Git itself exited with that value.
Scale and resolution restoration remained verified. No encrypted images exist.

Reviewed candidate 68998d535c2ec0197627b0882f187262f998fc80 adds fixed process
stages and an immediate numeric CreateProcess diagnostic, preserving all existing
containment, deadlines and acceptance. A tenth hosted lifecycle case reproduces
the nested contained source query and checks actual output against the run SHA.
The next attempt uses lifecycle_only and does not open Settings. Both independent
source lenses accepted this diagnostic change; execution and cause remain pending.

## Literal executable repair, 2026-10-03 UTC

Focused run 37093668005 failed its first case in 5002 ms: outer execution
completed with code 0 and stage 18, while inner creation stopped at stage 6
with native result 123, code -1 and empty output. Cleanup was verified and
Settings was untouched. This identifies invalid-name rejection at creation,
not the precise original malformed value.

Two independent reviews accepted 1477bd43b99a62047e5449555d8098d7b7ef4069.
Production now selects one exact git.exe ApplicationInfo.Path and requires a
scalar, absolute, existing literal file before creation. The hosted case uses
the same functions to reject arrays, joined paths, quoted paths and relative
names, then queries the real checkout SHA. Launch recovery remains pending;
array coercion is a hypothesis, not an established original cause.

## Verified source launch and private diagnostic opening, 2026-10-03 UTC

Run 37093959893 passed 10/10 cases in 12982 ms at b546820867f01602807775275a6ef3e1f6cce793.
The former lookup returned three candidates. Production rejected four malformed
path shapes, launched one valid executable and matched the actual checkout SHA.
Both processes completed normally; cleanup was verified and Settings untouched.
Original red/green receipt hashes are retained in
docs/features/automation/hosted-source-query-b5468208.json.

Run 37094061673 still failed 200% selection at match_option, but both encrypted
captures completed and the original scale/resolution and process trees were
restored. Reader validation exposed an exact empty rectangle on offscreen UIA
controls. Reviewed repair a115faf0861e38fa0be8da646d87195672bdad3d permits that
exact sentinel only as unavailable optional offscreen-control geometry; frame
and PNG bounds remain strict. Both encrypted captures opened successfully with
authenticated source/run/phase bindings. The first records 16 unavailable control
rectangles. The eleven-case hosted geometry contract subsequently passed in run 37094628859, as recorded above.

The first genuine pixel review found a collapsed 100% selector and visible
1920x1080 resolution. A visible account identity prevents publication of the
unredacted original. Both independent expanded-state reviews are now complete, as recorded above. These are Settings
diagnostics, not installed application evidence. Main integration and cleanup
remain incomplete; no physical printer command was sent.

Current source follow-up: c7aefb4b8 includes reviewed checkbox/slider emphasis,
disclosure rails, regex-builder/modal/child-list entrances and semantic menu
contrast preservation. The earlier filter blend reduced shortcut contrast to
2.993:1 in source arithmetic; repaired paint keeps final semantic colors and
animates decoration. Fifty-nine pure outcomes passed in hosted run37101358501 at c7aefb4b8. Run37100211528
failed catalog counts (7709 metadata versus7712 entries); reviewed coverage
repair e70638618 is included in new native run37101358501. Combined package
run37101358049 is queued at the same source. No current installed pixels or
final-main verdict exist. Menu-builder interaction scope and temporal capture
planning continue; page-body transitions remain incomplete.

Independent authenticated review of run 37101357236 found the debugger unable
to resolve NtGlobalFlag in nt!_PEB. The initial marker and target identity were
emitted, but required sls readback was absent; no g command was sent. Exit 2
follows the bounded 90-second acknowledgement wait, not an observed product
initializer. Matching operating-system symbol repair is assigned separately.
The prior natural initialization error 1114 remains unresolved.

Hosted native run37101358501 passed focused and native-services jobs at
c7aefb4b84f31a4bc2519d8052ac78b3ccaa3a17: 59 motion-policy outcomes, 7712
validated translations, language16/199, vocabulary3/45, archive4/103, print5/28
and canvas regex1/19 (cases/assertions). This is not installed GUI evidence.
Reviewed assembly-frame entrance plus updated inventory are integrated at
3c4f53bb5b26f9a1081e32d715580ef0a239be76. The unconnected temporal helper
is integrated at82c029c3d6ded039d6eebf936de5378ca998f877, after two independent
source reviews. Its18 source-defined contracts have not yet run.

Menu-builder1ae08 has a confirmed reachability defect: Test pattern is below
the bounded scroll viewport. Do not dispatch that flow unchanged. The separate
9aa64b7 duplicate entrance removal passed two source reviews. Matching-symbol
repair161b2ca65 is preserved on the motion branch, with second review pending.
All local operations remain source/admin only. No main integration or deletion.

Latest integration23d01afd3d53a3f7d5dcc42db5885281730bca31 includes reviewed
manual tooltip identities and decorative feedback. Assembly frame entrance and
temporal helper are already preserved. Revised menu focus traversal33377f32
and duplicate entrance removal9aa64b7 are integrated at e09035ff4 after two
source reviews; maximum observations are23/28, not passed interaction results.

Matching-symbol diagnostic repair161b2ca65 was independently integrated as
e50f5dac1074055e02be230bfdc5dd98d829e5e6. Hosted contract37102256371 and
from-creation diagnostic37102257995 target that exact source and are queued.
A raw-SHA dispatch was rejected before starting; successful branch dispatches
were checked against the intended head SHA. Temporal contract activation at
fa1cd3eb579e23ed7e5af01a0a6ab00a6ac47d13 created run37102495898, queued.
The prior manual attempt returned404 because the workflow was absent from
the default branch. Do not duplicate the automatically activated run.

Native child-page composition remains an explicit gap. Child AW_BLEND is
unsupported, separate child painters prevent parent-only composition, and an
opaque or translucent veil is not accepted as a content transition. Canvas
hover/filter and BusyInfo responsiveness are receiving bounded source review.
No local product execution, main integration, archive or deletion occurred.

## Native configure diagnostics, 2026-10-06

The exact root build at dcadb944e8c8a796b7ec37dcb6904f2c62a27c84 ended with
exit 1 at 2026-10-06T08:15:46Z during application configuration. wx patch,
build, install and completion succeeded earlier in this run. The transcript
contains "Configuring incomplete, errors occurred!" but no CMake Error text.
The application's CMakeConfigureLog.yaml records successful package discovery,
including assimp, and does not establish the terminal configure cause. Cache
NOTFOUND entries alone are not evidence of a required-package failure.

The isolated producer now concurrently drains both native streams into the
transcript while preserving the exact process exit code and the caller's
PowerShell error preference. The former direct-native fixture fails its stderr
transcript assertion. The replacement passes 12 diagnostics assertions; existing
worker-budget and application cache fixtures pass 21 and 14 assertions.
These are fixture checks, not a production retry or a successful application
build. The next owner must review the change and retry the exact root entrypoint
to obtain the missing diagnostic before deciding any application repair.

## Native pipe ownership, 2026-10-06

During the root build at 5e3f28274, the transcript stopped updating at
2026-10-06T08:40:14Z after final dependency custom rules. A read-only sample
found MSBuild PID 856 (created 08:39:52Z) alive with parent PID 10436 absent,
no live CMake process, and the elevated PowerShell processes still alive.
Production handle ownership was not inspected, so this does not directly prove
which process holds the pipe. A disposable native fixture does prove the exact
invoker hazard: parent exit 7 with both redirected streams pending until a
self-expiring descendant releases inherited handles.

The producer now forwards MSBUILDDISABLENODEREUSE=1 in its child's environment,
as documented by Microsoft for disabling retained MSBuild nodes. The caller
setting is preserved. Five focused ownership assertions pass; the prior source
fails the forwarding assertion. The existing 12 stream/exit/argument assertions
remain green. No production process was killed, restarted or mutated. Parent
review and an exact root retry remain necessary to verify this production route.

## OCCT compiler flag config export, 2026-10-06

The exact root run at 5e3f28274 ended with exit 1 at 2026-10-06T08:44:32Z.
Recovered stderr identifies OpenCASCADEConfig.cmake lines 46/47: embedded quoted
/pathmap values were substituted into quoted CMake set arguments, then native
backslashes caused an invalid '\U' escape. The installed config and original
OCCT template confirm this source boundary. This is distinct from wx replay.

The new OCCT template patch uses bracket quoting with a delimiter selected at
configure time to be absent from both raw flag strings. The compiler flags
remain unchanged. The OCCT recipe routes its original and new patch through the
existing forward/reverse helper. A read-only reverse check proves the original
OCCT patch already applied to this host's source. Five disposable real-template
configure/parse assertions pass: original generated config fails, repaired full
config parses with exact C/C++ flag equality, bracket collisions grow the
delimiter, and patch replay preserves bytes. No generated production file was
edited and no production build was started. Parent review and exact root retry
remain necessary to regenerate and install the corrected package config.

## Dependency flag re-embedding (libpng genout), 2026-10-07

Hosted run 37677335079 missed the dependency cache and built dependencies from
source for the first time under the release source-path policy. dep_PNG failed
in scripts/genout.cmake line 17 with "Invalid character escape '\a'" while
parsing the option below, then MSB8066 for its generated files:

    /pathmap:"D:\a\BambuStudio\BambuStudio\deps\build\dep_PNG-prefix\src\dep_PNG-build=build/libpng"

libpng 1.6.35 configures scripts/genout.cmake.in with set(CMAKE_C_FLAGS
@CMAKE_C_FLAGS@), an unquoted CMake argument, and ReleaseSourcePaths.cmake had
appended native-backslash /pathmap options to CMAKE_C_FLAGS and CMAKE_CXX_FLAGS
of every dependency through CMAKE_PROJECT_INCLUDE. The OCCT package-config
failure of 2026-10-06 was the same class.

The module now adds /experimental:deterministic and every /pathmap option as
directory compile options gated by $<COMPILE_LANGUAGE:C,CXX> and leaves both
flag variables untouched. Native and forward-slash spellings, the
longest-root-first order, labels, /PDBALTPATH, the quoted _bambu_path_flags
string that OpenSSL reads through _CL_, and the msvc-pathmap-v1 marker are
unchanged. Forward-slash-only roots were rejected: separator normalization by
/pathmap is unproven, which is why both spellings exist. Escaping backslashes
for re-embedding was rejected because each consumer re-parses differently.

Verified on Linux with CMake 4.2.3: libpng's real v1.6.35 genout template
configured with the hosted flag string fails with the identical error, and
parses and runs with the unchanged flags. A real libpng configure through the
module as CMAKE_PROJECT_INCLUDE fails its genfiles target with the previous
module and passes with this one; its compile command for png.c carries every
mapping. A mixed C, C++ and assembler fixture shows the options reach only the
C and C++ sources. ui-md3/tests/release-source-paths.test.mjs (5 tests) fails
5 of 5 with the previous carrier and passes with this one. The OCCT config and
application cache identity scripts pass unchanged. A fresh hosted Windows
dependency build must still confirm dep_PNG and every later dependency under
the Visual Studio generator.
## Installer destination collision repair, 9 October 2026

The local Squirrel log showed full installation failing before package extraction when it attempted to delete protected Visual Studio files beneath the product directory. The compiler was a registered, complete VS 2026 instance, not an application payload. Bootstrap and PDF compiler defaults now use `%LOCALAPPDATA%\BambuBuildTools\VS2026`. The focused helper checks pass under Desktop PowerShell; a direct replay of their installer-boundary block rejected the intentionally restored old path and passed again after restoration. PowerShell 7 could not compile the existing suite's executable fixtures. One full-suite negative attempt stopped at Application Control before reaching the path assertion and is not counted as negative proof.

The Microsoft-signed bootstrapper installed the replacement instance with exit 0. Independent registration, x64 compiler-file, and MSBuild 18.10.1.42706 checks passed before Microsoft's uninstaller removed only the affected old instance with exit 0. An initial longer replacement path was rejected before installation, so the final destination is deliberately short. No manual compiler directory move or permission relaxation was used.

The unchanged md3-v234 Setup (SHA-256 `b7d0a3add92750e13352fdeb03e22b3eb0fd0261d51912753bde5f1bb0bde5a1`) then completed on a named hidden desktop, installing package 2.8.4857. The installed executable hash is `1eee48a97738ae969c913d2874defb67dde6c1b64d01755c698c491a5db64b6f`. The application stayed running with an isolated profile through the retained capture. [Public receipt](docs/evidence/installer-toolchain-separation/receipt.json) binds it to released source `a91317a5be02716e09b392ed21392e522c89b39a`; it does not prove a rebuild of the new bootstrap source.

[Hosted diagnostic 38011919633](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/38011919633) completed successfully for md3-v234. Interactive first run, shortcut control, and silent-install startup all reported `started_visible` and remained running through observation. Local normal close did not dismiss the first-run modal wizard; teardown opened and verified retained process handles against the complete saved launch tree, stopped only its 17 owned processes, and closed both task desktops. The installed user application remains installed. Unrelated compiler registrations and product acceptance backlog are unchanged.


## Repository maintenance, 19 October 2026

The primary checkout was fast-forwarded to ebf4158dd607c7fcdba0dcb7bf1af7977d882528. A verified owner-managed backup preceded removal of ten already-merged delivery remote branches, local branches and linked checkouts. Only the primary checkout and local main remain. Other remote refs and three blocked ignored dependency directories are retained. A cleanup error deleted 6,853 tracked resources; they were restored from HEAD and tracked state was verified clean before the maintenance documentation change. No product code, build, installer, release or runtime verdict is claimed. See CLOSEOUT_PROMPT.md for the exact recovery, retained refs, blockers and next steps.

## 2026-11-07 delivery in progress

Preferences geometry and local LAN setup source are preserved on the task branch; shared personal display matching and canvas/menu adapters are also prepared. Native transport and focused behavior fixtures passed. The full product build and runtime matrix remain pending. The hosting script and publication workflow are source preparation, not published-image or LAN delivery proof. A startup model-load error reported during this work is under investigation. The complete required-feature inventory and companion releases remain unfinished.
# Startup recovery and hosting candidate, 2026-11-07

The current integration candidate includes resizable Preferences, protected local
LAN-server setup, broader personal-display wording, and startup project recovery.
An invalid synthetic saved project reproduced the installed application's
"Loading of a model file failed." dialog; an empty-profile control did not.
This does not identify the cause in any user's actual project.

Startup recovery preserves failed files and tabs, requires durable interruption
markers before automatic restoration, protects already-loaded documents and
cancelled resets, and clears matching markers after successful explicit opens.
The production-transition fixture passes; the earlier implementation fails 19
assertions. Fixed native rendering and restart behavior remain unverified.

Additional local checks: 12 build-entrypoint assertions, a successful prerequisite
bootstrap, six container/install checks (including actual CMake staging), 28
service API checks, and complete validation of 10,246 Cantonese catalogue entries.
The native build has not yet established runtime acceptance. No new accepted release
or installed update is claimed.

The installed payload now includes root hosting entrypoints. The release workflow
requires its container publication job; the intended registry image still needs
publication, immutable digest pinning, pull/start proof and another-device LAN
verification. The portable hosting wizard and broader required-feature inventory
remain unfinished.

The full publication scanner remains unresolved: existing technical identifiers
produce findings, the nested tool repository lacks scan coverage, and the separate
Markdown scanner cannot process the full release workflow. Changed source has
received bounded review and supplementary scans; no complete scan verdict is claimed.
