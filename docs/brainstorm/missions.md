# Missions

Legend as in the design document: **[Decided]**, **[Lead]**, **[Open]**. Source: voice brainstorm of 2026-12-15, partly **reported second-hand by a summary of an unverified speech-recognition transcript**: points marked **[Lead]** are not confirmed. Back to the [index](README.md). Existing design: [game-design.md](../game-design.md) sections 4 and 7, [architecture/repair.md](../architecture/repair.md), [architecture/missions.md](../architecture/missions.md). Related: [network.md](network.md).

Jo's naming: these are called **missions**. A repair is the main kind of mission, but there could be **other kinds** later.

## Where missions come from

- **[Decided]** The **tablet** lets the player pick the next mission **from the van**, without returning to the office each time. Example: a mission is finished, it is still daytime, the van has enough parts and fuel, so the player goes back to the van, takes the tablet, **scrolls the list of faults** and picks one; it then sets the new mission.
- **[Decided]** About **90% of the missions** are taken from the **tablet** (see above: not a board at the office), bounty-hunter style (Jo's reference: Restory on PC). The player **chooses** which to take.
- **[Decided]** **Critical** missions are **also on the tablet**, but in addition they are **announced by radio to all technicians** ("attention all technicians, there is this problem over there"). The player can **learn about it on the fly**, with a simple **key bind**, and rush to it. Example: a player who loves electrical faults hears "electrical failure in antennas at X" and heads straight there.
- This **replaces** the GDD 7 rule "main missions always arrive by radio", except for the critical broadcasts. The GDD itself has **not been edited** yet.
- **[Lead]** Each job on the tablet shows a **pre-diagnosis with a probability** (for example "dish 7: 50% electronic") that **can be wrong on site**. This links with the choice of parts to load (GDD 7: the work order is incomplete).
- **[Lead]** **Critical faults have a time limit** (consistent with the urgency scale of GDD 7).
- **[Decided]** **No network, no missions**: without signal the tablet shows **no mission** at all, and there is **no connection and no communication** ([network.md](network.md)). Jo: not having network means being in danger, so the player has to get out and **back into coverage**.
- **[Open]** What the remaining ~10% are (the story? side jobs from the post office? cascades?), what happens to the tablet job when the player has no signal ([network.md](network.md)), and whether a specialist can always find work (the tablet balances repair types).

## Subcontractor, not employee (money)

- **[Decided]** (confirms GDD and lore) The player is not a salaried employee: they are **subcontracted**. They are **paid**, which lets them improve their van, and they **own the van**.
- **[Decided]** They work through the tablet above: the player **chooses** which jobs to take or not. Jo's aim: the player must not feel dragged around ("go there", "go there"). This matches the bounty-hunting lead of the GDD for refusing a mission (section 7); the other lead ("I'm not available") is not discussed here.
- **[Decided]** **Everything costs money**: fuel, maintenance, repairs, and any service such as a rescue or a tow ([network.md](network.md)). A tow also costs **time** (confirmed: the answer "both" was about money and waiting for the truck).
- **[Open]** Amounts, pay scale, and whether a fault left aside has any penalty (GDD: none when another technician takes it).


## Repair missions: three phases

1. **[Lead] Diagnostic.** Light and narrative. The player has a **box with about 5 gauges** (power, signal, and so on). It orients the player and **sets the type of action sequences** of the next phase. There is **no failure state** in the diagnostic.
2. **[Lead] Disassembly.** It **always happens**. The fault may be **found during it** (for example a burnt fuse behind the tablet).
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
- **[Open]** Whether a specialist can always find work, and whether the tablet balances the repair types.


## Tensions to settle (Claude's remarks)

- **Teaching.** GDD 1 and 4 say each repair is a **puzzle, not a minigame**, that teaches electricity, electronics and mechanics, with **logical deduction** (multimeter, tracing a fault). A diagnostic **without failure** and repairs made of **quick-time events** teach little by themselves. Jo says this missing teaching is an **oversight to fix, not a change of the pillar**. How is still **[Open]**.
- **[Lead]** A way out, proposed to Jo by the coordinator and received with "a very good idea" (to confirm the exact content): the diagnostic stays **failure-free**, but the **gauges and the multimeter give readings to interpret**; the **AI or a reference sheet explains the principle** (for example Ohm's law); **good deduction saves time**, without ever blocking the player.
- **GDD edits.** The tablet and the radio broadcast of critical missions change GDD 7; the GDD is edited only in a separate PR.
- **Deduction.** The multimeter and circuit tracing (GDD 4, [architecture/repair.md](../architecture/repair.md) `FCircuitModel`) are not in this flow. Decide whether the circuit model still drives the faults behind the events.
