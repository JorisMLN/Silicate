# Roadmap

The living plan of the project, phase by phase. **It is updated at every step, every decision and every phase change**, in the same PR as the work (see [CLAUDE.md](../CLAUDE.md), "Way of working").

Last update: 2026-12-15 (Shader Model 6 done).

## How to read it

- Each **phase title is in bold**, with its steps as bullet lists below it (steps can have sub-bullets).
- A **done step** is marked with a green check and struck through: ✅ ~~Step done~~
- A step not done yet is a plain bullet.
- When **all the steps of a phase are done**, the phase title gets the same mark: ✅ ~~**Phase title**~~
- So, at a glance: a struck-through phase is complete, a phase with some struck-through steps is in progress, a phase with none is untouched.
- Phase 0 is written. **The next phases are still to be discussed with Jo**: nothing below phase 0 is a plan yet.
- Sources of ideas: [docs/brainstorm/](brainstorm/README.md), the [design document](game-design.md), the [architecture](architecture/README.md).

## Phases

**Phase 0: setup and connections**

Goal: have a machine, an engine project and tools that let Jo and the agents work without friction, before writing the first line of game code.

- ✅ ~~Unreal project in the repository, on Unreal Engine 5.9, with Git LFS for binary assets~~ ([ADR 0001](decisions/0001-unreal-version.md), [ADR 0003](decisions/0003-git-lfs.md))
- ✅ ~~The project compiles: Visual Studio 2026 Community, MSVC 14.50 toolset, Windows SDK 10.0.26100~~
- ✅ ~~Agent setup in `.claude/` and `Scripts/`~~
  - ✅ ~~`developer` and `reviewer` subagents~~
  - ✅ ~~Skills and scripts for building, testing, regenerating the project files and checking the install~~
- ✅ ~~Design documents: game design, lore bible (in French), architecture sheets, conventions, technical decisions~~
- ✅ ~~Brainstorm notes merged into `main` (PR #5): 22 notes in [docs/brainstorm/](brainstorm/README.md), with a [gap analysis](brainstorm/gap-analysis.md)~~
- Buy an SSD: 1 TB recommended, 512 GB at minimum
  - The current SSD is nearly full, and the hard disk is used only for backups
  - Machine for reference: RTX 2070 class graphics card, 32 GB of RAM
- Connect the official Epic Unreal MCP server to Claude Code, so agents can act in the Unreal editor (being prepared in another thread)
- ✅ ~~Check the Shader Model 6 setting that the editor asked for (needed for virtual shadow maps and the photorealistic look), on Jo's machine~~ (done, confirmed by Jo)

Exit criterion: the SSD is in place, the Unreal MCP server is connected and working, and the editor opens the project with the right settings.

Decisions:

- 2026-12-15: the roadmap lives in `docs/roadmap.md` and is updated at every step, decision and phase change (Jo's request).
- 2026-12-15: the next phases will be discussed with Jo before being written.
- 2026-12-15: roadmap format: bold phase titles, bulleted steps, done steps in green check and struck through, same for a finished phase (Jo's request).

**Phase 1 and the following: to be discussed with Jo**

- Nothing planned yet.
