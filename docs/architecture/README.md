# Architecture: overview

How the game described in [game-design.md](../game-design.md) is split into systems, and how those systems talk to each other. This document is a **target**: nothing is coded yet. It evolves with the code, in the same PRs.

Legend: **[Decided]**, **[Lead]**, **[Open]**, as in the design document.

## Principles

1. **[Decided]** A single C++ game module (`Silicate`), split into folders by system. A separate module is created only when a real need appears (compile times, reusable plugin).
2. **[Decided]** Logic in C++, content and tuning in Blueprint and data. See [ADR 0002](../decisions/0002-cpp-and-blueprint.md).
3. **[Decided]** Separate the **model** (pure rules, testable without the editor) from the **representation** (actors, components, widgets). This is what lets an agent develop and verify a rule without opening Unreal.
4. **[Decided]** Tuning data in text (`Data/`), imported into DataTables.
5. **[Decided]** Systems talk through events (delegates) and subsystems. No direct cross-dependencies between actors of different systems.
6. **[Decided]** Shared identifiers as Gameplay Tags (urgency, terrain, resources, fault types).
7. **[Lead]** Game time is simulated by a single clock: everything that depends on time (day/night, weather, mission deadlines, deliveries) reads it instead of counting on its own.

## The systems

| System | Sheet | Role | GDD sections |
| --- | --- | --- | --- |
| World | [world.md](world.md) | Clock, day/night, weather, dish map | §6, §9 |
| Van | [van.md](van.md) | Driving, resources, cargo, upgrades, onboard AI | §5 |
| Repair | [repair.md](repair.md) | Electrical, electronic and mechanical puzzles | §4 |
| Missions | [missions.md](missions.md) | Radio, schedule, urgency, deadlines, cascades | §7 |
| Travel | [travel.md](travel.md) | Terrains, routes, trip time estimation | §6 |
| Economy | [economy.md](economy.md) | Money, reputation, office, orders, post office | §5.3, §7 |
| Save | in [economy.md](economy.md#save) | Persisting the game state | — |

## Dependencies

An arrow `A → B` means "A uses B". No cycles: when B must react to A, B listens to an event from A.

```
                 ┌────────────┐
                 │   World    │  clock, weather, map
                 └────────────┘
                   ▲   ▲   ▲
        ┌──────────┘   │   └──────────┐
  ┌──────────┐   ┌──────────┐   ┌──────────┐
  │  Travel  │──▶│   Van    │◀──│  Repair  │
  └──────────┘   └──────────┘   └──────────┘
        ▲              ▲              ▲
        │        ┌──────────┐         │
        └────────│ Missions │─────────┘
                 └──────────┘
                       │
                       ▼
                 ┌──────────┐
                 │ Economy  │
                 └──────────┘
```

- **Missions** is the conductor: it asks **Travel** for an estimate to compute a deadline, opens a **Repair** on arrival, and reports the result to **Economy**.
- **Repair** consumes parts from the **Van**'s cargo.
- **Travel** reads the **Van**'s configuration (tires, chassis) and the **World**'s state (night, storm).
- The **van AI** is nobody's dependency: it listens to every system's events and comments.

## Where each thing lives in Unreal

| Need | Unreal tool | Example |
| --- | --- | --- |
| Global game state that survives map changes | `UGameInstanceSubsystem` | `UEconomySubsystem` |
| State tied to the loaded map | `UWorldSubsystem` | `UWorldClockSubsystem`, `UMissionSubsystem` |
| Behavior attached to an actor | `UActorComponent` | `UVanCargoComponent` |
| Pure rules | `F...` struct / class | `FCircuitModel`, `FRouteEstimator` |
| Tuning | DataTable imported from `Data/` | `DT_Parts`, `DT_FaultTypes` |
| Identifiers | Gameplay Tags | `Terrain.Salt.Soft` |

## Minimal prototype

The first milestone (GDD question 6) validates the full loop with the bare minimum: one dish, one drivable van, one trip with two routes, one electrical puzzle, one mission received by radio with a deadline. See [roadmap.md](../roadmap.md).
