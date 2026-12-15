# The van AI

Legend as in the design document: **[Decided]**, **[Lead]**, **[Open]**. Source: voice brainstorm of 2026-12-15 (speech-recognition transcript, wording may be slightly off). Back to the [index](README.md). Existing design: [game-design.md](../game-design.md) section 5.5 and [van.md](van.md). Jo first hesitated to treat the AI separately and chose to keep it inside the van topic.

## Personality and relationship

- **[Decided]** (confirms GDD 5.5) The AI assists the player. At first its tone is very cold and technical, because it does not know the player yet.
- **[Decided]** Little by little the player realizes it is not that cold: it shows traits of humor and builds a **friendship** with the player (a human mind in an android body).
- **[Decided]** Its humor stays a way to give hints (GDD 5.5).

## The AI's name

- **[Lead]** At first the AI has only a very basic, mechanical, mathematical designation: the model and series of the AI installed in this van (Jo's example: "series T04 something"). The exact designation is not chosen.
- **[Lead]** As the friendship grows, the player can ask: "you have no name, but if you had one, what would it be?" This is a kind of **peak of the relationship**.
- **[Lead]** Once the friendship reaches a high enough level, this dialogue is **triggered**. The AI answers with a **first name**, and from then on the player (and the game) calls it by that name, which improves the relationship further.
- **[Open]** The first name itself, and at what point in the game the dialogue becomes available.

### How the friendship level is measured

- **[Decided]** Three factors together (Jo: "all three"):
  1. **Time spent together.** The more time, the better the bond, whatever the choices. Jo's reference: Johnny Silverhand in V's head in Cyberpunk 2077, where even opposite choices end up creating a mutual affection just from having lived together.
  2. **Dialogue choices** with the AI.
  3. **How the player treats the van.** The AI lives in the van, so the van is somewhat its body: taking care of it and not damaging it needlessly counts as a relationship factor.
- **[Decided]** The friendship level is **hidden**: never shown to the player (no gauge, no number). It must not become a way to steer choices: the player plays the way they want, and it has consequences on their run and on their relationship with the AI. Jo's reference: Cyberpunk 2077, where you never really know what level of relationship you are at. In real life nobody has a gauge over their head; replies can hint at it, but people often hide it too (Jo's word: *tatemae*, a polite professional reserve).
- **[Open]** How the van treatment is measured and verified (Jo does not know yet), for example wear, collisions, reckless driving, neglected maintenance. Weights between the three factors. Suggestion: keep the weights in `Data/`, so they can be tuned without code.
- Side note: the player character has no name, only a serial number ([character.md](character.md)), while the AI ends up with a first name.

## Control over the van

- **[Decided]** The AI is not only a conversation partner: it has **hands on the van**.
- **[Decided]** It can adjust the van at given moments. Examples from Jo: less power to the shields, more energy to the engine to climb a slope.
- **[Open]** Which adjustments exist, whether the player can override them, and how they appear (the AI announces, or the player asks).

## Autopilot and role swap

- **[Lead]** The AI can **take the wheel** so the player can do something else inside the van, in first person. The roles swap: the AI drives, the player works.
- **[Lead]** Example: a repair on antenna 324 is known to need a new transformer, and a transformer has to be assembled inside the van. The player tells the AI "go to antenna 329" (a ping on the map), the van goes on autopilot, and the player works in the back. The player can take control again at any time, for instance if the assembly is finished before arrival.
- **[Lead]** Another use: autopilot on the way back to the office, so the player can tidy the stock or tinker during the trip.
- Consequences to keep in mind: the van interior needs real FPS gameplay (workbench, storage, assembly), and travel time becomes useful time. The trip duration constraint in the GDD (section 6) still applies.
- **[Open]** Whether autopilot has risks (it picks a poorer route than the player would, it can get stuck, it stops for danger), and whether it is free from the start or unlocked later.
- **[Open]** The limit set in the GDD stays: the AI must not solve the repair puzzles for the player.

## If the van is destroyed

- **[Lead]** If the van explodes (or ends in a ditch) and the player **survives**, the AI is not lost: the player carries on them a kind of **host box**, a case in their equipment that they cannot remove, and the AI loads into it. If the player does not survive, it is simply a game over and a save reload.
- **[Open]** What the AI can do from the host box (talk only? limited help?), how it reacts to the loss of the van, which is somewhat its body (see the friendship factors above), and what happens to it when a new van is bought.

## Downed state and the van as a lifeline

- **[Lead]** Inspired by Guild Wars 2: between "standing" and "dead" there is a **downed state**. Here: if the player is badly damaged, they do not crawl but move hunched and limping, very slowly.
- **[Lead]** If the player manages to get into the van, the AI goes on autopilot to the **office**, and the player **cannot die while inside** the van until they arrive and are repaired.
- This does not contradict the rule that real death is a game over ([character.md](character.md)): it is a rescue chance, earned by reaching the van.
- **[Open]** Whether the downed state has a time limit outside the van (as in Guild Wars 2), what the repair at the office costs, and what happens when the van is destroyed or too far (see [van.md](van.md)).

## Emotional intelligence of the AI

- **[Decided]** Beyond calculation, the AI is also meant to bring **relational and emotional intelligence** to the game (Jo: an "intelligence guarantee").
- **[Decided]** It shows **restraint** at the start: cold and technical, partly because of that reserve (see the *tatemae* idea above).
- **[Lead]** It also restrains itself from becoming too aggressive if the relationship goes badly. Becoming too aggressive could be negative for the game.
- **[Open]** What a bad relationship looks like in practice (colder, shorter answers, less help, sarcasm?), whether it can be repaired, and the line the AI never crosses (it never sabotages the player, never refuses essential help?). Not discussed yet.
