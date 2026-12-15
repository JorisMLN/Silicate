# Gap analysis: brainstorm versus GDD and lore

> Update 2026-12-15, later: repair flow and job tablet were then discussed, see [missions.md](missions.md). That partly fills gap 1 and gap 2 below, and proposes a way out of contradiction 1 (job tablet instead of radio), and drops the teaching pillar (see section 0).

Done on 2026-12-15 at Jo's request: reread [game-design.md](../game-design.md) and [lore.md](../lore.md), compare with all the brainstorm notes ([index](README.md)), and list what was never discussed and what contradicts. This is Claude's analysis, not a decision. Nothing in the GDD or the lore has been edited.

## 0. Decision that changes the GDD

- **[Decided]** **The game is not educational.** Jo (2026-12-15 call): the goal is not to learn something; there is **no teaching in the missions note** and no teaching plan. This **drops the GDD pillar 1** ("repair puzzles that teach without looking like lessons", also in the vision, section 4 and the lore summary line about popularizing electricity, electronics and mechanics). The GDD, the README and the architecture sheet [repair.md](../architecture/repair.md) have **not been edited yet**: they should be, in a separate PR, once Jo says so. Repairs stay believable and satisfying, but there is no learning objective.

## 1. Never discussed (GDD and lore topics with no brainstorm note)

**Core of the game**
1. **Repair puzzles** (GDD 4, pillar 1): puzzle format, difficulty progression, fault catalog. The teaching plan was dropped (section 0). Only the first-person manipulation was touched. This is the biggest gap: it is the heart of the game and the first block to prototype ([work-blocks.md](work-blocks.md)).
2. **Urgency scale, deadlines, cascades, several emergencies at once** (GDD 7 and question 10): not revisited. The brainstorm only touched job choice ([missions.md](missions.md)).
3. **Reputation and income** (GDD 7, lore 6): *(partly covered in [reputation.md](reputation.md): expertise levels and what reputation unlocks.)* Still open: how reputation moves up and down, and income amounts.
4. **Progression** (GDD question 5): *(partly answered in [progression.md](progression.md): no closed zones, no levels, gear is the progression, warnings instead of bans.)* Still open: how the game measures "too dangerous", what unlocks over time, and whether the map grows.
5. **Minimal prototype scope** (GDD question 6, [roadmap.md](../roadmap.md)): the roadmap has not been updated with the first-person choice.
6. **Weather** (GDD 6): *(storms now covered in [storms.md](storms.md): cyclic night event.)* Still not discussed: other weather (dust, fog, rain), and effects on driving outside storms.
7. **Trip feel** (GDD 6, **[Open]**): whether driving really changes the time or is a timer. Related to the huge-but-shrinking desert.
8. **Radio voice** (GDD 8, **[Open]**; scope of the radio now in [radio.md](radio.md)) and **personalities of the bots** (office contact, mechanic, body doctor): only a few traits so far.
9. **Overall tone** (lore 8.2, **[Ouvert]**): melancholic or melancholic-plus-humor. The AI humor and the lavender lean to the second, but it was never said.
10. **Supply details** (GDD 5.3): lead times, ordering, delivery by the landing pad were touched ([places.md](places.md)) but not the rules.
11. **Save system**: *(now in [save.md](save.md).)* Still open: limits on manual saves, saving mid-repair, quit behaviour.
12. **World structure**: one large map or separate zones (asked in [work-blocks.md](work-blocks.md)), not answered.
13. **Interface**: *(now in [interface.md](interface.md).)* Still open: diegetic or HUD for signal, time and the van screens.
14. **Audio**: *(now in [audio.md](audio.md).)* Still open: which moments get a real theme, and the music of the mountains and the storm.
15. **Look of the character, level of realism, scale of the art production** (stylized versus photorealistic): still open.
16. **Enemy types and the turret's exact role** (GDD 9, **[Open]**): partly answered (fauna, archaic civilisation, auto turret, heavier weapon) but no combat model: does the player fight on foot at all?

**Lore left unanswered**: why the character chose eternal life; whether the "or almost" of the contract ever matters; what Interstellar Com Corp wants beyond the contract; what the archaic species is and why it opposes the player.

Also recorded in [npcs-and-story.md](npcs-and-story.md): narration style (slow, contemplative), no difficulty levels, early-game pacing deferred, endings and long-term goals not yet written.

## 2. Contradictions and tensions to settle

1. **Missions by radio versus job choice and no signal.** *(No signal = no missions, decided; settled in [missions.md](missions.md): tablet for ~90%, critical ones also broadcast by radio; the GDD still has to be edited.)* GDD 7 says main missions *always* arrive by radio at any time; the brainstorm adds bounty-style choice and loss of signal in the mountains. Needs one clear rule (see [network.md](network.md), [missions.md](missions.md)).
2. **Night visibility.** GDD 6 lists visibility as a night factor; the brainstorm says night is always bright. Night then matters through cold and the need to return to the van, not through darkness. Decide if that is intended ([day-night-and-rest.md](day-night-and-rest.md)).
3. **Trip length.** GDD 6: a trip must not be an hour nor a minute. With a 1h30 day, a 20-minute trip is a fifth of a day. The numbers must be checked together (day length, trip times, rest every few cycles).
4. **How many NPCs.** GDD 8: only two or three bots. The base now has an office contact, a busy robot, a van mechanic and a body doctor, plus the van AI. Fine if kept small, but it is above the original number.
5. **Rare dangers versus many.** GDD 9 asks for "rare, memorable dangers, not constant fights". The mountains now bring fauna, flora, an archaic civilisation, ravines, falling trees and bunkers. Risk of drifting to a combat game; keep to the original intent or change it on purpose.
6. **Art direction.** GDD 3 says "stylized photorealistic"; the brainstorm says photorealistic, plus a reduced palette. These must be reconciled with solo-developer production limits.
7. **Death rules.** Van lost: no game over. Body lost: game over, no respawn. Coherent, but the downed state and the van lifeline ([van-ai.md](van-ai.md)) soften it; check that death still feels real. Also the GDD 7 line "arriving late is never game over" is unaffected.
8. **Onboarding.** The earlier idea of an onboarding by radio in the base description is now "light and visual, starting mid-stream"; the base note still says "guides you by radio early on" ([places.md](places.md)). One of them must be adjusted.
9. **Body maintenance** (lore 8.3). Now there is rest and customization, but still no decision on repairing damage to the body (a puzzle, a resource, a visit to the body doctor).

## 3. Not contradictions, but needed in the architecture

The systems in [architecture/README.md](../architecture/README.md) do not cover several new topics, and the architecture sheets would need new entries once decided:

- **Character and body** (damage, death, customization, rest and fatigue).
- **Network** (signal coverage, tow truck, rescue calls).
- **Van loadouts** (parts library, garage fitting).
- **Autopilot and AI relationship** (hidden friendship score, AI as host box).
- **Hidden relationship system** and **name triggers**.
- The single clock now also drives day/night with a binary star, rest and cold.

## 4. Suggested next steps (for Jo to choose)

1. Settle the repair puzzle format (item 1), since everything else only serves it.
2. Decide the rules for missions versus signal versus choice (tension 1).
3. Confirm the second-hand points (day/night, rest, loadouts, onboarding, names, desert feel), then move confirmed points into the GDD in a separate PR.
