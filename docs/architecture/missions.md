# Missions system: radio, schedule, urgency

The anti-FedEx core: faults arrive by radio, at any time, and the player manages a schedule. Design: [game-design.md §7](../game-design.md).

## Responsibilities

- Generate faults and **announce them by radio**, at any time.
- Keep the **schedule**: several missions in progress, the player chooses the order.
- Manage each mission's **urgency** and **countdown**.
- Trigger **cascades**: a critical fault can cause others.
- Report results (on time, late, taken by someone else) to **Economy**.

## Mission lifecycle

```
Announced ──accept──▶ Accepted ──arrive on site──▶ InRepair ──repaired──▶ Completed
    │                    │                             │
    │ decline / ignore   │ deadline passed             │ deadline passed
    ▼                    ▼                             ▼
 Declined           (stays Accepted, flagged Late)  (same, flagged Late)
```

- **[Decided]** Arriving late is never game over: the mission remains doable, but it is flagged late and pays less.
- **[Open]** What happens to a declined mission (taken by another technician, or first come first served). Both GDD leads remain possible: the `Declined` state is neutral and the outcome is a setting.

## Planned classes

| Class | Type | Role |
| --- | --- | --- |
| `UMissionSubsystem` | `UWorldSubsystem` | Mission list, generation, schedule, cascades. Events `OnMissionAnnounced`, `OnMissionStateChanged`, `OnMissionLate` |
| `FMissionInstance` | struct | A mission in progress: fault, dish, urgency, deadline, state. Pure |
| `FMissionScheduler` | pure class | Rules: when to generate a fault, deadline computation, cascade propagation. Pure, tested |
| `URadioSubsystem` | `UWorldSubsystem` | Radio message queue, priority, interruption; plays the voice and the display |
| `FRadioMessage` | struct | Sender, text (`FText`), optional clue, linked mission |

## The deadline

- **[Decided]** The deadline is computed from the player's position at announcement time: `deadline = now + estimated travel time + margin`. GDD example: 20 minutes of travel for 23 allowed.
- Travel time comes from `FRouteEstimator` (see [travel.md](travel.md)), with the van's current configuration and the weather.
- The margin depends on urgency (`Mission.Urgency.*`) and is tuned in `Data/Missions/Urgency.json`.

## Cascades

- The dependency graph between dishes comes from `USectorRegistry` (see [world.md](world.md)).
- When a critical mission passes a time threshold, `FMissionScheduler` creates the dependent missions with their own timer.
- **[Open]** What concretely triggers a cascade and how to make it readable (GDD §10, question 3).

## The radio clue and preparation

- **[Decided]** The work order is incomplete: a clue must be interpreted to guess which parts to load.
- Each `FFaultDefinition` (see [repair.md](repair.md)) carries its radio clues and likely parts. The mission only exposes the clue, never the list.

## Data

- `Data/Missions/Urgency.json`: urgency levels, deadline margin, reward, late penalty.
- `Data/Missions/RadioLines.json`: radio texts by message type.
- The faults themselves are in `Data/Repair/Faults.json`.

## Open points

- **[Open]** Several simultaneous emergencies: limit, queue, or embraced chaos (GDD §10, question 4).
- **[Open]** Tone of the radio voice: cold and procedural, or more human (GDD §8).
- **[Open]** Post office side quests: same system as missions with a `Maintenance` urgency, or a separate system.
