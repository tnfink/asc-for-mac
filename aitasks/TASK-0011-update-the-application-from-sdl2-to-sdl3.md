# TASK-0011: Update the application from SDL2 to SDL3

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0011 |
| **Short description** | Update the application from SDL2 to SDL3 |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0008, TASK-0013, TASK-0048, TASK-0055 |

## Motivation

The original ASC is written for SDL2. For the first working Mac version, the user decided in
TASK-0005 to keep SDL2, so the C++ core needs no changes (see `doc/architecture.md`). SDL2
only gets maintenance updates; its successor SDL3 is actively developed. Updating to SDL3
keeps the application on a supported library and fits the later step of improving and
modernizing the port (see `README.md`).

## Task description

**Postponed (user decision, 2026-12-14):** start this task only when ASC itself moves to SDL3
(see TASK-0055, *State of ASC*), so that the migration does not make the subtree in
`thirdparty/asc/` diverge from ASC. Before that, TASK-0055 analyses the migration and TASK-0048
(sharp rendering) is done with SDL2; this task adapts its high-DPI code to SDL3.

The first working Mac version exists (TASK-0013). State on 2026-12-14: the vcpkg baseline of the
project (`vcpkg.json`, release 2026.10.16) has the stable ports `sdl3` 3.4.18, `sdl3-image` 3.4.8
and `sdl3-mixer` 3.2.4 (`build/vcpkg/ports/`), but no `sdl2-compat`. SDL is used in about 123
source files of ASC in `thirdparty/asc/source/` (without `libs/`), in ParaGUI (93 files),
`sdlmm` (18), the bundled `SDL_sound-2.0.4` and `sdl_sound`, in the facade
(`facade/src/AscCoreAdapter.cpp`, `facade/include/AscFacade.h`, `facade/CMakeLists.txt`), the
Swift app (`AppDelegate.swift`, `AscMenus.swift`, `Game.swift`) and `core/CMakeLists.txt`.

1. Analyze which parts of the code use SDL2, SDL2_image and SDL2_mixer: the ASC core in
   `thirdparty/asc/`, including the bundled libraries in `thirdparty/asc/source/libs/` (e.g.
   ParaGUI, SDL_sound, sdlmm), the facade, the Swift app and the CMake files.
2. Update the code to SDL3, SDL3_image and SDL3_mixer, and switch the vcpkg dependencies from
   the SDL2 packages to the SDL3 packages (stable versions only, see `AGENTS.md`). Mark the
   changes in `thirdparty/asc/` and list them in `doc/thirdparty.md`.
3. Keep the behavior of the game unchanged: maps, save games and PBEM files must stay compatible
   with ASC on other systems (quality objective *Compatibility* in `doc/qualityobjectives.md`).
4. Keep the Mac integration working: full screen and window (TASK-0027, TASK-0028), the Mac
   menu bar attached to SDL's window (TASK-0036) and the sharp rendering (TASK-0048, if done).
5. Update `doc/architecture.md` (SDL version), `doc/thirdparty.md`, the SBOM
   (`scripts/sbom-components.json`, `doc/sbom.spdx.json` with `scripts/create-sbom.sh`) and
   `doc/buildAndTest.md`.

Out of scope: other modernizations, e.g. replacing ParaGUI or converting C++ code to Swift.

## Acceptance criteria

- [ ] The application builds and links only against SDL3, SDL3_image and SDL3_mixer; no SDL2
      package remains in the vcpkg manifest (check with `grep -i sdl2 vcpkg.json`).
- [ ] The application starts on macOS 27; a map can be loaded and played for some turns, with sound and music, in full screen and in a window, using the Mac menus (checked in the running game with real mouse clicks).
- [ ] Save games and maps written with the SDL2 build load in the SDL3 build, and a save game written with the SDL3 build loads in the SDL2 build (compatibility with ASC on Linux; the format, IDs and data packages are unchanged).
- [ ] `scripts/test-app.sh`, `scripts/test-ui.sh`, `scripts/test-sanitizers.sh`, `scripts/test-coverage.sh`, `scripts/test-long-game.sh` and `scripts/check.sh` pass, and the CI run of the pushed commit succeeds.
- [ ] `doc/architecture.md` names SDL3 as the SDL version; `doc/thirdparty.md`, the SBOM and the licence window list the SDL3 libraries instead of the SDL2 ones.

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-11-19T12:37+0100 | open   | Task created  |
