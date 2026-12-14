# 0002: logic in C++, content in Blueprint, data in text

**Status:** accepted, December 2026.

## Context

The project is developed by one person with the help of agents (Claude Code). Blueprints and Unreal assets are binary files: an agent can neither read, diff nor edit them. C++, config and JSON/CSV files are text.

## Decision

- All **game logic** is in C++, in the `Silicate` module.
- **Blueprints** inherit from the C++ classes and are used to assemble content (meshes, sounds, effects) and tune values.
- **Tuning data** (faults, parts, upgrades, scales) lives in text in `Data/` and is imported into DataTables.
- **Rules** are written as pure models, testable with automation tests without opening a map.

## Consequences

- An agent can develop, review and test almost an entire system.
- Each PR lists the steps to do in the editor (create a child Blueprint, reimport a DataTable).
- Prototyping an idea quickly in Blueprint remains possible, but a validated rule is moved to C++.
- Microsoft's C++ compiler (MSVC, installed through Visual Studio) is required and builds take time. The code editor is VS Code, see [docs/setup.md](../setup.md).
