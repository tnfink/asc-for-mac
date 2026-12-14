# TASK-0033: Update the documents after the ASC pull requests are merged

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0033 |
| **Short description** | Update the documents after the ASC pull requests are merged |
| **Status**        | done <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | https://github.com/ValHaris/asc-hq/pull/8, https://github.com/ValHaris/asc-hq/pull/9, https://github.com/ValHaris/asc-hq/pull/10 |
| **Dependencies**  | TASK-0022, TASK-0039 |

## Motivation

TASK-0022 offered the asc-for-mac changes inside `thirdparty/asc/` to the ASC project as three
pull requests against `ValHaris/asc-hq` `master` (#8: fixes for undefined behavior, #9: macOS
full screen, #10: arm64 alignment of `TLIBFiles`). `doc/thirdparty.md` records each pull request
with the state `open` (as of 2026-12-01). Once the pull requests are merged (or closed) by the ASC
developers, the documents must be updated, so that they do not report an outdated state and
it is clear which local changes were replaced by the upstream versions. TASK-0039 updated the
subtree with the merged changes first, so this task documents the state after that update.

## Task description

The three pull requests were merged on 2026-12-11 (checked on 2026-12-13 with
`gh pr view <number> -R ValHaris/asc-hq --json state,mergedAt`: #8 at 21:03, #9 at 20:59, #10 at
21:02 UTC). TASK-0039 has already updated the subtree to the upstream commit `b9558ed3d`,
removed the local changes and the patches (the directory `thirdparty/upstream-patches/` no
longer exists) and rewritten the paragraph **Offered to ASC** in `doc/thirdparty.md`
accordingly; only the column *State* of its table still shows `open`, as of 2026-12-01.

1. Check the state of the pull requests #8, #9 and #10 again with `gh pr view`. If one of them
   is no longer merged, ask the user.
2. `doc/thirdparty.md`, section *Changes inside `thirdparty/asc/`*, paragraph **Offered to ASC**:
   set the column *State* of each pull request to `merged on <date>` (the date of `mergedAt`)
   and update the date "state as of …" to the date of the check. Check that the paragraph
   still says that the changes are contained upstream since the subtree update of TASK-0039
   (commit `b9558ed3d`) and that the patches were removed.
3. `doc/qameasures.md` (QA measure S2, link to pull request #8): add that the pull request was
   merged, with its date, and that the fixes are part of ASC since TASK-0039.
4. Update the other mentions of these changes that still describe them as local changes
   offered to ASC:
   - `doc/buildAndTest.md`, *Running the game*, full screen (TASK-0027): "This is a marked
     change in `thirdparty/asc/` …, offered to ASC as a pull request".
   - `doc/architecture.md`, *Clarifications from TASK-0027* ("a marked change in
     `thirdparty/asc/`, also offered to ASC") and *Clarifications from TASK-0028* ("small
     marked changes in ParaGUI and `source/paradialog.h`"): keep the recorded decisions and add
     that the changes were merged into ASC and are part of the subtree since TASK-0039.

Out of scope: the subtree update itself, removing the local changes in `thirdparty/asc/` and the
patches (all done in TASK-0039), any code or build change, and new or changed pull requests
(e.g. offering the triangul fix of TASK-0021 to ASC).

## Acceptance criteria

- [x] The state of each of the pull requests #8, #9 and #10 was checked with `gh pr view` and is merged.
- [x] `doc/thirdparty.md` (paragraph **Offered to ASC**) shows each pull request as merged with the date from `gh pr view`, and the date of the check; no pull request is shown as `open`.
- [x] The paragraph **Offered to ASC** in `doc/thirdparty.md` states that the changes are contained upstream since the subtree update of TASK-0039 and that the patches were removed.
- [x] `doc/qameasures.md` (QA measure S2) shows that pull request #8 was merged.
- [x] `doc/buildAndTest.md` and `doc/architecture.md` no longer describe the changes of the three pull requests as local changes in `thirdparty/asc/` or as only offered to ASC (`grep -n "offered to ASC" doc/*.md` finds only the two lines in `doc/thirdparty.md` on changes that were not offered: triangul, TASK-0021, and the Mac menu bar, TASK-0036).
- [x] `git diff` of the task shows no changes in `thirdparty/` or in code and build files.

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-01T14:41+0100 | open   | Task created  |
| 2026-12-13T18:22+0100 | in-work | Implementation started |
| 2026-12-13T18:23+0100 | done | All acceptance criteria and the Definition of Done are fulfilled |
