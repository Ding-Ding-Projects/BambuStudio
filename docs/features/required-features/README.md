# Required-feature coverage

This reviewed inventory records 135 stable public feature identities across nine surface classes. It does not claim that every feature is implemented or verified. The matrix is `design/required-feature-coverage.json`; the existing native delivery and gap records remain historical evidence and are not overwritten.

## Find the relevant workflow

Start with the surface you use: native workspace, owned embedded views, third-party embedded pages, LAN sender, LAN setup companion, build companion, documentation companion or public documentation. Repository delivery is a separate evidence owner for builds, releases and project records. Each feature has an explicit record for every surface, including conditional, externally owned, suspended and nonapplicable cases with reasons.

Missing inventory identity is not evidence that implementation is absent. Historical family presence stays in `historicalReferences` and never assigns `partial` implementation status to native or embedded surfaces. `source-verified` is used only for specifically linked source units. All per-class runtime states remain `unverified` in this candidate.

The separate `nativeIndividualSurfaces` inventory preserves all 28 exact IDs, source anchors and required states from the pinned native delivery record. These include native and embedded surfaces, not 28 native-only windows. Class links organize review; embedded ownership remains unresolved. Individual feature applicability, nested dialogs and per-state acceptance remain pending. The 1,215 class records are not a complete individual-surface matrix.

The LAN setup, build and documentation companions have explicit single-portable-executable format obligations instead of Squirrel installer obligations. The native application retains its installer requirement. The window-wide vocabulary-drop requirement explicitly excludes the public documentation website; separate upload and privacy obligations remain. Third-party embedded content requires feature-specific ownership review, with owned-container duties retained, rather than a blanket impossibility exemption.

## Recently reviewed workflows

The **Every feature** page opens this article from **Records > Required-feature coverage**. Its **Not built yet** filter shows three of these outstanding full workflows; virtual machines, the installer builder, the web app builder and Remote Quick pack now open from **Local tools**. Use the working controls below where available.

| Workflow | Available now | Pending |
| --- | --- | --- |
| Drop a path into a field | Browse for files and folders in Preferences. | Individual drop targets, file or folder validation, extension checks and priority over whole-window drops. |
| Remote Quick pack | Pack a folder on a GitHub-hosted Windows runner under **Local tools > Remote Quick pack**, sent both ways as encrypted parts checked by SHA-256, with cancel, resume and the temporary repository deleted at the end. **Local tools > Virtual disks** offers it when a folder does not fit locally. | Runtime acceptance on a Windows computer and a hosted runner. |
| Virtual machine setup and management | Create, start, checkpoint, restore, export, import and remove Hyper-V guests under **Local tools > Virtual machines** on Windows. | Other providers and runtime acceptance on a Hyper-V host. |
| Visual installer builder | Build Inno Setup, MSI, NSIS and portable zip packages from one project, open Inno Setup scripts, and test install with a check of every file under **Local tools > Installer builder** on Windows. | Opening WiX and NSIS sources, and runtime acceptance with each toolset. |
| Visual web application builder | Build pages from blocks with a theme colour and glass cards, preview in the browser, keep versions, and deploy with Docker or Podman with a check that the right page answers under **Local tools > Web app builder**. | A browser editor that opens the same project files, and runtime acceptance with each container engine. |
| Minecraft visitor allowlist approval | Edit the server allowlist as an operator under **Local tools > Minecraft servers**. | Visitor self-approval, server-bound codes and ordinary reconnect verification. |
| Publish a locally built installer | Run `build-installer.bat` to package the installer. | Source-bound release publication, asset verification and GitHub readback. |

The inventory currently records 23 partial, no unbuilt and 112 unknown feature states. All 1,215 per-class runtime states remain unverified in this inventory.

## Preserve existing findings

Fifteen legacy families have explicit crosswalks. Some map to several public identities, such as documentation delivery or bundled fonts. These are reviewed semantic links, not automatic equivalence or resolved findings. Independent review confirmed identity preservation, the 28 historical surface references, format exceptions and truthful pending states. It did not establish complete individual applicability or runtime acceptance. Do not delete old findings or promote their statuses when extending this inventory.

Known source units link the Preferences geometry documentation, Base64 conversion and direct LAN sending milestones. Their bounded evidence must be reviewed separately before assigning runtime acceptance to any tuple. A complete matrix requires real behavior, localization, persistence where applicable, negative checks and genuine built-surface evidence.

## Check consistency

Run `node scripts/ci/check-required-feature-coverage.mjs --self-test`. The checker contains handwritten expected lists independent of generated rows: 135 identities, nine classes, 28 individual IDs and 15 legacy families. Twelve negative mutations cover omissions, missing format exceptions, an incorrect website-drop claim, inherited historical status and an unproven third-party exemption. These checks do not verify the remaining applicability reasoning, implementation, visual quality or runtime claims.

## Next bounded work

### Trace Settings controls to behavior

`design/settings-consumer-coverage.json` records a bounded Preferences review at
source `baf9303d613aa1b2953c675872e89cfe1e40c376`: 21 groups map to 23 required
feature identities, with 85 helper-created setting candidates and 21 headings.
All 117 identities remain present; the 94 without established mappings are
pending individual review, not declared absent from the product.

For each reviewed group, the record separates its visible control, configuration
keys, actual consumer anchor, persistence mechanism, reset behavior and recovery
limits. For example, selecting an external editor uses both `external_editor`
and `external_editor_path`; recording the executable path alone misses the
selection that decides whether the custom editor is used. General reset has
50 literal keys and one symbolic key. Membership does not prove that every
control resets correctly or that every setting belongs in that particular reset.

Independent review checked all 85 helper calls and corrected two conditional
argument extractions. Source linkage does not prove successful save/restart,
complete per-control consumers, nested panels, keyboard access or runtime
acceptance. The historical external-editor accessible-name finding is retained
with its separate source correction `e08cad0a10a816b681162339fa351fd2b8bde4f6`;
native assistive-technology verification remains pending.

The supplemental review traces 14 controls to their consumers, including
housekeeping reminders, automatic updates, the 3D viewport and preview,
project and import settings, the preferred save folder, and external editor
quick setup. Together, the snapshot and supplement account for all 135 feature
identities. Profile-folder selection and safe migration remain open. Restart
persistence, failed-write recovery, keyboard access and localization still
need verification in a built Settings session.

Run `node scripts/ci/check-settings-consumer-coverage.mjs --self-test` to check
the identity crosswalk and the new source anchors. It rejects missing controls
or identities, stale anchors, broken crosswalks and unsupported runtime claims.

1. Complete individual-surface applicability and nested-dialog discovery.
2. Refine each conditional or nonapplicable reason while preserving historical records.
3. Attach exact current evidence for completed priority units.
4. Complete the approved LAN setup companion gaps and verify its actual package.
5. Inventory Settings and onboarding consumers, then select separate missing-tool implementation scopes.
6. Verify documentation, release and external delivery obligations through their real surfaces and readback records.

The catalogue is a planning and evidence map, not a command catalogue or a replacement for functional user interfaces. Public source contains no private instruction excerpts or private contract links.

## Related articles

- Native delivery record: `design/native-feature-delivery.json`
- Historical gap record: `design/native-feature-gaps.json`
- LAN hosting setup: `docs/features/lan-drop-setup/README.md`
- Cantonese version: `README.yue_HK.md`
