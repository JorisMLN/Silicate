# Conventions

Rules shared by code, assets and data. They follow the [Unreal coding standard](https://dev.epicgames.com/documentation/unreal-engine/epic-cplusplus-coding-standard-for-unreal-engine) unless stated otherwise.

## Language

- **English everywhere**: code identifiers, comments, docs, commit messages, PRs, agent and command names.
- Single exception: the lore bible [lore.md](lore.md) stays in French.
- Player-facing text: never hard-coded, always through `FText` and string tables (localization planned).

## C++

### Unreal prefixes

| Prefix | For | Example |
| --- | --- | --- |
| `A` | Actor | `AVanPawn`, `ARepairStation` |
| `U` | UObject, component, subsystem | `UVanCargoComponent`, `UMissionSubsystem` |
| `F` | Struct or plain C++ class | `FCircuitModel`, `FMissionInstance` |
| `E` | Enum (`enum class`) | `EMissionState` |
| `I` | Interface | `IRepairable` |

### Layout

One subfolder per system, the same in `Public/` and `Private/`:

```
Source/Silicate/
  Public/Core/        Public/Van/       Public/Repair/
  Public/Missions/    Public/Travel/    Public/World/
  Public/Economy/     Public/UI/
  Private/...         (same split)
  Private/Tests/<System>/
```

System names match the sheets in [architecture/](architecture/README.md).

### Model and representation

- The **model** (rules, state, computations) is an `F...` struct or class with no dependency on the world (`UWorld`), actors or rendering. It is unit-testable.
- The **representation** (actor, component, widget) owns a model, forwards the player's actions to it and displays its state.
- Systems communicate through **delegates** (`DECLARE_DYNAMIC_MULTICAST_DELEGATE...`) and **subsystems**, not through direct cross-references.

### Style

- Tabs, braces on their own line (Unreal style). See `.editorconfig`.
- `UPROPERTY` exposed to the editor: `EditDefaultsOnly` for tuning, `VisibleAnywhere` for observable state, category = system name (`Category = "Van"`).
- No `Tick` without a reason: prefer timers and events.
- Logging through `LogSilicate` (or one category per system when the volume justifies it).

## Tests

- Unreal automation tests in `Private/Tests/<System>/`, test name `Silicate.<System>.<Case>` (e.g. `Silicate.Repair.FuseBlowsOnOvercurrent`).
- Every model rule has at least one test. Model tests need no world (`EditorContext | EngineFilter`).

## Assets (Content/)

All game content under `Content/Silicate/`, organized by system then by type:

```
Content/Silicate/
  Maps/          Van/          Repair/        Dishes/
  Missions/      Environment/  UI/            Audio/
  Data/          (DataTables imported from Data/)
  Core/          (GameMode, PlayerController, global settings)
```

Asset prefixes:

| Prefix | Type | Prefix | Type |
| --- | --- | --- | --- |
| `BP_` | Blueprint | `L_` | Map (level) |
| `WBP_` | Widget Blueprint | `DT_` | DataTable |
| `DA_` | Data Asset | `SM_` | Static Mesh |
| `SK_` | Skeletal Mesh | `M_` / `MI_` | Material / instance |
| `T_` | Texture | `PM_` | Physical material |
| `IA_` / `IMC_` | Input Action / Mapping Context | `S_` / `SC_` | Sound / Sound Cue |

## Data (Data/)

- JSON or CSV files, one per DataTable: `Data/<System>/<Name>.json` ↔ `Content/Silicate/Data/DT_<Name>`.
- Each file matches an `F...Row : public FTableRowBase` struct in the code. Changing the struct means updating the file in the same PR.
- Row identifiers in English `PascalCase` (`RedWire`, `Fuse10A`).

## Gameplay Tags

- Declared in `Config/DefaultGameplayTags.ini` (text, editable by an agent).
- Hierarchy `System.Category.Value`: `Mission.Urgency.Critical`, `Terrain.Salt.Soft`, `Resource.Fuel`.
- Always a `DevComment` that points to the design doc.

## Git

- One branch per task, PR to `main`, merged after Jo's review.
- Commits in English, imperative mood ("Add the circuit model"), one idea per commit.
- Binary assets in Git LFS (see `.gitattributes`). For a map or asset worked on for a long time, lock it: `git lfs lock Content/Silicate/Maps/L_Prototype.umap`.
