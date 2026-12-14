# 0001: Unreal Engine 5.9

**Status:** accepted, December 2026 (revised on December 14, 2026: 5.8 → 5.9).

## Context

In December 2026, 5.8 is at its fourth hotfix (5.8.4) and 5.9 has just shipped with no hotfix yet. The project has no content yet.

The first version of this decision chose 5.8, planning to move to 5.9 after one or two hotfixes. But 5.9 is what is installed on Jo's machine, and the project has no assets yet: upgrading costs nothing today, while installing a second engine (~50 GB) for 5.8 brings nothing.

## Decision

Develop on **Unreal Engine 5.9**, following its hotfixes (5.9.x) as they ship.

## Consequences

- `EngineAssociation` is `"5.9"` in `Silicate.uproject`. The scripts in `Scripts/` find the engine from this value.
- 5.9 requires Visual Studio 2022 17.14 or later (MSVC 14.44) and the Windows 11 SDK 10.0.26100 (see [setup.md](../setup.md)). `Scripts\Doctor.ps1` checks these versions.
- Accepted risk: a fresh minor version can have bugs that its hotfixes will fix. Apply each 5.9.x hotfix when it ships.
