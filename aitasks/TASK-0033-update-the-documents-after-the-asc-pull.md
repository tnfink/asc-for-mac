# TASK-0033: Update the documents after the ASC pull requests are merged

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0033 |
| **Short description** | Update the documents after the ASC pull requests are merged |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | https://github.com/ValHaris/asc-hq/pull/8, https://github.com/ValHaris/asc-hq/pull/9, https://github.com/ValHaris/asc-hq/pull/10 |
| **Dependencies**  | TASK-0022 |

## Motivation

TASK-0022 offered the asc-for-mac changes inside `thirdparty/asc/` to the ASC project as three
pull requests against `ValHaris/asc-hq` `master` (#8: fixes for undefined behavior, #9: macOS
full screen, #10: arm64 alignment of `TLIBFiles`). `doc/thirdparty.md` records each pull request
with the state `open` (as of 2026-12-01). Once the pull requests are merged (or closed) by the ASC
developers, the documents must be updated, so that they do not report an outdated state and
it is clear which local changes will disappear with the next subtree update.

## Task description

Do this task when all three pull requests are merged or closed (check with
`gh pr view <number> -R ValHaris/asc-hq --json state,mergedAt`). If one of them is still open,
set this task to `waiting` with the reason.

1. Check the state of the pull requests #8, #9 and #10, and for closed ones without merge,
   any reason given by the ASC developers in the pull request.
2. `doc/thirdparty.md`, section *Changes inside `thirdparty/asc/`*, paragraph **Offered to ASC**:
   update the column *State* of each pull request (e.g. `merged on 2026-12-15`, `closed`) and the
   date "state as of …". For a closed pull request, note the reason in one sentence if one was
   given.
3. `doc/thirdparty.md`, table of changes in the same section: for each change whose pull
   request was merged, note in the column *Reason* or *Task* that it is merged upstream and
   will disappear with the next subtree update (see *Updating the subtree*).
4. `doc/qameasures.md` (QA measure S2, link to pull request #8): add the state of the pull
   request.

Out of scope: the subtree update itself (`git subtree pull`), removing the local changes in
`thirdparty/asc/` or the patches in `thirdparty/upstream-patches/`, any code or build change,
and new or changed pull requests. If the ASC developers request changes to a pull request, do
not make them in this task; propose a new task instead.

## Acceptance criteria

- [ ] The state of each of the pull requests #8, #9 and #10 was checked with `gh pr view` and is either merged or closed.
- [ ] `doc/thirdparty.md` (paragraph **Offered to ASC**) shows the current state of each pull request as returned by `gh pr view` (merged with date, or closed), and the date of the check.
- [ ] For each closed, not merged pull request, `doc/thirdparty.md` gives the reason stated by the ASC developers, or says that none was given.
- [ ] In the table of changes in `doc/thirdparty.md`, each change whose pull request was merged is marked as merged upstream, with a reference to the next subtree update.
- [ ] `doc/qameasures.md` (QA measure S2) shows the state of pull request #8.
- [ ] `git diff` of the task shows no changes in `thirdparty/` or in code and build files.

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
