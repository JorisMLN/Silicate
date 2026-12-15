# Communication network

Legend as in the design document: **[Decided]**, **[Lead]**, **[Open]**. Source: voice brainstorm of 2026-12-15 (speech-recognition transcript, wording may be slightly off). Back to the [index](README.md). Related: [places.md](places.md) (the base and its mast), [van.md](van.md) (losing the van, rescue call), [GDD section 7](../game-design.md) (missions arrive by radio).

## The signal

- **[Lead]** The "network" in the sense of communication. Like a phone, the van shows a **signal level** (Jo's example: 5 bars) for the link with the office.
- **[Lead]** The big mast of the base ([places.md](places.md)) is also the **visual beacon**: visible from far away across the desert, with small lights like those on ships and planes (**green and red, right and left**) so the player can tell where they are relative to it. In the lore it also guides the supply capsules (Jo: "that's lore, never mind").
- **[Lead]** **Coverage by zone**, reinforcing the contrast between the two zones ([places.md](places.md)):
  - in the salt desert: full signal (flat, open, you see things coming, everything is reachable);
  - in the foothills facing the desert: still full signal;
  - deeper in the mountains: the signal can be **degraded** or **lost completely**, depending on where you are.
- **[Open]** How coverage is computed (zones painted by hand, line of sight to the mast, distance), and how it shows (bars in the van, static on the radio).

## Calling for help

- **[Lead]** The main use Jo has in mind: **calling the office for help**. Example: the van is wrecked, but the player is in no immediate danger. With signal, they tell the office "I smashed my van, send someone". Who comes: likely the **mechanic, as a tow truck**, to pick up the player and the van, or only the player, depending on the case.
- **[Lead]** Without signal (deep in the mountains) this is much harder, much longer, or **impossible**.
- Consistent with [van.md](van.md): the rescue is possible but **very costly**, and it must never feel normal to wreck the work tool.
- **[Open]** Cost, delay (a trip for the tow truck), whether the van is recovered or lost, what happens to the cargo, and whether the tow truck can come into the mountains at all.

## Mountain hazards (added in this discussion)

- **[Lead]** Besides enemies: the van can **fall into a ravine** (driving matters more), and there are **rockfalls**, on top of fauna, flora and the archaic species ([places.md](places.md)).
- Jo's intent: in the mountains, losing the link adds to the danger. The desert is safe, flat and connected; the mountains are hazardous and cut off.

## Other uses of communication

- **[Open]** Jo has no vision yet of what else comms are for in gameplay.
- **[Open]** Missions arrive by radio at any time ([GDD 7](../game-design.md), **[Decided]**). With no signal, what happens to a mission announcement: it waits until signal returns, it is lost, or it reaches the van anyway? This also touches the deadline countdown and reports to the office.
- **[Open]** The van AI could warn about weak signal, or suggest turning back ([van-ai.md](van-ai.md)). Not discussed.
