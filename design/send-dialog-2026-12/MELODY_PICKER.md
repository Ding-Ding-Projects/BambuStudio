# Choose a melody for one print stage

Design handoff for the native Melodies tab. The existing [Send dialog board](boards/SendDialog.dc.html) shows the stage assignments and shared Reslice action. This proposal covers the catalog above them.

## Starting point

In the Spring view, Dawn chorus, Rainwheel and Swallow returns appear as two-line entries on one continuous background. Filtering to Bed heating leaves Sunlit greenhouse at the top of the same tall rectangle. Both views show a disabled **Use tune for stage** action and a separate **Apply seasonal theme** action. Neither image shows a row selected.

## Proposed single-result state

```text
Melody catalog
[ Search melodies                                  ]
[ Bed heating                ] [ Spring            ]

  ◉  Sunlit greenhouse
     Bed heating · Spring

  Bed heating currently uses Silent
  [ Use for Bed heating ]      [ Apply Spring theme ]
```

The example assumes the stage currently uses Silent. Read the actual pending or saved assignment when presenting this line. Keep the lubrication control in the existing tab and preserve the stage-by-stage controls below the catalog.

Use the dialog's existing native typeface, surface colors, accent and focus styling. Each row has a leading selection indicator and two aligned text lines. Give the title normal emphasis and the stage and season secondary emphasis. Make both lines and the indicator one hit target. Give selected rows a filled indicator and the theme's selected background. Keep keyboard focus independently visible. Size the list to the number of results up to three rows, then scroll. Let longer localized names determine the row height.

## Interaction states

| Input or state | Result |
| --- | --- |
| Search or filter | Retain the selected catalog ID if visible. Otherwise clear selection and disable the individual assignment action. A single matching result remains directly selectable. |
| Click a row or move with arrows | Highlight and announce its melody and stage. Show the current stage assignment and enable the individual action when the choice differs. |
| Activate the individual action, or press Enter on a focused result | Stage that melody for its own stage. Update the corresponding row, pending count and local status. Keep keyboard focus in the catalog. |
| Current assignment already matches | Show the assigned state. Repeating the action leaves the pending count stable. |
| Empty result | Collapse the list and offer a short suggestion to clear filters. Keep the search and filters reachable. |
| Apply a seasonal theme | Keep this a secondary action. Name the season and communicate that it assigns all 14 stages. Preserve the existing bulk-assignment behavior. |
| Preview or Reslice | Preserve the existing explicit Preview control and its safety checks. Multiple edits share the existing single Reslice action. Selecting a row has no printer or slicing side effect. |

At narrow widths, stack filters and action buttons in reading order, wrapping feedback and labels. Keep the lower stage list reachable by scrolling the tab. Verify native light and dark colors, localized names, keyboard selection and focus, filtered one-result and zero-result states, and a pair of staged edits followed by a single reslice in the built dialog. This document records the proposed interaction. Runtime verification belongs to the implementation.
