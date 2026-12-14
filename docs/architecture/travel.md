# Travel system

A trip is a management decision, not just transport. Design: [game-design.md §6](../game-design.md).

## Responsibilities

- Describe the **terrains** and their effect on the van.
- Describe the **route network** between places (office, dishes), with their trade-offs.
- **Estimate** a trip's time and consumption from the van, the time of day and the weather. This is used to compute mission deadlines and to advise the player.

Driving itself lives in the [Van](van.md) system.

## Terrains

- **[Decided]** Each terrain is an Unreal physical material tied to a `Terrain.*` tag (`Salt.Hard`, `Salt.Soft`, `Sand`, `Rock`).
- `Data/Travel/Terrains.json` gives, per terrain, the reference speed, the consumption and the risk of getting stuck.
- Van upgrades change these values (see `Upgrades.json`). GDD example: a van fitted for soft sand and salt crosses them fast, at the cost of other trade-offs.

## Route network

- **[Lead]** A light graph, laid out by hand on the map: waypoints (`ARouteWaypoint`) linked by segments. Each segment knows its length and its terrain mix (computed once in the editor by sampling the ground).
- The player remains free to drive anywhere: the graph is for estimation and advice, not for constraining the road.

## The estimator

`FRouteEstimator`, pure class, tested:

- Inputs: route graph, start, destination, van profile (`FVanLoadout`), conditions (night, storm).
- Output: the best routes with, for each, estimated time, fuel, battery, risk.
- Used by **Missions** (deadline), by the **van AI** ("through the soft sand we save 4 km, but we'll get stuck") and by the map interface.

## Planned classes

| Class | Type | Role |
| --- | --- | --- |
| `ARouteWaypoint` | Actor (editor) | Network point, linked to its neighbors |
| `URouteNetworkSubsystem` | `UWorldSubsystem` | Builds the graph from the points placed in the map |
| `FRouteGraph` | struct | The graph itself. Pure |
| `FRouteEstimator` | pure class | Route search and estimation. Pure, tested |
| `FTerrainProfile` | struct (DataTable row) | Effects of a terrain |

## Open points

- **[Open]** Does the player feel a trip is tight through the driving itself (soft sand, night, battery) or through a simple timer (GDD §6)? The architecture allows both: the estimator gives a forecast, actual driving can deviate from it.
- **[Open]** Dangers outside the desert during the trip (GDD §9).
