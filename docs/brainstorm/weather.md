# Weather

Legend as in the design document: **[Decided]**, **[Lead]**, **[Open]**. Source: voice note from Jo, 2026-12-17 (speech recognition, so wording may be slightly off). First pass: Jo expects this note to grow. Back to the [index](README.md).

## Dynamic weather

- **[Lead]** A fairly dynamic weather system, especially in the mountains but also in the desert.
  - Desert: mostly wind, maybe a little rain.
  - Mountains: wind and rain.

## Forecast bulletin

- **[Lead]** A weather bulletin shown as a timeline, per zone. It tells the player what is coming in the zone they are in ("in 10 minutes, 8 minutes, 7 minutes...", this or that episode), and it scrolls forward as time passes.
- **[Lead]** The bulletin depends on the network. With network, it is available and can alert the player. Without network, it does not exist (it is no longer displayed) and the player can no longer foresee what is coming. Example: in the mountains, the network drops, the bulletin disappears.

## Relays

- **[Lead]** The player tries to "reach" some high points to place a relay there, to improve the network in the mountains.

## Open questions

- **[Open]** Weather types, intensity and effects on driving, repairs and the van (see [game-design.md](../game-design.md), section 6).
- **[Open]** Forecast horizon, how the timeline is displayed and how alerts are raised.
- **[Open]** Network model: how coverage is computed per zone and terrain, and how the signal drops. See also network.md, storms.md and radio.md if they exist on `main` by then.
- **[Open]** Relay mechanic: how high points are reached, whether relays cost resources, whether weather can damage them.
- **[Open]** Link with section 7 of the design document: the network also matters for radio missions.
