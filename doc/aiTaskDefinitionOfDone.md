# AI Task Definition of Done

This document lists the criteria every AI task in `aitasks/` must fulfill **before it can be
marked as `done`**, in addition to the task's own acceptance criteria. The skill
`implement-task` checks them before completing a task.

## Criteria

- [ ] **The documentation is updated.** All documentation affected by the task reflects the new
      state of the project: the technical documentation in `doc/`, `README.md`, and the AI docs
      (`AGENTS.md`, skills in `skills/`) if the task changes the structure, conventions or way of
      working. Check by comparing the changes made in the task with the documents describing them,
      and by searching `doc/`, `README.md`, `AGENTS.md` and `skills/` for the names the task changed
      or removed (e.g. files, directories, functions, commands, versions, states such as "open" or
      "offered"), e.g. with `grep -rn`; every hit must describe the new state.

## Changing this document

Add new criteria as checklist items in the section above. Each criterion must be verifiable,
preferably by a command or an inspection, so that humans and AI agents come to the same result.
