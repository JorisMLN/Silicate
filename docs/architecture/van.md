# Van system

The van is at once a vehicle, a mobile base, a workshop and a character (its AI). Design: [game-design.md §5](../game-design.md).

## Responsibilities

- Physical **driving**, depending on the van's configuration and the terrain.
- **Resources**: fuel, battery, wear.
- **Cargo**: limited inventory of parts and consumables, prepared before each departure.
- **Upgrades**: tires, chassis, reinforcements, turret, which change driving and capabilities.
- **Onboard AI**: dialogue, van status, advice, clues about faults.

## Planned classes

| Class | Type | Role |
| --- | --- | --- |
| `AVanPawn` | `AWheeledVehiclePawn` (Chaos Vehicles) | The drivable van. Carries the components below |
| `UVanResourcesComponent` | Component | Fuel, battery, wear. Consumption by speed, terrain, weather |
| `UVanCargoComponent` | Component | Cargo: adding, removing, consuming parts. Event `OnCargoChanged` |
| `FCargoModel` | struct | Cargo rules (capacity, weight, volume). Pure, tested |
| `UVanLoadoutComponent` | Component | Installed upgrades; computes the resulting driving profile |
| `FVanLoadout` | struct | List of upgrades and their combined effects. Pure, tested |
| `UVanAIComponent` | Component | Onboard AI: listens to other systems' events and picks a line |

## Data

- `Data/Van/Parts.json`: parts and consumables (red wire, 10 A fuse, contactor...), weight, volume, price, order lead time.
- `Data/Van/Upgrades.json`: upgrades, prices, effects (grip per terrain, consumption, cargo capacity).
- `Data/Van/AILines.json`: AI lines per event and per familiarity level (cold at first, more humor later).

## Driving and terrain

Driving goes through Chaos Vehicles. Terrain is carried by **physical materials** (`PM_SaltHard`, `PM_SaltSoft`, `PM_Sand`, `PM_Rock`), each tied to a `Terrain.*` tag. The van's driving profile (from `FVanLoadout`) gives, for each terrain, a grip, resistance and consumption multiplier. The same profile feeds trip estimation: see [travel.md](travel.md).

## The van AI

- **[Decided]** A full character, cold and technical at first, then more humorous. The humor gives hints.
- **[Lead]** Event-driven architecture: each system emits its events, `UVanAIComponent` listens, picks a line from `AILines.json` based on context and a familiarity counter. No on-the-fly text generation.
- **[Open]** What it can do on its own and its limits (GDD §5.5). It never solves a puzzle for the player.

## Open points

- **[Open]** Exact role of the turret (GDD §9).
- **[Open]** Is the van driven from an interior view, exterior view, or both.
- **[Open]** Grid inventory (part shapes) or simple weight/volume capacity.
