# CLAUDE.md: guide for agents

Claude Code (and any other agent) working on Silicate reads this file first. It says what to read, how the project is organized and what an agent can or cannot do. Humans can read it too: it is the project map.

## The project in brief

Silicate is a single-player game on **Unreal Engine 5.9**, developed by one person (Jo), who is new to Unreal. The player is a transhuman technician repairing radio telescopes in a salt desert with a workshop van. Pillars: educational repair puzzles, van management, a schedule of faults with varying urgency, solitude.

Before any gameplay task, read:

1. [docs/game-design.md](docs/game-design.md): the design (what is decided, a lead, or open).
2. [docs/architecture/README.md](docs/architecture/README.md): how the game is split into systems.
3. The sheet of the relevant system in `docs/architecture/`.
4. [docs/conventions.md](docs/conventions.md): naming, folders, style.

The lore is in [docs/lore.md](docs/lore.md) (in French). Technical decisions are in [docs/decisions/](docs/decisions/).

## Golden rule: never settle an [Open] point

The docs mark each point **[Decided]**, **[Lead]** or **[Open]**. An agent:

- implements what is **[Decided]**;
- may implement a **[Lead]**, flagging it in its PR;
- **never** settles an **[Open]** point: it leaves it configurable, or asks Jo.

The lore bible, written in French, uses the same markers in French: **[Décidé]** = [Decided], **[Ouvert]** = [Open], "Piste" = lead.

When a decision is made along the way, record it in the relevant doc (and in `docs/decisions/` if it is technical).

## What an agent can and cannot do

Unreal stores much of the project in binary files (`.uasset`, `.umap`). An agent can neither read nor edit them. Hence the split:

| An agent can | Jo does in the editor |
| --- | --- |
| Write and review C++ (`Source/`) | Create child Blueprints of the C++ classes |
| Edit config (`Config/*.ini`, Gameplay Tags) | Build maps, place actors |
| Write text data (`Data/*.json`, `*.csv`) | Reimport data into their DataTables |
| Write automation tests | Tune art, sound, lighting |
| Write docs | Playtest the feel |

Consequences for the code:

- **All game logic is in C++.** Blueprints assemble content and tune values; they do not carry rules.
- **Tuning data lives in text** in `Data/` (JSON or CSV) and is imported into DataTables. No magic values hidden in a binary asset.
- **Rules are testable without the editor**: separate the model (pure C++ structs and classes, no world or actor) from its representation (actors, components, widgets). See [docs/architecture/README.md](docs/architecture/README.md).
- When a task needs a step in the editor (create a Blueprint, hook up an asset), the agent writes it in its PR description, under "To do in the editor".

## Repository layout

```
Silicate.uproject        Unreal project (engine 5.9)
Source/Silicate/         Single C++ game module
  Public/ Private/       Headers and implementations, organized by system (see conventions)
  Private/Tests/         Automation tests
Config/                  Engine settings and Gameplay Tags (text)
Content/                 Unreal assets (binary, Git LFS): never modified by an agent
Data/                    Game data in text (faults, parts, upgrades...)
docs/                    Design, lore, architecture, conventions, decisions
Scripts/                 PowerShell scripts: build, test, regenerate, diagnose
.claude/                 Shared Claude Code settings, skills and subagents
```

## Build and test

These commands run on Jo's machine (Windows). The scripts in `Scripts/` find the engine on their own: they read the version in `Silicate.uproject` and look up its folder in the Windows registry. To force another engine, set `SILICATE_UE_ROOT`. Run them from the repository root, in PowerShell:

| Need | Command | Claude Code skill |
| --- | --- | --- |
| Build the editor | `.\Scripts\Build.ps1` | `/build` |
| Run the tests (no window) | `.\Scripts\Test.ps1 [-Filter Silicate.Repair]` | `/test` |
| Regenerate the VS Code workspace | `.\Scripts\GenerateProjectFiles.ps1` | `/generate-project-files` |
| Check the install (engine, MSVC, SDK) | `.\Scripts\Doctor.ps1` | `/doctor` |

An agent's loop after changing `Source/`: build, then test, before proposing the PR. After adding or removing a C++ file, also regenerate the workspace.

The `.claude/` folder holds the shared Claude Code settings (`settings.json`: permissions), these skills and the subagents. The permissions allow without asking: the scripts above, reading git, local commits, and editing `Source/`, `Config/`, `Data/`, `docs/`, `Scripts/`. They ask before any `git push`, merge or change to `.claude/`. They forbid any write to `Content/` and binary assets. Personal settings: `.claude/settings.local.json` (ignored by Git).

### Subagents

`.claude/agents/` defines two subagents, to be chained for a coding task:

1. **`developer`** (Sonnet model, fast and cheap): implements, builds, tests and commits locally.
2. **`reviewer`** (Opus model, more rigorous, read-only): reviews the diff against `main` with an Unreal checklist (garbage collection and `UPROPERTY`, macros, performance, project architecture, tests) and returns a report ranked by severity.

If the reviewer says "needs work", send its report back to the developer, then review again. To invoke them: "use the developer agent to…", then "have the reviewer agent review it".

The code editor is **VS Code** (see [docs/setup.md](docs/setup.md)). In the Unreal editor, *Tools > Refresh Visual Studio Code Project* does the same as `GenerateProjectFiles.ps1`. In VS Code, the `SilicateEditor Win64 Development Build` task (*Terminal > Run Build Task*) builds, and the `Launch SilicateEditor (Development)` launch configuration starts the editor under the debugger.

**Unreal MCP (experimental, optional):** `.mcp.json` declares Epic's official editor MCP server (`unreal-mcp`, `http://127.0.0.1:8000/mcp`). It works only on Jo's machine, with the editor open and the server started, and Claude Code launched from the repository root. Setup, safety and open checks: [docs/unreal-mcp.md](docs/unreal-mcp.md). Keep per-tool approvals on; MCP calls can modify assets that the `Content/` write rule does not cover.

**Agent in the cloud:** the engine is not installed there, so building is impossible. The agent says so clearly in its PR ("not built") and Jo builds, or the agent works through a session on Jo's machine.

## Way of working

- One task = one branch = one PR. Never push to `main`, never merge without Jo's approval.
- Small PRs: one system or feature at a time.
- PR description: what changes, how to test it, what remains to do in the editor, [Open] points encountered.
- Commit messages in English, imperative mood ("Add the circuit model").
- Update the architecture doc in the same PR as the code that contradicts it.
- **Keep [docs/roadmap.md](docs/roadmap.md) up to date at every step, decision and phase change**, in the same PR as the work. It is a living document, not a one-time plan. Format (Jo's rule): phase titles in **bold**, steps as bullet lists below (sub-bullets allowed); a done step is marked ✅ and ~~struck through~~; when every step of a phase is done, mark the phase title the same way (✅ ~~**Phase title**~~), so that one glance shows which phases are complete, in progress or untouched. Add decisions to the phase's list of decisions.
- Language: English everywhere (code, comments, docs, commits, PRs), except the lore bible `docs/lore.md`, which stays in French.
- Jo is new to Unreal: explain errors and Unreal concepts simply when reporting to Jo.
