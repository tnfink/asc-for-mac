# TASK-0049: Use a modern font in the game's dialogs

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0049 |
| **Short description** | Use a modern font in the game's dialogs |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0048 |

## Motivation

The dialogs use one old TTF, `thirdparty/asc/data/dialog/asc/font.ttf`, defined in the ParaGUI
theme `data/dialog/asc2_dlg.theme` and packed into `asc2_dlg.zip` (TASK-0041, *Result*). A
modern, well-hinted font makes the dialogs look current, most of all with the sharp rendering of
TASK-0048 (user's choice in TASK-0041). `asc2_dlg.zip` is never exchanged with other systems.

## Task description

1. Propose two or three modern fonts with a licence that allows distribution with the app under
   GPL-2.0-or-later (e.g. the SIL Open Font License), with a screenshot of a dialog in each
   (scratchpad only), and let the user choose.
2. Replace the font used by the theme: either replace `font.ttf` in the build of `asc2_dlg.zip`
   (e.g. a copy step in `core/CMakeLists.txt`, keeping `thirdparty/asc/` unchanged) or change the
   theme file (marked change); adapt the font sizes in the theme so that all texts still fit in
   the dialogs (startup tip, messages, ASC's main menu, options, unit info, new game).
3. Put the font and its licence text into the repository (`thirdparty/` with the licence in
   `thirdparty/licenses/` if needed), add the font to the SBOM (`scripts/sbom-components.json`,
   `doc/sbom.spdx.json`) and to `doc/thirdparty.md` (components and licence analysis), so that it
   appears in the app's licence window.

**Compatibility with the Linux releases on the network level** (user, TASK-0041): save games,
PBEM files and network games refer to units, buildings, terrain and objects by numeric ID and
store the names and versions of the data packages; replays are executed again with the local
unit data (see TASK-0041, *Result*). Therefore this task must not change IDs, stats, rules,
`main.ascdat`/`pbp.ascdat` and their package versions, the format of save games, or
`asc_release` in `thirdparty/asc/source/strtmesg.cpp`.

## Acceptance criteria

- [ ] The user chose the font; the choice and its licence are recorded in `doc/thirdparty.md`.
- [ ] The dialogs of the running game use the new font, and no text is cut off in the startup tip, a message, ASC's main menu, the options, the unit info and the new-game dialog (checked with screenshots in the scratchpad).
- [ ] The font is in the SBOM and in the app's licence window (`scripts/create-sbom.sh` output and the Licenses window checked); `scripts/test.sh`, `scripts/test-app.sh` and `scripts/check-consistency.sh` pass.
- [ ] The compatibility with the Linux releases is kept: `git diff` of the task shows no change of `thirdparty/asc/data/` files packed into `main.ascdat` or `pbp.ascdat` (`data/files.txt`), of `.asctxt` files, of the save game format (`source/gamemap.cpp`, `source/loaders.cpp`) or of `asc_release`; a save game written before the change loads after it, and one written after it loads in a build without the change (checked by saving and loading in the running game).

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T17:12+0100 | open   | Task created  |
