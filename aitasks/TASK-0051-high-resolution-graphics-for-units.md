# TASK-0051: High-resolution graphics for units, terrain and icons

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0051 |
| **Short description** | High-resolution graphics for units, terrain and icons |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0048 |

## Motivation

Units, terrain, objects and the panel icons are drawn from images of 48 x 48 px per hex field
(TASK-0041, *Result*); on large Retina displays they are pixelated, and the map zoom (20 to
100 %) cannot enlarge them. High-resolution graphics would make the map look modern (user's
choice in TASK-0041). This is a very large piece of work: thousands of images, new art and its
licences, and the hex size of 48 px is fixed in the code.

## Task description

This task is an **analysis and plan**, not the creation of all images:

1. Analyse how ASC loads and draws the images (`thirdparty/asc/source/`, e.g. the loading of
   unit, terrain and object images, `typen.h` for the field size, `mapdisplay.cpp` for the zoom)
   and how high-resolution images could be loaded as an **overlay** (a separate set of images
   looked up by the same image file names or IDs) without changing `main.ascdat`, `pbp.ascdat`,
   the `.asctxt` files or the package versions; drawing them at 2x on high-DPI displays and when
   zooming in.
2. Find sources of high-resolution images with a licence compatible with GPL-2.0-or-later
   (existing ASC community graphics, upscaling of the existing images with a tool from
   `doc/developerInfrastructure.md` or a new one added there, new art), with a sample of a few
   units and terrain types shown in the running game (scratchpad only).
3. Estimate the effort, present the plan to the user and create the implementation tasks with
   the skill `add-task` for the user's choice.

**Compatibility with the Linux releases on the network level** (user, TASK-0041): save games,
PBEM files and network games refer to units, buildings, terrain and objects by numeric ID and
store the names and versions of the data packages; replays are executed again with the local
unit data (see TASK-0041, *Result*). Therefore this task must not change IDs, stats, rules,
`main.ascdat`/`pbp.ascdat` and their package versions, the format of save games, or
`asc_release` in `thirdparty/asc/source/strtmesg.cpp`.

## Acceptance criteria

- [ ] The analysis (loading and drawing of the images, the overlay approach, image sources and licences, effort) is documented in this task under *Result*.
- [ ] A sample of high-resolution images for a few units and terrain types was shown in the running game (screenshots in the scratchpad) or the reason why this was not possible is documented.
- [ ] The user decided on the plan; the implementation tasks exist in `aitasks/`, and each states how the compatibility is kept and checks it.
- [ ] The compatibility with the Linux releases is kept: `git diff` of the task shows no change of `thirdparty/asc/data/` files packed into `main.ascdat` or `pbp.ascdat` (`data/files.txt`), of `.asctxt` files, of the save game format (`source/gamemap.cpp`, `source/loaders.cpp`) or of `asc_release`; a save game written before the change loads after it, and one written after it loads in a build without the change (checked by saving and loading in the running game).

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T17:13+0100 | open   | Task created  |
