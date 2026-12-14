# TASK-0040: Adopt the template's later skills and changes

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0040 |
| **Short description** | Adopt the template's later skills and changes |
| **Status**        | open <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | https://github.com/tnfink/ai-assisted-project-template |
| **Dependencies**  | none |

## Motivation

asc-for-mac was created from the project template on 2026-11-15 (commit `4c93d5732`, template
state `ac8b60b`, "Fix inconsistencies between task template, skills and docs"). On the next
days, the template got the skills `review-documentation` (check the documentation),
`review-ai-specs` (check the AI configuration) and `perform-qa-measurements`, and further
improvements up to `5ff2971` (2026-11-20). The user expected the skills to check the AI
configuration and the documentation in this project; they are missing because they came after
the project was created. Adopting them lets the documentation and the AI specs of this project
be reviewed the same way as in other projects from the template.

## Task description

The template is available locally in `/Users/tnfink/Arbeit/Spielplatz/AICA_Project_Template`
(origin <https://github.com/tnfink/ai-assisted-project-template>). The changes to consider are
`git -C <template> diff ac8b60b 5ff2971` (21 files), or a newer template state if there is one
(take its latest commit on `main` and name it in the result).

1. **Skills:** add `skills/review-documentation/`, `skills/review-ai-specs/` and
   `skills/perform-qa-measurements/` from the template, adapted to this project: its documents
   in `doc/`, `scripts/tasks.sh`, the QA measures in `doc/qameasures.md` and the scripts in
   `doc/buildAndTest.md`. Check that Claude Code lists them (`.claude/skills` links to
   `skills/`).
2. **Changes to existing skills** (`add-task`, `implement-task`, `improve-task`): adopt the
   template's improvements where they fit; keep this project's own changes (e.g. task numbers
   stay stable, `8b58e10c2`).
3. **Scripts:** evaluate `scripts/check-consistency.sh` and the changes to `scripts/tasks.sh`,
   `scripts/init-project.sh` and `scripts/test.sh`. Adopt what applies, with tests in
   `scripts/test.sh` (see `AGENTS.md`, *Scripts*), and add a new script to
   `doc/buildAndTest.md`.
4. **Documents:** evaluate the changes to `AGENTS.md`, `doc/swDevelopmentProcess.md` and
   `doc/swdevproc.bpmn` and adopt those that are about the way of working (e.g. the new skills,
   task handling). Keep the project-specific content of `AGENTS.md`.
5. **Not adopted:** the template's `README.md` and its setup tasks TASK-0001 to TASK-0007 (done
   in this project, their files document past work), and anything else that does not fit;
   list each change that was not adopted with a short reason in the result of this task.

Out of scope: running the new review skills on this project (the user decides afterwards) and
changing the template itself.

## Acceptance criteria

- [ ] `skills/review-documentation/SKILL.md`, `skills/review-ai-specs/SKILL.md` and `skills/perform-qa-measurements/SKILL.md` exist, refer only to files, scripts and tasks that exist in this project, and are listed as skills by Claude Code.
- [ ] Every file in `git -C <template> diff --stat ac8b60b <template commit used>` is either adopted (fully or adapted) or listed as not adopted with a reason, in the task's result.
- [ ] `AGENTS.md` mentions the new skills where it describes the skills and the way of working.
- [ ] Each adopted or changed script has tests in `scripts/test.sh`, and `scripts/test.sh` passes.
- [ ] `scripts/check.sh` passes.

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-14T09:46+0100 | open   | Task created  |
