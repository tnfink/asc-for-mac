# TASK-0035: Find additional maps with a licence for the distribution

| Field             | Value                                                         |
|-------------------|---------------------------------------------------------------|
| **ID**            | TASK-0035 |
| **Short description** | Find additional maps with a licence for the distribution |
| **Status**        | aborted <!-- One of: open, in-work, waiting, done, aborted -->   |
| **External link** | http://battle-planet.de/pbp/board3/viewforum.php?f=23 |
| **Dependencies**  | none |

## Motivation

The maps that come with ASC are "quite limited" (ASC website, <https://www.asc-hq.org/Maps.html>).
More maps would make ASC for Mac more interesting for players. The ASC website links to
user-created maps in the current forum (<http://battle-planet.de/pbp/board3/viewforum.php?f=23>),
but states no licence for them. A check on 2026-12-09 found no licence, copyright or legal
notice on any page of <https://www.asc-hq.org>. A map can only be included in the distribution
if its licence allows that under GPL-2.0-or-later, the licence of the app as a whole (see
`README.md`, *License*, and `doc/thirdparty.md`). The user asked to search the current forum
for maps that could be included in the distribution.

## Task description

1. Search the current forum (<http://battle-planet.de/pbp/board3/viewforum.php?f=23>, the map
   forum linked from <https://www.asc-hq.org/Maps.html>) for maps that are offered for
   download, on all pages of the forum and in all its threads. Only read the forum; do not
   post, register or send messages. If posts or downloads can only be seen after logging in,
   set the status to `waiting` and ask the user; do not register.
2. For each map found, record: name, file name, author, link to the post or download, number
   of players and size (if stated), the ASC version or data it needs (if stated, e.g. ASC 2.8
   or the Battle Planets data `pbp.ascdat`; asc-for-mac ships ASC 2.6, see
   `doc/thirdparty.md`), and every statement about its licence or its use (quote the exact
   wording with the URL, in the original language with an English translation if it is not
   English), e.g. GPL, public domain, "free to use", or none.
3. Classify each map:
   - **Can be included:** the author states a licence compatible with GPL-2.0-or-later (e.g.
     GPL-2.0-or-later, public domain, or an explicit permission to redistribute it with ASC).
   - **Permission needed:** no licence statement, or one that does not allow redistribution.
   - **Excluded:** maps taken from other games (e.g. converted *Battle Isle* maps), because
     their rights lie with the publisher of that game.
   When a statement is unclear, classify the map as *Permission needed*; do not interpret
   it in favour of inclusion.
4. Write the results into `doc/thirdparty.md`, in a new section *Additional maps from the ASC
   forum (candidates)*: the date of the search, the forum URL, a table with the data of
   step 2 and the class of step 3, and, for the class *Permission needed*, the authors
   to ask.
5. Create a new task with the skill `add-task` (user request) to add all maps classified as
   *Can be included* to the distribution. The new task depends on TASK-0035 and names each
   map (name, author, download link, quoted licence statement with its URL, as recorded in
   `doc/thirdparty.md`). Its task description covers adding the maps to the repository and
   the game data of the app, listing them in `doc/thirdparty.md` and the SBOM, and checking
   that each map loads in the app. If no map is classified as *Can be included*, create no
   task and say so in the report.
6. Report the results to the user: the found maps, the new task (ID) or the reason why none
   was created, and a recommendation which authors of *Permission needed* maps are worth
   asking.

Out of scope: downloading maps into the repository or including them in the build or the app
(this is done in the new task of step 5); contacting map authors or the ASC developers
(only the user decides whether and whom to contact); the old forum and the ASC Map Archive
(<http://terdon.asc-hq.org/mapdb/maparchive-asc.php>); legal advice beyond the
classification above.

## Acceptance criteria

- [ ] `doc/thirdparty.md` has a section *Additional maps from the ASC forum (candidates)* with the date of the search and the forum URL.
- [ ] The section lists every map found with name, author, link and the quoted licence statement (or "none"), and classifies each as *Can be included*, *Permission needed* or *Excluded*.
- [ ] Every map classified as *Can be included* has a quoted licence statement with its URL that allows redistribution under GPL-2.0-or-later.
- [ ] No map file was added to the repository, and nothing was posted or sent to the forum (inspection of `git status` and the work log).
- [ ] If at least one map is classified as *Can be included*, a new task exists (created with `scripts/tasks.sh new`, status `open`, dependency TASK-0035) that adds exactly these maps to the distribution and names each of them with its licence statement; otherwise the report states that no map qualified and no task was created.
- [ ] The user has received the results, the ID of the new task (if any) and a recommendation which authors to ask.

## History

<!--
  Log of all status changes, oldest first. Add a row for every change of the Status field.
  Timestamp format: ISO 8601 with time zone offset, e.g. 2026-11-11T14:30+0100
  (get it with: date +%Y-%m-%dT%H:%M%z).
  Comment: optional, but required for "waiting" and "aborted" (state the reason).
-->

| Timestamp                | Status | Comment       |
|--------------------------|--------|---------------|
| 2026-12-09T17:02+0100 | open   | Task created  |
| 2026-12-09T17:09+0100 | in-work | Implementation started |
| 2026-12-09T17:09+0100 | waiting | The forum battle-planet.de refuses automated access (HTTP 403); waiting for the user to decide how to read it |
| 2026-12-09T17:28+0100 | aborted | User decision: the forum battle-planet.de refuses automated access (HTTP 403), and the effort of reading it by hand is not worth it |
