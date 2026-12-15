# Repairs and missions

Legend as in the design document: **[Decided]**, **[Lead]**, **[Open]**. Source: voice brainstorm of 2026-12-15 (12:01 to 12:19), **reported second-hand by a summary of an unverified speech-recognition transcript**: everything here is a **[Lead]** until Jo confirms. Back to the [index](README.md). Existing design: [game-design.md](../game-design.md) sections 4 and 7, [architecture/repair.md](../architecture/repair.md).

## Three phases of a repair

1. **[Lead] Diagnostic.** Light and narrative. The player has a **box with about 5 gauges** (power, signal, and so on). It orients the player and **sets the type of action sequences** of the next phase. There is **no failure state** in the diagnostic.
2. **[Lead] Disassembly.** It **always happens**. The fault may be **found during it** (for example a burnt fuse behind a board).
3. **[Lead] Repair, replace, close.**

## How the actions work

- **[Lead]** Inspiration: the game **Restory** (jobs of cleaning and repair), but **lighter**. Instead of moving a cursor to each screw, the player **points roughly at a zone** and enters a **key sequence** (a quick-time event, for example "UI"). The **screwdriver finger** (see [character.md](character.md)) makes it faster.
- **[Lead]** **Each action type has its own quick-time event** (reference: Clair Obscur). Variation between repairs comes from **different sequences of actions**, not from new mechanics.
- **[Lead]** The **order matters but is intuitive**, with **highlighted parts**.
- **[Lead]** Depending on the diagnostic: **electronic** faults (unscrew, unclip...) and **mechanical** faults (nuts, swapping parts).
- **[Lead]** **Two modes**: **guided** (just follow the events) and **free** (the player picks parts with a cursor; a wrong order is refused). They are **strictly equal in game**: no better pay, no better outcome. The free mode is rewarded only by **achievements** (Steam, possibly hidden).
- **[Lead]** **Critical faults have a time limit** (consistent with the urgency scale of GDD 7).

## Skills

- **[Lead]** Skill progression **per repair type**, like in Cyberpunk 2077. Specializing (for example in electronics) makes the events **faster and more forgiving**.
- **[Open]** Whether a specialist can always find work, and whether the board balances the repair types.

## Missions come from a board

- **[Lead]** About **90% of the missions are picked on a board**, bounty-hunter style (Jo's reference: Restory on PC). They are **not announced by radio**. See [missions-and-money.md](missions-and-money.md).
- **[Lead]** Each job shows a **pre-diagnosis with a probability** (for example "dish 7: 50% electronic") that **can be wrong on site**. This links with the choice of parts to load (GDD 7: the work order is incomplete).
- **[Open]** What the remaining ~10% are (urgent radio calls, cascades, the story?).

## Tensions to settle (Claude's remarks)

- **Teaching.** GDD 1 and 4 say each repair is a **puzzle, not a minigame**, that teaches electricity, electronics and mechanics, with **logical deduction** (multimeter, tracing a fault). A diagnostic **without failure** and repairs made of **quick-time events** teach little by themselves. Either the teaching moves to the diagnostic (gauges that really mean something) and to the fault itself, or the pillar changes. Jo should choose consciously.
- **Radio.** GDD 7 states that main missions **always arrive by radio** (**[Decided]**). The board contradicts it for ~90% of jobs. The GDD should be edited only after Jo confirms.
- **Deduction.** The multimeter and circuit tracing (GDD 4, [architecture/repair.md](../architecture/repair.md) `FCircuitModel`) are not in this flow. Decide whether the circuit model still drives the faults behind the events.
