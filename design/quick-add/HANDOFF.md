# Quick add in Send print job

Native wxWidgets handoff for the printer card in
[Send print job](../send-dialog-2026-12/HANDOFF.md). Keep the existing preview,
job name, Options and Melodies in place.

| State | Action and result |
| --- | --- |
| Empty or populated normal picker | A tonal Add glyph and **Quick add printer** share the heading with Printer and Help. Tab from the picker reaches Quick add. Device-bound queue and storage jobs keep their original destination. |
| Editing | A rounded sheet on the dialog ground holds a raised glass form. H2C is the supported model. Stack optional name, private IPv4, serial and masked code. The visibility and clear actions stay beside the code. Keep Cancel and filled Save below the scrolling form. |
| Invalid or duplicate | Show a wrapped message, return focus to the affected field and keep the draft. Do not echo values. Escape, close and Cancel discard only the form. |
| Saved offline | Select the exact local record, keep refresh and Quick add available, explain that it is disconnected and offer Connect. No automatic request, print or queue. |
| Connection requested | Keep the destination pinned during discovery. Enable normal checks only for that local device after confirmation. Offer retry on timeout or failure. |

Use the shared Material Symbols and dialog entrance with reduced motion.
Inspect the normal 700 by 600 DIP send viewport and larger screens, plus a
narrow 360 DIP form, at 100%, 125%, 150% and 200%, in both themes and English,
Cantonese and bilingual modes. Verify focus return and tab traversal. Use
synthetic records and keep field values out of evidence. This document is a
design handoff. Native runtime verification is pending.
