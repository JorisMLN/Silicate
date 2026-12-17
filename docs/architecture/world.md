# World system: clock, day/night, weather, map

Shared foundation: everything that depends on time or place reads it here. Design: [game-design.md §6 and §9](../game-design.md).

## Responsibilities

- Advance **game time** and convert it to time of day.
- Drive the **day/night cycle** (sun, temperature, available solar energy if it exists).
- Simulate the **weather**: salt storms, sand storms, wind.
- Describe the **map**: dishes, sectors, zones (safe desert, dangerous foothills), company office.

## Planned classes

| Class | Type | Role |
| --- | --- | --- |
| `UWorldClockSubsystem` | `UWorldSubsystem` | Game time, time scale, time of day, events `OnHourChanged`, `OnDayStarted`, `OnNightStarted` |
| `FWorldTime` | struct | Game time in simulated seconds, day/hour conversions. Pure, tested |
| `UWeatherSubsystem` | `UWorldSubsystem` | Current and forecast weather, storm start and end events |
| `FWeatherModel` | struct | Storm generation and evolution from a seed. Pure, tested |
| `ADish` | Actor | A dish on the map: identifier, sector, dependencies, state (in service, faulty) |
| `USectorRegistry` | `UWorldSubsystem` | List of dishes and sectors, dependency graph between dishes (for cascades) |
| `ASafetyZoneVolume` | Volume | Zone and danger level (desert ~99% safe, outside the desert ~90% trouble) |

## Data

- `Data/World/Dishes.json`: dishes (identifier such as `Relay424`, sector, dishes it depends on).
- `Data/World/WeatherProfiles.json`: storm frequency and intensity, modifiers (visibility, grip, top speed).

## Events emitted

`OnHourChanged`, `OnDayStarted`, `OnNightStarted`, `OnStormStarted`, `OnStormEnded`, `OnDishStateChanged`.

## Open points

- **[Open]** Time scale: how many real minutes per game day. Depends on trip pacing (GDD §6, "neither an hour nor a minute"). Must remain a setting.
- **[Open]** Weather scripted by missions, random, or both.
- **[Open]** Map size and progression by sectors (GDD §10, question 5).

## Dev map (development tool)

A small window with a top-down map of the landscape and the player's vehicle on it, to find one's way while developing. Not a player-facing map: it is compiled out of Shipping builds.

- `UDevMapSubsystem` (`UWorldSubsystem`, game worlds only): at begin play it finds the `ALandscapeProxy` actors, takes their complete bounds and photographs them with a top-down orthographic scene capture into a render target. **Nothing is baked**: a terrain regenerated from a new heightmap is picked up on the next Play (or with `Silicate.DevMap.Refresh`).
- `FMapProjection` (pure model, tested in `Silicate.World.MapProjection.*`): world X/Y to map UV and back, texture size from the bounds. Convention: world -Y is up (north) on the map, as in the heightmap image the landscape is imported from, and world +X is right (east).
- `SDevMapWidget` (Slate, `Private/UI/`): draws the texture, an arrow (position and heading of the possessed pawn) its coordinates in metres, and the lowest and highest terrain altitude. It is added to the game viewport and never takes input.
- Controls: key `M` shows or hides it; console `Silicate.DevMap.Toggle`, `Silicate.DevMap.Refresh`; CVars `Silicate.DevMap.AutoShow` (default 1), `Silicate.DevMap.SizePx` (420), `Silicate.DevMap.Resolution` (2048).
- Known limit: with World Partition, only the landscape tiles loaded at capture time appear on the map. `Silicate.DevMap.Refresh` after driving re-photographs what is loaded.
