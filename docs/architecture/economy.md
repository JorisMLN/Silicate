# Economy system, and save

Money, reputation, supply. Design: [game-design.md §5.3 and §7](../game-design.md).

## Responsibilities

- The player's **money** (a subcontractor: they pay for their van and parts).
- **Reputation** with the company: it drives profitability (mission pay), never survival.
- **Company office**: ordering parts with a delivery lead time.
- **Post office**: delivery of personal purchases, side quests, robot clerk.

## Planned classes

| Class | Type | Role |
| --- | --- | --- |
| `UEconomySubsystem` | `UGameInstanceSubsystem` | Money, reputation, history. Listens to mission results |
| `FReputationModel` | struct | Reputation and pay rules. Pure, tested |
| `UOrderSubsystem` | `UWorldSubsystem` | Orders in progress, delivery when due (reads the World clock) |
| `AStorefront` | Actor | Company office and post office: interaction points |

## Data

- `Data/Economy/Reputation.json`: scales (gain per on-time mission, loss per delay, effect on pay).
- Part prices and lead times are in `Data/Van/Parts.json`.

## Save

- `USilicateSaveGame` (`USaveGame`) holds each system's state, as structs.
- **[Decided]** Each system can serialize its model (`FMissionInstance`, `FCargoModel`, `FVanLoadout`...): a direct benefit of the model / representation split.
- **[Open]** Free save, autosave, or only at the office.

## Open points

- **[Open]** Exact scales and durations (GDD §7: "to be decided later").
- **[Open]** Personality of the post office robot (GDD §8).
