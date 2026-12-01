# TASK-0022: Deliver the ASC fixes as pull requests

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0022 |
| **Short description** | Deliver the ASC fixes as pull requests |
| **Status**        | done <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0012, TASK-0016, TASK-0027, TASK-0028 |

## Motivation

The sanitizer run of TASK-0016 (QA measure S2) found undefined behavior in the original ASC
code. asc-for-mac fixes it inside `thirdparty/asc/` (marked with `asc-for-mac:`, listed in
`doc/thirdparty.md`). The user decided that the fixes are also offered to the ASC project as
a pull request, so that the ASC versions for other systems get them too. The same applies to
the other changes inside `thirdparty/asc/` (macOS full screen of TASK-0027/TASK-0028 and the
arm64 alignment fix of TASK-0012). This task makes sure the pull requests are not forgotten.
Once ASC has merged the fixes, the local changes disappear with the next subtree update, which
keeps `thirdparty/asc/` closer to the original.

## Task description

The pull request is prepared in
`thirdparty/upstream-patches/asc-0001-fix-undefined-behavior-found-by-sanitizers.patch`.
The patch is relative to the root of the ASC repository and was made against
<https://github.com/ValHaris/asc-hq> `master` at commit `074a6ef90fcec61bb72cf0102c1928ca6151f38d`.
It contains:

1. `source/ai/base.cpp`, `AI::checkKeys()`: uses the pointer `pgApp` instead of
   `&getPGApplication()`, which dereferences a null pointer when there is no ParaGUI
   application (e.g. in `unittester`); the compiler may then remove the null check.
2. `source/astar2.h`, `hash_MapCoordinate3D`: shifts as `unsigned` instead of left-shifting
   negative values; converting back to `int` keeps the hash values unchanged.

Steps:

1. Check whether ASC `master` has changed since `074a6ef` (`git ls-remote
   https://github.com/ValHaris/asc-hq.git refs/heads/master`), and whether the fixes are still
   needed or already made upstream. Check that the patch applies to the current `master`
   (`git apply --check`). If it no longer applies, adapt it and save the adapted patch in
   `thirdparty/upstream-patches/` under the same file name.
   (Checked on 2026-11-26 during the review of this task: `master` was still at `074a6ef`, and
   both prepared patches applied cleanly. Checked again on 2026-12-01: `master` still at
   `074a6ef`.)
2. Ask the user which GitHub account to use and whether to create the fork and pull request
   with the `gh` CLI or by hand (`gh` is not one of the tools in
   `doc/developerInfrastructure.md`; it is only used interactively here, not in a script).
   Creating the pull request publishes it; do it only after the user has confirmed the final
   content (title, description, patch).
3. Create a branch from the current ASC `master` in the user's fork, apply the patch, commit it
   and open a pull request against `ValHaris/asc-hq` `master`. The description explains each
   fix, how it was found (Clang's UndefinedBehaviorSanitizer while running `unittester`, stack:
   `testMapResizeWithMovement` → `next_turn` → `AI::run` → `AI::checkKeys`), and that the hash
   values do not change.
4. Mention in the description, without a code change, the third finding: in
   `source/ai/service.cpp` (around line 501), `bestDistance_p*3` overflows when
   `bestDistance_p` is `maxint` (signed integer overflow, undefined behavior). asc-for-mac
   compiles the core with `-fwrapv` to keep the current behavior; a real fix would change the
   AI's decisions and is left to the ASC developers.
5. Record the pull request URL and its state (e.g. open, merged, closed) in
   `doc/thirdparty.md` (section *Changes inside `thirdparty/asc/`*, paragraph **Offered to
   ASC**), and replace the sentence "Delivering them is TASK-0022." there by the URLs.

Second pull request (added by TASK-0027 and extended by TASK-0028, user requests):
`thirdparty/upstream-patches/asc-0002-macos-full-screen-with-menu-bar-and-switching.patch`,
made against the same commit. On macOS, `PG_Application::InitScreen`
(`source/libs/paragui/src/core/pgapplication.cpp`) creates a resizable window and puts it into
macOS full screen instead of creating an `SDL_WINDOW_FULLSCREEN_DESKTOP` window, for which
SDL 2 hides the menu bar completely. The window is always resizable and scaled to ASC's screen
size, so the player can switch between full screen and a window at any time (e.g. with the
green window button); the new `PG_Application::IsMacFullScreen()` and `ASC_PG_App::isFullscreen()`
(`source/paradialog.h`) report the current mode, so map scrolling at the screen edges follows
it. Other systems are unchanged. It is a separate topic, so it
is delivered as a separate pull request in the same way (steps 1 to 3 and 5; the user confirms
its title, description and patch before it is created). The description explains the cause in
SDL (`src/video/cocoa/SDL_cocoawindow.m`: `window:willUseFullScreenPresentationOptions:` and
`[NSMenu setMenuBarVisible:NO]`).

Third pull request (added during the review of this task, user decision of 2026-11-26): the
change in `source/loadbi3.cpp` of TASK-0012. The in-memory table `TLIBFiles` is excluded from
`#pragma pack(1)` (`#pragma pack(push, 8)` … `#pragma pack(pop)`), because the arm64 linker
rejects the misaligned pointers the packing creates ("pointer not aligned"); the table is never
read from or written to a file, so file formats are not affected. Prepare it as
`thirdparty/upstream-patches/asc-0003-arm64-alignment-of-tlibfiles.patch` against the same
commit, in the same form as the other patches (relative to the root of the ASC repository,
without the `asc-for-mac:` markers, with a short explaining comment, and without the unrelated
whitespace change of the local copy at `TLIBFiles LIBFiles [ LIBFilesAnz ] =`), check it with
`git apply --check` against ASC `master`, and add it to the paragraph **Offered to ASC** in
`doc/thirdparty.md`. Then deliver it as a separate pull request in the same way (steps 1 to 3
and 5; the user confirms its title, description and patch before it is created). The
description explains that the change is needed on arm64 (e.g. Apple Silicon, also Linux on
arm64) and does not change any file format.

Out of scope: changes to the asc-for-mac build or code; merging the pull requests (done by the
ASC developers); the subtree update after the merge.

## Acceptance criteria

- [x] Before creating them, each patch was checked with `git apply --check` against the current ASC `master`; any adapted patch is saved in `thirdparty/upstream-patches/`.
- [x] For each of the three pull requests, the user has confirmed its title, description and patch before it was created.
- [x] A first pull request against `ValHaris/asc-hq` `master` exists that contains the two fixes of `asc-0001-fix-undefined-behavior-found-by-sanitizers.patch` and mentions the overflow in `source/ai/service.cpp`.
- [x] A second pull request against `ValHaris/asc-hq` `master` exists that contains the macOS full-screen changes of `asc-0002-macos-full-screen-with-menu-bar-and-switching.patch`.
- [x] `thirdparty/upstream-patches/asc-0003-arm64-alignment-of-tlibfiles.patch` exists, contains only the `#pragma pack` change of `source/loadbi3.cpp`, and applies to ASC `master` with `git apply --check`.
- [x] A third pull request against `ValHaris/asc-hq` `master` exists that contains the change of `asc-0003-arm64-alignment-of-tlibfiles.patch`.
- [x] `doc/thirdparty.md` (paragraph **Offered to ASC**) lists all three patch files and the URL and state of each pull request, and no longer says "Delivering them is TASK-0022."

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-11-19T20:52+0100 | open   | Task created  |
| 2026-12-01T14:31+0100 | in-work | Implementation started |
| 2026-12-01T14:36+0100 | done | All acceptance criteria and the Definition of Done are fulfilled; PRs ValHaris/asc-hq#8, #9, #10 |
