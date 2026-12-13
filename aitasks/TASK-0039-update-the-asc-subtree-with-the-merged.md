# TASK-0039: Update the ASC subtree with the merged pull requests

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0039 |
| **Short description** | Update the ASC subtree with the merged pull requests |
| **Status**        | done <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | https://github.com/ValHaris/asc-hq/pull/8, https://github.com/ValHaris/asc-hq/pull/9, https://github.com/ValHaris/asc-hq/pull/10 |
| **Dependencies**  | TASK-0022 |

## Motivation

TASK-0022 offered the asc-for-mac changes inside `thirdparty/asc/` to the ASC project as three
pull requests against `ValHaris/asc-hq` `master` (#8: fixes for undefined behavior, #9: macOS
full screen, #10: arm64 alignment of `TLIBFiles`, see `doc/thirdparty.md`, paragraph
**Offered to ASC**). Merging them upstream does not change asc-for-mac by itself: the app is
built from the ASC version in the subtree `thirdparty/asc/` (currently commit `074a6ef90`). Only
a subtree update brings the merged changes, and any other upstream changes since then, into the
build, so that the next release uses them. It also lets asc-for-mac drop its own copies of the
merged changes, which keeps the local changes inside `thirdparty/asc/` minimal (see
`doc/architecture.md`).

TASK-0033 updates the documents on the state of the pull requests; it depends on this task, so
that it documents the state after the subtree update.

## Task description

The three pull requests were merged on 2026-12-11 (checked on 2026-12-12 with
`gh pr view <number> -R ValHaris/asc-hq --json state,mergedAt`). Check their state again before
starting; if one of them is no longer merged, ask the user.

1. Update the subtree as described in `doc/thirdparty.md`, section *Updating the subtree*
   (`git subtree pull --prefix=thirdparty/asc https://github.com/ValHaris/asc-hq.git master`,
   full history, no `--squash`, clean working tree before).
2. Resolve conflicts between the local changes (marked with `asc-for-mac:`) and the merged
   upstream versions: take the upstream version and remove the local change and its marker.
   If the ASC developers merged a change in a different form than our patch, keep the upstream
   form and check that it still fixes the problem (the tests in step 7). The changes that were
   never offered (`source/libs/triangul/monotone.c`, TASK-0021; the Mac menu bar, TASK-0036)
   stay in place, adapted to the new upstream code if needed.
3. Remove the three patches in `thirdparty/upstream-patches/`; if the directory is then empty,
   remove it and its mention in `AGENTS.md` and `doc/thirdparty.md`.
4. Update `core/asc-sources.cmake` from `thirdparty/asc/CMakeLists.txt` and adapt
   `core/CMakeLists.txt` if upstream added, removed or renamed source files or changed
   settings.
5. `doc/thirdparty.md`:
   - Update the commit, date and version in the table *ASC (git subtree …)* (version from
     `source/strtmesg.cpp`, see *Version number*).
   - Update the table of changes inside `thirdparty/asc/`: remove the rows of the changes that
     are now contained upstream.
   - Replace the command `git diff ce591bce9 -- thirdparty/asc`, which after the pull would also
     show the upstream changes, by one that shows only the local changes against the new
     upstream commit (e.g. `git diff <upstream commit> HEAD:thirdparty/asc`), and check that it
     does.
6. If ASC's version in `source/strtmesg.cpp` changed, update it wherever asc-for-mac uses it:
   `MARKETING_VERSION` in `ASCforMac.xcodeproj/project.pbxproj`, `CMakeLists.txt`,
   `core/CMakeLists.txt`, `vcpkg.json`, `scripts/sbom-components.json`, the tests
   (`app/ASCforMacTests/AppTests.swift`, `app/ASCforMacTests/FacadeTests.swift`,
   `app/ASCforMacUITests/MenuBarUITests.swift`), and the examples in the documentation
   (`grep -rn "2\.6\.99\.0"` outside `thirdparty/`, `build/` and `aitasks/`). The record of
   the analysis in `doc/architecture.md` (TASK-0005, commit `074a6ef`) stays unchanged.
7. Set `ascCommit` in `scripts/sbom-components.json` to the new upstream commit and recreate
   the SBOM (`scripts/create-sbom.sh`). If upstream changed its bundled libraries, licence files
   or `vcpkg.json`, update the components in `scripts/sbom-components.json`, the libraries in
   `vcpkg.json` and the licence information (`scripts/licenses.json`,
   `scripts/create-licenses.sh`) accordingly.
8. Rebuild everything and run all tests and checks (see *Acceptance criteria*). Fix build or
   test failures in the facade or the app; a fix inside `thirdparty/asc/` is a new local change
   and must be marked and listed in `doc/thirdparty.md`.

Out of scope: the documentation of the pull request states (TASK-0033), new pull requests to
ASC, and creating or publishing a release.

## Acceptance criteria

- [x] The state of each of the pull requests #8, #9 and #10 was checked with `gh pr view` before starting and is merged.
- [x] The subtree `thirdparty/asc/` is updated with `git subtree pull` from `ValHaris/asc-hq` `master` (merge commit with full history, no `--squash`) to a commit that contains the merge commits of #8, #9 and #10.
- [x] No local change of the three pull requests remains in `thirdparty/asc/`: `grep -rn "asc-for-mac:" thirdparty/asc` shows only the remaining changes listed in `doc/thirdparty.md`.
- [x] `thirdparty/upstream-patches/` contains none of the three patches.
- [x] `doc/thirdparty.md` shows the new commit, date and version of the subtree; its table of changes lists exactly the remaining local changes, and the command given there shows exactly these changes.
- [x] `core/asc-sources.cmake` matches the source lists in `thirdparty/asc/CMakeLists.txt`.
- [x] `ascCommit` in `scripts/sbom-components.json` is the new upstream commit, and `scripts/create-sbom.sh --check` succeeds.
- [x] `grep -rn` for the old ASC version outside `thirdparty/`, `build/`, `aitasks/` and the TASK-0005 record finds nothing, if the version changed.
- [x] `scripts/build.sh` and `scripts/build.sh --release` succeed.
- [x] `scripts/test-app.sh`, `scripts/test-sanitizers.sh`, `scripts/test-coverage.sh` and `scripts/check.sh` succeed.
- [x] `scripts/test-ui.sh` and `scripts/test-long-game.sh` succeed.
- [x] The game started with `scripts/run.sh` runs in full screen and in a window, switching between them works, and the Mac menu works (checked with the running game).
- [x] The CI run for the pushed commit succeeds (`gh run list --workflow ci.yml`).

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-12T16:46+0100 | open   | Task created  |
| 2026-12-12T16:54+0100 | in-work | Implementation started |
| 2026-12-13T17:24+0100 | done | All acceptance criteria and the Definition of Done are fulfilled |
