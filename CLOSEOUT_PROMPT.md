# Bambu Studio continuation

## Native printer handoff, 2026-12-13

```text
Resume Ding-Ding-Projects/BambuStudio from the current main and read issue 66.
This native product is separate from Ding-Ding-Projects/bambu-studio-glass-desktop.
Preserve local slicing without requiring a hosted account. Apply each relevant
change to the original application as well as the Glass editions.

The main code change is 79d650ae3. Verify Windows build 49075646109 before
claiming a release. The MSVC file size ambiguity is fixed in the source.
Preserve gap/b26-vault at 1d70e145eb57ecd611857509e3891bea62a21f14
and gap/b26-quick at ee23e39f3a58e579d0ed1a35e497bcd4fbf657f5.
Both start from 79d650ae3. Neither is integrated. The Quick add draft cannot
build alone. Review vault rollback and migration with synthetic settings, then
integrate and finish the missing SelectMachine handlers. Retain the exact serial
and draft across refresh and cancel. A save must never connect or print. Check
the language catalogs, real build, UI and release separately. Do not use live
printer credentials in tests. See the linked issue for open parity work.

https://github.com/Ding-Ding-Projects/BambuStudio/issues/66
https://github.com/Ding-Ding-Projects/bambu-studio-glass-desktop/issues/2
```

The project tab strip skips unchanged title and dirty-state updates to avoid repeated idle-time layout and persistence. Build the changed source, measure orbit and zoom on the same model and viewport against the official release, and verify tab title, unsaved indicator and tab-switch behavior. The change has not yet been runtime-verified.

Continue on main. Pull before editing, push coherent milestones, and verify an actual Windows workflow run for each major milestone. Work directly without starting further worker sessions. The work below is an incomplete handoff.

## Preserved product work

- `7db142c66` adds 140 original alternatives and 28 traditional children's scores. Alternate names share one score and one owner.
- `72e0ef53f` adds first layer complete, planned pause, mid-print material change and print finished. There are now 283 audible tunes, 18 stages and 30 children's entries. Stage ownership and relative pitch sequence checks cover the entire collection.
- `c8de99a39` adds native single-row selection, keyboard and double-click assignment, current-stage feedback and a compact filtered list. Test individual selection through Reslice in the matching executable before claiming end-to-end verification of this redesign.
- `b35a464a4` merges upstream `v02.09.02.65` and includes upstream master `2273faba1`. The upstream web origin fixture passed 55 assertions. The merged dual-extruder capacity fixture still needs an integrated native run.
- `7f5c592f8` updates the native feature inventory, Settings crosswalk and bilingual articles. The matrix covers 135 identities and 1,215 surface records. Coverage is not implementation proof.
- `4020c42c5` updates the README and online guide. The published [interactive melody catalog](https://ding-ding-projects.github.io/BambuStudio/?article=device-printer-melody#docs) includes 283 tunes, 18 stages and 30 children's entries. The site suite passed 88 checks. The native melody fixture passed 13,530 assertions over 31 printer templates. MSVC accepted the changed print dialog and G-code sources.

The previously published [md3-v351](https://github.com/Ding-Ding-Projects/BambuStudio/releases/tag/md3-v351) contains the original 95-tune implementation from `27b0605f6`. That release has four real H2C export checks and a successful native Spring assignment/reslice/reopen check. See [the source-bound evidence](docs/evidence/seasonal-print-melodies/README.md). Physical buzzer verification remains open in [issue 65](https://github.com/Ding-Ding-Projects/BambuStudio/issues/65).

## Unfinished implementation and acceptance

1. The newly requested standalone tools must be implemented independently. Preserve the current truthful status in [required feature coverage](docs/features/required-features/README.md). A draft native path-drop control is preserved in `src/slic3r/GUI/Widgets/PathDrop.hpp`. It is not integrated into a field or runtime-tested. Remote packing, the virtual-machine manager, visual installer and web application builders, visitor allowlist approval and local installer release publication still need implementation and real acceptance.
2. Measure the reported visual lag in Prepare while rotating, zooming and editing models, and during ordinary navigation. Compare this fork with official `02.09.02.65` using the same model, renderer, viewport, scale and input trace. Record actual frame and input timings before and after a narrowly justified change. The official portable build was acquired. No frame-rate improvement has been demonstrated.
3. The expanded native picker from `c8de99a39`, workflow run `48426456626`, retained Mary Had a Little Lamb after a named stage assignment, reslicing and reopening. Lubrication and bed-heating defaults remained distinct. Verify each new optional stage using real output appropriate to the event. Keep prior 95-tune evidence bound to its original build. The hosted design-board update and expanded-build screenshot acceptance remain open.
4. Read the [upstream integration build](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/48424475765), [native discovery build](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/48425777474) and [guide milestone build](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/48426178517). Separate milestone builds also exist for [repertoire](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/48426437862), [stage routing](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/48426447170) and [picker](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/48426456626). At this handoff those runs were in progress. Bind any later release and installed update to its actual commit and version.

## Idle layout verification update

Commit `b2994638c` skips unchanged project-tab title and dirty updates. A focused regression check and its negative mutations pass alongside startup recovery checks (6 tests). A standalone instrumented method fixture recorded 200,000 layout calls and 100,000 persistence calls before the change, and zero for unchanged updates afterward; actual value changes still trigger their normal work. These are call counts, not live viewport timing. The native build and matching viewport comparison remain pending. A task-owned copy of the dependency cache had 20 metadata files relocated for another local build attempt.

## Source-bound launch evidence

The native build job of run `48446146545` succeeded for `49fabdfa1`. A hidden-desktop launch rendered the cube fixture, with genuine inspected images and a receipt under `docs/evidence/viewport-idle-update/`. The application profile was task-owned, but WebView used an existing local cache; an unverified helper was left untouched. No matched-input performance timing was captured. The local compile was deliberately interrupted after hosted native build success and has no verdict. The hosted release job remains pending.

## Local installer publication preparation

`Test-LocalReleasePreflight.ps1` is an inactive read-only check for authentication, clean source, default branch and exact origin tip. Its focused Node test covers one accepted state and seven failure states. The build entrypoint does not invoke it. A complete publisher must still generate the full hosted asset inventory, select a unique tag, publish, verify remote tag and asset bytes, and meet installed-update requirements. Do not call local installer publication delivered.

## Local release inventory validation

`Publish-LocalInstaller.ps1` is an inactive draft validating the required installer, package, SBOM and PDF names, hashes, checksum, release index, unused tag and source tip. Its mock-CLI test confirms missing, modified and duplicate inputs do not upload and that even a valid manifest stops before upload. Manifest hashes alone do not establish source-bound package or documentation provenance. Implement the real source-bound producer, publication and verified release readback before wiring it to `build-installer.bat`.
