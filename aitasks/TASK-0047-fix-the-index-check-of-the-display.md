# TASK-0047: Fix the index check of the display scaling option

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0047 |
| **Short description** | Fix the index check of the display scaling option |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | none |

## Motivation

`CGameOptions::getDisplayScalingPercentage` (`thirdparty/asc/source/gameoptions.cpp:370`)
checks the index `displayScalingMode` against `sizeof(displayScalingValues)`, i.e. the size in
bytes (24), not the number of entries (6). An invalid value in the options file (6 to 23) reads
past the end of the array and gives an undefined scaling. Found in the analysis of TASK-0041;
TASK-0048 works on the same scaling.

## Task description

1. Compare with the number of entries (e.g. `sizeof(displayScalingValues) /
   sizeof(displayScalingValues[0])`) in `thirdparty/asc/source/gameoptions.cpp`; keep the change
   minimal and marked (`asc-for-mac:`), and add it to the list of local changes in
   `doc/thirdparty.md`.
2. Add a test that an out-of-range `displayScalingMode` gives the "Auto" result (or another
   defined value) instead of reading past the array, e.g. a Swift Testing test through the facade
   or a test in ASC's `unittester` if it fits better.
3. Offer the change to ASC as a pull request (like TASK-0033); record the PR in
   `doc/thirdparty.md`.

**Compatibility with the Linux releases on the network level** (user, TASK-0041): save games,
PBEM files and network games refer to units, buildings, terrain and objects by numeric ID and
store the names and versions of the data packages; replays are executed again with the local
unit data (see TASK-0041, *Result*). Therefore this task must not change IDs, stats, rules,
`main.ascdat`/`pbp.ascdat` and their package versions, the format of save games, or
`asc_release` in `thirdparty/asc/source/strtmesg.cpp`.

## Acceptance criteria

- [ ] `getDisplayScalingPercentage` checks against the number of entries; the change is marked and listed in `doc/thirdparty.md`.
- [ ] A test with an out-of-range value passes (`scripts/test-app.sh`), and `scripts/test-sanitizers.sh` passes.
- [ ] The pull request to ASC is opened, and its link is recorded in `doc/thirdparty.md`.
- [ ] The compatibility with the Linux releases is kept: `git diff` of the task shows no change of `thirdparty/asc/data/` files packed into `main.ascdat` or `pbp.ascdat` (`data/files.txt`), of `.asctxt` files, of the save game format (`source/gamemap.cpp`, `source/loaders.cpp`) or of `asc_release`; a save game written before the change loads after it, and one written after it loads in a build without the change (checked by saving and loading in the running game).

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T17:12+0100 | open   | Task created  |
