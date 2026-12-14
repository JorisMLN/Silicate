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
