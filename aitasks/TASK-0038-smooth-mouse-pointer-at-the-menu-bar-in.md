# TASK-0038: Smooth mouse pointer at the menu bar in a running game

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0038 |
| **Short description** | Smooth mouse pointer at the menu bar in a running game |
| **Status**        | aborted <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0036 |

## Motivation

When the player navigates to the menu bar in a running game, the mouse pointer behaves
sluggish. Since TASK-0036, all of ASC's menus are in the Mac menu bar, so the player goes there
often; a sluggish pointer makes the game feel unlike a native Mac app. The pointer is to behave
smoothly.

## Task description

Find a way that the mouse pointer behaves smoothly when the player navigates to the menu bar in
a running game.

1. **Reproduce and measure** the sluggish pointer in the running game (`scripts/run.sh`), in
   full screen and in a window, and find out when it happens (e.g. only near the top edge, only
   in full screen, only while the menu bar slides in, also while a menu is open). Use real mouse
   movements and pauses as a person would (CGEvent mouse events), not only instant
   accessibility clicks. Measure the load of the app's main thread while the pointer moves to
   the menu bar, e.g. with `sample`, `top` or Instruments (`xcrun xctrace`, Time Profiler), and
   keep the result to compare it with the result after the fix.
2. **Find the cause.** Candidates found while creating the task (unverified):
   - ASC's map scrolling at the screen edges: in full screen, the map scrolls while the pointer
     is at the top edge (`MainScreenWidget::mouseScrollChecker` in
     `thirdparty/asc/source/mainscreenwidget.cpp`, kept on purpose in TASK-0027, see
     `doc/architecture.md`, *Clarifications from TASK-0027*); each scroll step redraws the map.
     It is active only in full screen (`isFullscreen()` returns `IsMacFullScreen()` on macOS
     since TASK-0028), so it cannot be the cause of a sluggish pointer in a window.
   - ASC's event loops poll and redraw continuously (`PG_Application::RunEventLoop`, idle calls
     about every millisecond), which may load the main thread while macOS shows the menu bar.
   - The Mac menus since TASK-0036: AppKit validates every item through the facade when a menu
     opens (`AscMenuController.validateMenuItem` in `app/ASCforMac/AscMenus.swift`,
     `isUserActionAvailable` in the facade), and `ASC_MainScreenWidget::sigIdle` is emitted at
     every idle call (handled by `onIdle` in `facade/src/AscCoreAdapter.cpp`).
   - How SDL handles the pointer and the window (e.g. hardware or software cursor, relative mode,
     the scaled game window from TASK-0028).
3. **Fix it** in the place that fits the architecture (`doc/architecture.md`): preferably in the
   Swift app or the facade; changes in `thirdparty/asc/` minimal and marked (see
   `doc/thirdparty.md`). If the fix changes a behaviour the user decided before (e.g. map
   scrolling at the top edge, TASK-0027), ask the user first. If the cause lies outside the
   project's code (e.g. in SDL or macOS) and cannot be worked around there, report the findings
   to the user and set the task to `waiting` instead of choosing a solution alone.

## Acceptance criteria

- [ ] The cause of the sluggish pointer is found and documented (e.g. in `doc/buildAndTest.md`,
      *Running the game*).
- [ ] The measurement of step 1 was made before and after the fix, and the documentation states
      both results (e.g. the main thread's load while the pointer moves to the menu bar).
- [ ] In a running game, the mouse pointer moves smoothly to the menu bar and within the open
      menus, in full screen and in a window (checked with real mouse movements and compared with
      the behaviour before the fix).
- [ ] The rest of the game behaves as before (map scrolling, menus, dialogs), unless the user
      decided otherwise.
- [ ] All tests and checks pass (`scripts/test-app.sh`, `scripts/test-ui.sh`,
      `scripts/test-sanitizers.sh`, `scripts/test-coverage.sh`, `scripts/check.sh`).

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-11T16:36+0100 | open   | Task created  |
| 2026-12-13T18:02+0100 | aborted | Not reproducible anymore (user, 2026-12-13). CPU check of the Debug build: ASC uses 7-8 % CPU with the pointer resting in the map or at the top edge, 9-11 % while moving it to the menu bar, about 2 % with a menu open, the same in full screen and in a window (system about 90 % idle). Edge scrolling could not be measured, the startup map does not scroll. Create a new task if the sluggishness comes back. |
