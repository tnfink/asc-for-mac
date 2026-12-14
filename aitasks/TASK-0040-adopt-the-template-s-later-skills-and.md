# TASK-0040: Adopt the template's later skills and changes

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0040 |
| **Short description** | Adopt the template's later skills and changes |
| **Status**        | done <!-- One of: open, in-work, waiting, done, aborted -->   |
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
`git -C <template> diff ac8b60b 5ff2971` (21 files; `5ff2971` was the latest commit on `main` on
2026-12-14), or a newer template state if there is one (take its latest commit on `main` and
name it in the result).

Files that this project has not changed since its creation (compared with the template at
`ac8b60b`, checked on 2026-12-14) can be taken over from the template as they are:
`scripts/tasks.sh`, `scripts/init-project.sh`, `skills/implement-task/SKILL.md`,
`doc/swdevproc.bpmn`. The other files were changed in this project (`AGENTS.md`,
`doc/swDevelopmentProcess.md`, `scripts/test.sh`, `skills/add-task/SKILL.md`,
`skills/improve-task/SKILL.md`); merge the template's changes into them and keep this project's
content.

1. **Skills:** add `skills/review-documentation/`, `skills/review-ai-specs/` and
   `skills/perform-qa-measurements/` from the template, adapted to this project. In
   `perform-qa-measurements`, the table of measurements must list every QA measure of
   `doc/qameasures.md` (the existing measures and S1 to S7, with the commands from
   `doc/buildAndTest.md`; a measure whose task is not `done`, e.g. S1 with TASK-0015, as
   `planned`) besides the template's measurements QA-1 to QA-6; remove the sentence about
   TASK-0007 adapting the table, which was done before the skill existed.
2. **Changes to existing skills** (`add-task`, `implement-task`, `improve-task`): adopt the
   template's improvements; keep this project's own changes (e.g. task numbers stay stable,
   `8b58e10c2`).
3. **Scripts:** adopt `scripts/check-consistency.sh`, which `perform-qa-measurements` needs
   (QA-2 to QA-6). Adapt it to this project: the link check QA-6 must skip `thirdparty/` and
   `build/` (3rd party and generated files), and QA-5 needs the skills table in `AGENTS.md`
   (step 4). Adopt the changes to `scripts/tasks.sh`, `scripts/init-project.sh` and
   `scripts/test.sh` (merge the template's tests for `check-consistency.sh` into this
   project's `scripts/test.sh`), and add `scripts/check-consistency.sh` to the command table in
   `doc/buildAndTest.md`.
4. **Documents:** adopt the template's changes to `AGENTS.md` (e.g. the section *Skills* with
   the table of all skills), `doc/swDevelopmentProcess.md` and `doc/swdevproc.bpmn` that are
   about the way of working. Keep the project-specific content of `AGENTS.md` (*About this
   project*, repository layout, tools, conventions specific to asc-for-mac).
5. **Not adopted:** the template's `README.md` and its setup tasks TASK-0001 to TASK-0007 (done
   in this project, their files document past work), and anything else that does not fit;
   list each change that was not adopted with a short reason in the result.
6. **Result:** add a section *Result* to this task's file that names the template commit used
   and lists, per file of the template diff, whether it was adopted, adapted or not adopted
   (with the reason).

Out of scope: running the skills `review-documentation` and `review-ai-specs` on this project
(the user decides afterwards), fixing findings of `scripts/check-consistency.sh` outside the
files of this task (propose tasks instead), and changing the template itself.

## Acceptance criteria

- [x] `skills/review-documentation/SKILL.md`, `skills/review-ai-specs/SKILL.md` and `skills/perform-qa-measurements/SKILL.md` exist, their frontmatter `name` equals the directory name, and they refer only to files, scripts, sections and tasks that exist in this project.
- [x] The table of measurements in `skills/perform-qa-measurements/SKILL.md` contains every QA measure of `doc/qameasures.md`, each with a command that exists in `doc/buildAndTest.md` or the status `planned`.
- [x] `AGENTS.md` lists all six skills in its skills table and keeps its project-specific sections.
- [x] `scripts/check-consistency.sh` exists, is executable, does not check files in `thirdparty/` or `build/`, is listed in `doc/buildAndTest.md`, and passes (all lines `OK`).
- [x] `scripts/test.sh` contains tests for `scripts/check-consistency.sh` and passes.
- [x] `scripts/check.sh` passes.
- [x] The section *Result* in this task's file names the template commit and lists every file of the template diff as adopted, adapted or not adopted with a reason.

## Result

Template commit used: `5ff2971` (2026-11-20, "Used another example project for further
improvements"), the latest commit on `main` of the template on 2026-12-14; compared with
`ac8b60b`, the state from which this project was created.

| Template file | Result | Note |
|---------------|--------|------|
| `skills/review-documentation/SKILL.md` | adopted | Unchanged; fits this project as it is. |
| `skills/review-ai-specs/SKILL.md` | adopted | Unchanged; `.claude/settings.json` and `.github/copilot-instructions.md` are only named as examples "if they exist". |
| `skills/perform-qa-measurements/SKILL.md` | adapted | Table of measurements extended by QA-7 to QA-15 for all measures of `doc/qameasures.md` (S1 and S8 `planned`); note on the UI test and the order of the Xcode measurements; sentence about TASK-0007 removed. |
| `skills/add-task/SKILL.md` | adopted | The template's rule replaces this project's own rule on renumbering (`8b58e10c2`); it says the same and adds the handling of `in-work` and `waiting` tasks. |
| `skills/implement-task/SKILL.md` | adopted | Unchanged in this project since its creation. |
| `skills/improve-task/SKILL.md` | adopted | The merge gives the template's version; this project's own change (no renumbering) is contained in it. |
| `scripts/check-consistency.sh` | adapted | QA-6 skips `thirdparty/` and `build/` (3rd party and generated Markdown files). |
| `scripts/tasks.sh` | adopted | Shorter comment in the History section of new tasks. |
| `scripts/init-project.sh` | adopted | Text for `AGENTS.md` of new projects. |
| `scripts/test.sh` | adapted | Template's tests of `check-consistency.sh` merged in, plus a test that `thirdparty/` and `build/` are skipped. A duplicate of `test_licenses_script` from TASK-0025, which had split the header of the `tasks.sh` section, was removed (163 checks instead of 148). |
| `AGENTS.md` | adapted | Template's structure (repository layout, tools as a reference, section *Skills* with the table of all six skills, conventions, *Development process*) with this project's content (*About this project*, directories of asc-for-mac, the tools in short, the convention *Architecture*). |
| `doc/swDevelopmentProcess.md` | adapted | Merged; the list of documents completed with `doc/thirdparty.md`, `doc/sbom.spdx.json` and `doc/images/`, the description of `perform-qa-measurements` adapted to this project. |
| `doc/swdevproc.bpmn` | adopted | Deleted, as in the template (only the Mermaid diagram is kept; the file was not referenced). |
| `README.md` | not adopted | The template's README describes the template; this project's README describes the game (TASK-0034). |
| `aitasks/TASK-0001-…` to `aitasks/TASK-0007-…` (7 files) | not adopted | The setup tasks are `done` in this project; their files document past work. |

Also changed: `doc/buildAndTest.md` lists `scripts/check-consistency.sh` and the skill
`perform-qa-measurements` in the command table.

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
| 2026-12-14T10:00+0100 | in-work | Implementation started |
| 2026-12-14T10:05+0100 | done | All acceptance criteria and the Definition of Done are fulfilled |
