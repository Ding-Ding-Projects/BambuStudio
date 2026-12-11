# Bambu Studio Glass

A glass layer for the Bambu Studio MD3 fork: the whole Windows app and its Pages site. It sits on top of the fork's own Material Design 3 tokens (`ui-md3/design-system/tokens/*.css`, matching `src/slic3r/GUI/Widgets/MD3Tokens.hpp`) as of commit `7ba1a52`, so every colour, size and type step is the one the app already uses. Glass adds translucency, an edge highlight and a soft colour field; it changes no layout, label, command or slicing behaviour.

## Principles

1. **Glass is for chrome.** Title bar, workspace tabs and the site header float on base glass. Dense text (the Prepare sidebar, docs, release notes) sits on raised glass.
2. **The 3D scene is the backdrop.** Toolbars, the gizmo rail, the plate bar, the Preview legend and timeline, and the camera readings float on HUD glass so the model stays visible behind them.
3. **Overlays paint their own surface.** Menus, dialogs and tooltips stay opaque.
4. **Data colours are never tinted.** Ink swatches, G-code feature colours, 3D paint colours and the X, Y and Z axis colours stay exactly as they are.
5. **The workspace accent lights the glass.** Prepare green, Preview purple and Device teal drive the colour field, focus, selection and the glow under filled buttons.
6. **Glass off is today's app.** With glass off, reduced transparency, high contrast or no blur support, every surface returns to the exact MD3 surface step.

## Surface roles

| Role | Class | Light | Dark | Where |
| --- | --- | --- | --- | --- |
| Glass | `.bs-glass` | surface 62% | container 58% | title bar, workspace tabs, site header, docs nav |
| Raised | `.bs-raised` | white 80% | container high 76% | Prepare sidebar, cards, search, docs |
| HUD | `.bs-hud` | surface 74% | surface 70% | everything over the 3D scene or camera |
| Solid | `.bs-solid` | container low | container | menus, dialogs, tooltips |
| Field | `--bs-glass-field` | white 66% | container highest 55% | inputs, chips, ink tiles, plate thumbnails |

Blur is 22px with saturation 1.6 for glass and raised, and 16px with saturation 1.4 for HUD.

## Switches

All go on any ancestor element: `data-theme="light|dark"`, `data-scheme="preview|device"`, `data-density="comfortable|compact"`, `data-glass="off"`, `data-motion="off"`. The system reduced-motion and reduced-transparency settings work the same as the last two.

## Native implementation plan (wxWidgets on Windows)

- **Title bar and workspace tab bar:** on Windows 11, ask DWM for the Mica backdrop (`DwmSetWindowAttribute` with `DWMWA_SYSTEMBACKDROP_TYPE` set to `DWMSBT_MAINWINDOW`) and paint the glass colour over it. On Windows 10, in remote sessions, or when Windows transparency effects are off, paint `md-sc-low`.
- **3D canvas overlays:** draw the ImGui panels with the HUD colour and a 1px edge. For real blur, copy the scene framebuffer once per frame, run a two-pass 16px Gaussian into a texture and sample it under each HUD rectangle. Skip the blur pass when glass is off or the GPU is slow.
- **Device camera:** draw the HUD with alpha over the camera frame, or use the same blur pass where the feed is a texture.
- **Prepare sidebar:** wx panels cannot blur what is behind them, so in the native app the sidebar paints the raised colour as an opaque blend over the ground, with the edge highlight. It reads as glass without true translucency.
- **Menus, dialogs, tooltips:** keep the opaque overlay surface. `MD3Dialog` keeps its scrim.
- **Web views (WebView2 pages such as Home and the guides):** load this stylesheet; real `backdrop-filter` works there.
- **Preferences:** add a Glass switch next to density and accent, and respect Windows transparency effects and high contrast.

## Pages site

Load Part 2 and Part 3 of `bambu-studio-glass.css` after `ui-md3/site/site.css`. The site already uses blur in four places (header, show stage, a toolbar and the outlined button on the stage); those become the glass, raised and HUD roles. Its rules stay: no text is ever truncated, and every target is at least 44px in every language mode.

## Lining up with the Send print job dialog

The Send print job dialog already has its own glass treatment in `SelectMachine.cpp`, with a cool blue-grey ground. To match the rest of the app it should take its ground, card and edge colours from the shared glass roles in `MD3Tokens.hpp` (`MD3::Glass`) once those are in, so it follows the same green-neutral surfaces, the Glass switch and the light and dark themes. It keeps the `MD3Dialog` shell, the 24px card corners, the bright card edge, the pill buttons and its data colours.

## Not built yet

- Home and Project workspaces, the Setup Wizard, gizmo option panels and Preferences.
- The native code described above.
- Fonts: the boards fall back to system fonts and draw simple line icons; the app ships Roboto, Roboto Mono and Material Symbols.
- The G-code colours on the Preview board stand in for the real feature table.

## Files here

- `bambu-studio-glass.css`: the stylesheet (fork tokens, glass roles, components).
- `tokens.json`: every token with light and dark values and where it is used.
- `boards/`: one HTML page per board. Open `boards/index.html` in a browser.

Note: the CSS repeats the web token values from `ui-md3/design-system/tokens`. The native surfaces in `MD3Tokens.hpp` now use a slightly green neutral (for example `#f5f8f5` for the light surface), so the native glass colours are derived from `MD3Tokens.hpp`, not from this file.
