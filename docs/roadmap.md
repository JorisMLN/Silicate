# Roadmap

The living plan of the project, phase by phase. **It is updated at every step, every decision and every phase change**, in the same PR as the work (see [CLAUDE.md](../CLAUDE.md), "Way of working").

Last update: 2026-12-15.

## How to read it

| Mark | Meaning |
| --- | --- |
| 🟢 | Done |
| 🟡 | In progress |
| ⚪ | To do |
| 🔴 | Blocked (the reason is written next to it) |

- Each task is a GitHub checkbox: `- [x]` done, `- [ ]` to do. Markdown has no real colour, so the colour is carried by the emoji.
- Each phase has a status, a goal, its tasks and a **decision log** (what was decided and when).
- Phase 0 is written. **The next phases are still to be discussed with Jo**: nothing below phase 0 is a plan yet.
- Sources of ideas: [docs/brainstorm/](brainstorm/README.md) (notes from the brainstorm of 2026-12-15), the [design document](game-design.md), the [architecture](architecture/README.md).

## Overview

| Phase | Name | Status |
| --- | --- | --- |
| 0 | Setup and connections | 🟡 In progress |
| 1+ | To be discussed with Jo | ⚪ |

## Phase 0: setup and connections 🟡

**Goal**: have a machine, an engine project and tools that let Jo and the agents work without friction, before writing the first line of game code.

### Done 🟢

- [x] 🟢 **Unreal project in the repository**, on **Unreal Engine 5.9** ([ADR 0001](decisions/0001-unreal-version.md)), with Git LFS for binary assets ([ADR 0003](decisions/0003-git-lfs.md)).
- [x] 🟢 **The project compiles**: Visual Studio 2026 Community, MSVC 14.50 toolset, Windows SDK 10.0.26100.
- [x] 🟢 **Agent setup** in `.claude/`: the `developer` and `reviewer` subagents, the skills for building, testing, regenerating the project files and checking the install. Scripts in `Scripts/`: `Build.ps1`, `Test.ps1`, `GenerateProjectFiles.ps1`, `Doctor.ps1`.
- [x] 🟢 **Design documents**: game design, lore bible (in French), architecture sheets, conventions, technical decisions ([docs/](.)).
- [x] 🟢 **Brainstorm notes merged into `main`** (PR #5): 22 notes in [docs/brainstorm/](brainstorm/README.md), with a [gap analysis](brainstorm/gap-analysis.md) against the design document and the lore.

### To do ⚪

- [ ] ⚪ **Buy an SSD**: **1 TB recommended, 512 GB at minimum**. The current SSD is nearly full, and the hard disk is used only for backups. Unreal projects, the engine and the build cache are large and need a fast disk.
  - Machine for reference: RTX 2070 class graphics card, 32 GB of RAM.
- [ ] ⚪ **Connect the official Epic Unreal MCP server to Claude Code**, so agents can act in the Unreal editor (currently they cannot touch binary assets). Being prepared in another thread. 🟡 *In progress there.*
- [ ] ⚪ **Check the shader model setting** (Shader Model 6) that the editor asked for (needed for virtual shadow maps, so for the photorealistic look). To verify on Jo's machine.

### Decision log

| Date | Decision |
| --- | --- |
| 2026-12-15 | The roadmap lives in `docs/roadmap.md` and is updated at every step, decision and phase change (Jo's request). |
| 2026-12-15 | The next phases will be discussed with Jo before being written. |

### Exit criterion

Phase 0 is done when the SSD is in place, the Unreal MCP server is connected and working, and the editor opens the project with the right settings.
