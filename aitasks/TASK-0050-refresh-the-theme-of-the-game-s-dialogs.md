# TASK-0050: Refresh the theme of the game's dialogs

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0050 |
| **Short description** | Refresh the theme of the game's dialogs |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0049 |

## Motivation

The ParaGUI theme of the dialogs (green marble texture, yellow text, grey title bars, bevelled
buttons) looks like the early 2000s (TASK-0041, *Result*). A refreshed theme with flatter
colours, less texture and more spacing makes the game look current (user's choice in
TASK-0041). The theme is in `thirdparty/asc/data/dialog/asc2_dlg.theme` and the images in
`data/dialog/asc/`, packed into `asc2_dlg.zip`, which is never exchanged with other systems.

## Task description

1. Propose a new look (colours, backgrounds, buttons, title bars, input fields, scroll bars) with
   one or two mock-ups made from screenshots of the running game (scratchpad only) and let the
   user choose; it should stay recognisable as ASC.
2. Implement it in the theme and the images. Prefer replacing the files in the build of
   `asc2_dlg.zip` from a directory of the port (e.g. `thirdparty/asc-theme/`, see
   `doc/thirdparty.md`) over changing `thirdparty/asc/`; new images must be own work or under a
   licence compatible with GPL-2.0-or-later (SBOM and `doc/thirdparty.md`).
3. List the dialogs with colours hard-coded in C++ that do not follow the theme; change them only
   if the user agrees (marked changes), otherwise propose a follow-up task.

**Compatibility with the Linux releases on the network level** (user, TASK-0041): save games,
PBEM files and network games refer to units, buildings, terrain and objects by numeric ID and
store the names and versions of the data packages; replays are executed again with the local
unit data (see TASK-0041, *Result*). Therefore this task must not change IDs, stats, rules,
`main.ascdat`/`pbp.ascdat` and their package versions, the format of save games, or
`asc_release` in `thirdparty/asc/source/strtmesg.cpp`.

## Acceptance criteria

- [ ] The user chose the new look; the choice is recorded in this task.
- [ ] The running game shows the new theme in the startup tip, a message, ASC's main menu, the options, the unit info and the new-game dialog (screenshots in the scratchpad), and all texts are readable.
- [ ] The licences of new images are recorded (SBOM, `doc/thirdparty.md`); `scripts/test-app.sh`, `scripts/test-ui.sh` and `scripts/check-consistency.sh` pass.
- [ ] The compatibility with the Linux releases is kept: `git diff` of the task shows no change of `thirdparty/asc/data/` files packed into `main.ascdat` or `pbp.ascdat` (`data/files.txt`), of `.asctxt` files, of the save game format (`source/gamemap.cpp`, `source/loaders.cpp`) or of `asc_release`; a save game written before the change loads after it, and one written after it loads in a build without the change (checked by saving and loading in the running game).

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T17:13+0100 | open   | Task created  |
