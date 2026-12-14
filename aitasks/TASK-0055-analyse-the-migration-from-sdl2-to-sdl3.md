# TASK-0055: Analyse the migration from SDL2 to SDL3

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0055 |
| **Short description** | Analyse the migration from SDL2 to SDL3 |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | none |
| **Dependencies**  | TASK-0013 |

## Motivation

The migration from SDL2 to SDL3 (TASK-0011) touches about 300 files, about 230 of them in
`thirdparty/asc/` (ASC, ParaGUI, sdlmm, SDL_sound). The user decided on 2026-12-14 (review of
TASK-0011) to postpone the migration until ASC itself moves to SDL3, and to split off this
analysis, so that the effort, the open problems and the state of ASC are known before the
migration starts. The analysis changes no code.

## Task description

1. **Affected code:** list where SDL2, SDL2_image and SDL2_mixer are used: ASC in
   `thirdparty/asc/source/` (without `libs/`), ParaGUI, sdlmm, the bundled `SDL_sound-2.0.4` and
   `sdl_sound` in `thirdparty/asc/source/libs/`, the facade, the Swift app and the CMake files;
   group the uses by kind (video and renderer, surfaces, events and keyboard, audio, image
   loading, threads and timers, others) and count the places per group.
2. **Replacements:** for each group, the SDL3 counterpart and the kind of change (rename only,
   changed semantics, removed API), based on SDL's migration guide (`docs/README-migration.md`
   in SDL3's sources). For the bundled libraries, whether an SDL3 version exists (e.g. SDL_sound
   3.x) or what replaces them; whether `sdl2-compat` (SDL2 API on top of SDL3) is available as a
   stable vcpkg port, as an intermediate step.
3. **Mac integration:** the effect on full screen and window (TASK-0027, TASK-0028), the Mac
   menu bar attached to SDL's window (TASK-0036) and the Retina rendering (TASK-0048).
4. **Libraries:** the stable SDL3 ports in the project's vcpkg baseline (on 2026-12-14: `sdl3`
   3.4.18, `sdl3-image` 3.4.8, `sdl3-mixer` 3.2.4) and their licences.
5. **State of ASC:** whether ASC upstream (repository and issues of ValHaris/asc-hq, see
   `doc/thirdparty.md`) works on or plans SDL3, read with `gh`; do not contact the maintainer
   without the user's consent.
6. **Effort and plan:** estimate the effort, propose how to split TASK-0011 into steps, and
   update TASK-0011 with the result (with the user's consent).

Out of scope: changing code or the vcpkg manifest; network compatibility is not affected by SDL
(it only draws, plays sound and reads input), which the analysis confirms.

## Acceptance criteria

- [ ] The result (affected code per group with counts, SDL3 replacements, bundled libraries, `sdl2-compat`, Mac integration, libraries and licences, state of ASC, effort) is documented in this task under a new section *Result*.
- [ ] The state of ASC regarding SDL3 is recorded with the date and the source (links to commits, branches or issues, or "nothing found").
- [ ] The user has seen the result, and TASK-0011 is updated with the agreed steps (or the user decided to leave it unchanged).

## History

<!-- All status changes, oldest first. Maintained by scripts/tasks.sh status; do not edit. -->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T17:44+0100 | open   | Task created  |
