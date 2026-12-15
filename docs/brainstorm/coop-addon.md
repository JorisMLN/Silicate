# Co-op add-on (future idea, not V1)

Legend as in the design document: **[Decided]**, **[Lead]**, **[Open]**. Source: voice brainstorm of 2026-12-15, Jo's own words as quoted by the coordinator (speech-recognition transcript). Back to the [index](README.md). **Status: Future, [Lead]**: an idea for **after the release**, to **keep in mind**, not to build now.

## Scope

- **[Decided]** **Clearly not for a V1 and not for a release.** The game is a **solo game** first.
- **[Lead]** Possibly later, an **add-on** that adds **co-op for the endgame only**. The rules of the game do not change.
- **[Decided]** Not an MMO: it would be **instanced**, with groups of **2 to 5 players**.

## The idea

- **[Lead]** A **new zone**, like a **New Game Plus for several players**: players bring **their van, their character and their upgrades** from their solo game.
- **[Lead]** Geography: to the **south**, the desert and mountains seem to sit on a **plateau** that **drops very low**. At the bottom, a **large plain with infrastructure**.
- **[Lead]** Access: a **new office at the top of the cliff**. Once players are **grouped**, they **cannot go back to the desert**, and a huge **elevator** brings them and their **2 to 5 vans** down to the plain. They can go together in one van, or climb into someone else's van.
- **[Lead]** Missions: **particularly dangerous repairs** on **large structures** that **need several people**, for example restoring power while repairing a mechanical part and rebooting the electronics at the same time.
- **[Lead]** Roles: some technicians act as **backup**: bringing equipment (too heavy to carry in one go), or **defending** because monsters often come: a player good at FPS with a good weapon can help the others, for example **blocking a door with a weld spot**.

## Consequences to keep in mind (Claude's remarks, not decided)

- Solo-first choices that would be costly to undo for co-op: **save format** ([save.md](save.md)), **a single game clock** and **hidden friendship scores** ([van-ai.md](van-ai.md)) in a multi-player world, and **storm game rules** ([storms.md](storms.md)). Not a reason to build co-op now, only to keep the **model separate from the representation** ([architecture/README.md](../architecture/README.md)).
- **[Open]** Everything else: network model, how the van AI behaves with several players, how reputation and the tablet work in a group ([reputation.md](reputation.md), [missions.md](missions.md)), and whether the no-return rule is a lock.
