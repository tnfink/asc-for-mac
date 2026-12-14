# TASK-0048: Sharp rendering on Retina displays

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0048 |
| **Short description** | Sharp rendering on Retina displays |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0047 |

## Motivation

The game is blurry on Retina displays (TASK-0041, *Result*): ParaGUI draws into one surface of a
low logical size (screen size in points divided by ASC's display scaling), SDL scales it
linearly to the window (`SDL_HINT_RENDER_SCALE_QUALITY "linear"`), and since the window is not
high-DPI (`SDL_WINDOW_ALLOW_HIGHDPI` is not set), macOS scales it up once more. Text and the
small numbers in the panels are soft. Sharp rendering is the most visible improvement with the
least effort (user's choice in TASK-0041).

## Task description

1. In `PG_Application::InitScreen` (`thirdparty/asc/source/libs/paragui/src/core/pgapplication.cpp`)
   and, if needed, the computation of the logical size in `thirdparty/asc/source/sg.cpp`, make the
   window high-DPI and choose the logical size and the scaling so that the output is scaled only
   once, from the logical size directly to the display's pixels: integer scale factors where
   possible, and nearest-neighbour scaling for integer factors (linear only where the factor is
   not an integer, e.g. in a window of arbitrary size).
   **"Sharp" means crisp, not more detailed** (user decision, 2026-12-14): ParaGUI keeps drawing
   into a surface of the logical size, so each logical pixel becomes a clean block of 2 x 2 or
   3 x 3 display pixels; text and edges are crisp but slightly blocky instead of soft. Finer text
   or images with more pixels are not part of this task (see TASK-0049, TASK-0051).
   **"Auto" uses a whole factor on Retina displays** (user decision, 2026-12-14): when the
   display scaling option is "Auto" and the display has a backing scale factor above 1, choose
   the whole number of display pixels per logical pixel (2 or 3) that is closest to ASC's own
   choice (e.g. 125 % of points on a Retina display is 2.5 pixels, which becomes 2). The explicit
   settings 100 % to 200 % keep their meaning.
   Keep ASC's display scaling option (Auto, 100 % to 200 %) working in full screen and in the
   window, also when the window is resized and when switching between full screen and window
   (TASK-0027, TASK-0028). The logical size is computed in `ScreenResolutionSetup`
   (`thirdparty/asc/source/sg.cpp`, around line 1675). With a high-DPI window, mouse positions
   must still hit the right buttons and map fields (SDL maps them through the logical size).
   SDL2 needs `NSHighResolutionCapable` in the app's `Info.plist` for a high-DPI window: check the
   generated `Info.plist` of the built app (`plutil -p`) and set it with the build setting
   `INFOPLIST_KEY_NSHighResolutionCapable` in `ASCforMac.xcodeproj` if it is missing.
2. Keep the changes minimal and marked, list them in `doc/thirdparty.md`, and offer them to ASC
   as a pull request if they are not Mac-specific.
3. Document the rendering in `doc/buildAndTest.md` (section on full screen and window) and, if
   the decision is new, in `doc/architecture.md`.
4. Check with screenshots of the running game (scratchpad only) at 100 % zoom of the screenshot:
   dialog text and the numbers of the unit panel before and after the change.
5. A larger surface costs more software drawing. The performance smoke test
   (`app/ASCforMacTests/PerformanceTests.swift`) measures loading and AI turns, not drawing;
   therefore also compare the CPU load of the running game (`ps -o %cpu -p <PID>`, at rest and
   while moving the mouse over the map) before and after the change, as in TASK-0038 (7 to 11 %
   before). TASK-0011 (SDL3, postponed) will adapt the high-DPI code to
   SDL3's API later.

**Compatibility with the Linux releases on the network level** (user, TASK-0041): save games,
PBEM files and network games refer to units, buildings, terrain and objects by numeric ID and
store the names and versions of the data packages; replays are executed again with the local
unit data (see TASK-0041, *Result*). Therefore this task must not change IDs, stats, rules,
`main.ascdat`/`pbp.ascdat` and their package versions, the format of save games, or
`asc_release` in `thirdparty/asc/source/strtmesg.cpp`.

## Acceptance criteria

- [ ] On a Retina display with "Auto", dialog text and panel numbers are crisp: in a screenshot crop at 100 %, each logical pixel is a uniform block of 2 x 2 (or 3 x 3) display pixels without blur from upscaling (compared with a crop taken before the change, both kept in the scratchpad and described in the task's result).
- [ ] "Auto" on a Retina display chooses a whole factor of display pixels per logical pixel, as described above (checked with the logical size reported by the game, e.g. in the startup tip or a log line, and documented in `doc/buildAndTest.md`).
- [ ] The display scaling option (Auto, 100 % to 200 %) still changes the size of everything, in full screen and in a window; resizing the window and switching full screen with Ctrl+Cmd+F still work; clicks hit the right buttons and map fields (checked in the running game with real mouse clicks).
- [ ] The CPU load of the running game at rest and while moving the mouse is at most about 1.5 times the value before the change (user decision, 2026-12-14; both values recorded in the task's result).
- [ ] `scripts/test-app.sh` (including the performance smoke test), `scripts/test-ui.sh`, `scripts/test-sanitizers.sh` and `scripts/check.sh` pass.
- [ ] The changes in `thirdparty/asc/` are marked and listed in `doc/thirdparty.md`; `doc/buildAndTest.md` describes the new rendering.
- [ ] The compatibility with the Linux releases is kept: `git diff` of the task shows no change of `thirdparty/asc/data/` files packed into `main.ascdat` or `pbp.ascdat` (`data/files.txt`), of `.asctxt` files, of the save game format (`source/gamemap.cpp`, `source/loaders.cpp`) or of `asc_release`; a save game written before the change loads after it, and one written after it loads in a build without the change (checked by saving and loading in the running game).

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T17:12+0100 | open   | Task created  |
