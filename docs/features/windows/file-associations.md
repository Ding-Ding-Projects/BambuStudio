# Opening model files with Bambu Studio

On Windows, an installed copy of Bambu Studio registers itself for `.3mf`, `.stl`, `.step` and
`.stp` files by default. Double-clicking one of these files then opens it in Bambu Studio.

## The settings

Preferences has three switches under **Associate Files To Bambu Studio**:

- `.3mf`
- `.stl`
- `.step` and `.stp` (one switch for both)

All three are on by default. Turning one off removes the registration for those files, and the
choice is kept.

Earlier builds stored "off" for all three without anyone choosing it. A settings file written by
such a build takes the new default once, the first time a newer build reads it. The marker
`model_file_associations_default` records that this has happened, so a later "off" stays off.

## When the registration happens

- An installed copy registers the enabled file types when it starts and when Preferences closes.
- A developer build or an unpacked archive never does this on its own. It changes the registry
  only when one of its switches is used.
- The registered program is the launcher in the install folder, which starts the newest
  installed version, so an association keeps working after an update.
- Uninstalling removes the associations that still point into that install. Registrations made
  by another copy, such as the official application, are left alone.

## Windows may still ask you

Bambu Studio writes only the current user's file association keys. Where you have already picked
a default app for a file type in Windows, Windows keeps your pick, and no program is allowed to
change it for you. To switch, open **Settings > Apps > Default apps**, search for the file type,
such as `.3mf`, and choose Bambu Studio. You can also right-click a file, choose **Open with >
Choose another app**, pick Bambu Studio and confirm **Always**.

## Security

Only keys under `HKEY_CURRENT_USER\Software\Classes` are written. No administrator rights are
needed and nothing is changed for other users of the computer.

## Verification

`tests/model_file_associations.test.mjs` checks the defaults, the one-time migration, the
installed-copy rule, the launcher path, both STEP extensions and the uninstall cleanup in the
source, and that each check fails on a broken copy. The changed files compile. Opening a file
from Explorer with an installed build has not been verified.
