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
### The tow truck is a physical vehicle

- **[Decided]** Everything costs **money and time** (Jo: "both"): the call is not free and not instant.
- **[Decided]** The tow truck **physically leaves the office** and drives to the player. It is not something that pops out of the sky. Even if it is boosted and fast in the desert, it takes time.
- **[Lead]** The player has an **indicator of the distance** between themselves and the tow truck.
- **[Lead]** The truck **tracks the ping of the van** (that is what it follows) and heads there. It also has a **detection radius** around itself: if the player later loses the signal but manages to get close to the truck, the truck **stops** for them instead of rushing blindly to a point.
- **[Decided]** Once brought back, the player **pays the fees** of the tow truck.
- If the van was destroyed, the player has to **buy a van again** (see [van.md](van.md)).
- **[Open]** The price and the speed of the truck, whether it can follow the player on foot (the ping is the van's), what limits where it can go (mountains, ravines, soft salt), and what happens to the cargo.

- **[Decided]** During a **storm**, the network goes down completely ([storms.md](storms.md)).

- The radio itself is described in [radio.md](radio.md).

## Mountain hazards (added in this discussion)

- **[Lead]** Besides enemies: the van can **fall into a ravine** (driving matters more), and there are **rockfalls**, on top of fauna, flora and the archaic species ([places.md](places.md)).
- Jo's intent: in the mountains, losing the link adds to the danger. The desert is safe, flat and connected; the mountains are hazardous and cut off.

## Other uses of communication

- **[Open]** Jo has no vision yet of what else comms are for in gameplay.
- **[Decided]** **No network, no missions**: the mission tablet of the van ([missions.md](missions.md)) shows nothing without signal, and there is no connection and no communication at all. **Losing signal means being in danger**: the player must get back into coverage. This reinforces the contrast between the safe, connected desert and the cut-off mountains.
- **[Open]** Whether critical radio broadcasts are missed without signal, and the effect on deadlines and reports to the office.
- **[Open]** The van AI could warn about weak signal, or suggest turning back ([van-ai.md](van-ai.md)). Not discussed.
