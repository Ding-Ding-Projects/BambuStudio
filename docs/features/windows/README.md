# Windows features

- [Action sounds and quiet controls](action-sounds.md) · [廣東話](action-sounds.yue_HK.md)

- [Offline documentation browser (F1)](documentation-browser.md)

- [Quiet workflow and manual help](quiet-workflow.md)

- [Windows-only platform policy](windows-only-platform.md)
- [Native Material Design 3 UI](md3-native-ui.md)
- [Keyboard, assistive, and responsive GUI accessibility](gui-accessibility.md)
- [Interface motion preference and transition foundation](interface-motion.md)
- [Owned dialog and tooltip entrances](transient-motion.md)
- [Notification and progress motion](notification-motion.md)
- [Native and canvas menu motion](menu-motion.md)
- [Content ownership and selection feedback](content-motion.md)
- [Checkbox and slider emphasis](choice-motion.md)
- [Disclosure feedback](disclosure-motion.md)
- [Hosted animation lifetime verification](motion-verification.md)
- [Assembly export progress entrance and pending verification](assembly-export-motion.md)
- [English, Hong Kong Cantonese, and bilingual modes](language-modes.md)
- [Funny levels and dialog emojis](funny-levels-and-dialog-emojis.md)
- [First-run funny-level disclosure (Setup Wizard)](first-run-funny-level-disclosure.md)
- [Ink terminology (filament → ink, AMS → Ink Dispenser)](ink-terminology.md)
- [Appearance customization](appearance-customization.md)
- [Renamable app name (display label only)](renamable-app-name.md)
- [Scheduled settings (Preferences > Schedules)](scheduled-settings.md)
- [Per-element appearance editor (right-click ▸ Edit appearance..., Ctrl+Shift+E)](appearance-editor.md)
- [Regex builder](regex-builder.md)
- [Material context menus (search, shortcuts, submenus)](material-context-menus.md)
- [Live controls in menus and the menu on every setting](menu-live-controls.md)
- [Command palette (Ctrl+Shift+F)](command-palette.md)
- [Every feature page](every-feature.md)
- [Preferences: where every value comes from](preferences-provenance.md)
- [Base64 toolkit](base64-toolkit.md)
- [Extensions](extensions.md)
- [Element locks and the unlock ladder](element-locks.md)
- [Attention modes](attention-modes.md)
- [Drawing board](drawing-board.md)
- [Virtual disks](virtual-disks.md)
- [Minecraft servers](minecraft-servers.md)
- [Set up Bambu Studio](practical-setup.md)
- [In-app changelog viewer (Help ▸ What's new)](changelog-viewer.md)
- [Prepare sidebar search (settings + filament slots)](sidebar-search.md)
- [Material color picker & color translator](md3-color-picker.md)
- [Color picker translator (infinite picker, every notation, gamut, contrast)](color-picker-translator.md)
- [Bulk filament actions](bulk-filament-actions.md)
- [Stop-print safety interlock](stop-print-interlock.md)
- [Destructive-action super confirmation (two keys + full slide)](super-confirmation.md)
- [Print simulation playback (feedrate-true)](print-simulation.md)
- [Plate print actions and material mapping](print-actions.md)
- [Express print mode](express-print-mode.md): skip the optional pre-print preparation and keep heating, homing, the filament load, the purge line and the temperature waits.
- [Lubricate mode and print melodies](lubricate-mode.md): run the bed and toolhead through full travel at print start or from the Device page, with a truck backup beep or another tune chosen in the print dialog.
- [Print stage melody catalog](print-stage-melody-catalog.md)
- [LAN farm sending and device eligibility](lan-farm-sending.md)
- [AI printer watch (local models)](ai-printer-watch.md)
- [AI filament scanner (QR phone upload → AMS slot)](ai-filament-scanner.md)
- [Smart home: printer handover, TTS narrator, and alert lights](smart-home.md)
- [Release splash art (fresh dim sum per release)](release-splash-art.md)
- [Release date on the splash screen](splash-release-date.md)
- [Dim sum startup surprise (one launch in ten)](dim-sum-surprise.md)
- [Native visual smoke test](native-visual-smoke.md)
- [Cloud web-page failure recovery](cloud-web-recovery.md)
- [Recover a project that cannot reopen at startup](startup-project-recovery.md)
- [Software OpenGL fallback (Mesa llvmpipe)](software-gl-fallback.md)
- [App updates from this fork's releases](app-updates.md)
- [Opening model files with Bambu Studio](file-associations.md)

Windows is the active release target for this fork. macOS and Linux source support remains upstream,
but those platforms are not part of the fork's release acceptance gate.

The native application now exposes one tightly scoped HTTP contract only while the user explicitly
enables Home Assistant printer discovery. Its endpoint, security boundary, and Postman collections
are documented under [HTTP/API features](../api/README.md). It is a short-lived credential handover,
not a general remote-control API.

The `DeviceWeb` sub-project (`src/slic3r/GUI/DeviceWeb/`) remains an in-app webview front-end bundled
with the application, not a served HTTP API; this repository publishes no separate API contract for
it.

## Official-source reconstruction

- [Source inventory and reapplication](../../reapplication/README.md)
- [Project-loading adapters and required runtime cases](../../reapplication/loader-adapters.md)
- [Exact hosted verification status](../../reapplication/verification-status.md)

The diagnostic candidate package does not replace the production release route.

- [Personal vocabulary](personal-vocabulary.md): local display-only JSON mappings and restoration.

- [Canvas tooltip decoration and explicit identities](tooltip-motion.md)
- [Temporal capture boundaries and hosted contracts](motion-temporal-capture.md)
- [Installed menu-builder interaction inventory](menu-interaction-verification.md)
