# Brainstorm 2026-12-15: work blocks, camera, van loss

Raw record of a voice brainstorm with Jo (transcribed by speech recognition, so wording may be slightly off). Rule: everything said and decided is written down here. Nothing below replaces [game-design.md](../game-design.md) until Jo confirms it; once confirmed, the points move there.

Legend as in the design document: **[Decided]**, **[Lead]**, **[Open]**. A point marked *(to confirm)* was reported second-hand from the call and must be checked with Jo before it counts. The van, camera and mechanic points were confirmed by Jo on 2026-12-15.

## 1. Goal of the session

Split the game into independent blocks (gameplay, story, ambiances, production) to atomize the work. The "two pitch files" Jo mentioned are [game-design.md](../game-design.md) and [lore.md](../lore.md).

## 2. Presentation

- **[Decided]** First-person, contemplative, photorealistic. Chosen over third-person to avoid player animation work.
- **[Decided]** Several ambiances, not only the salt desert. The reference photo ([inspiration-paraboles.png](../references/inspiration-paraboles.png)) shows the salt desert with a line of dishes.
- **[Decided]** The van is the main place of the game (confirmed by Jo).
- **[Decided]** Driving (confirmed by Jo): first-person from the cockpit by default, with a toggle to a third-person view to see the van. Getting out switches instantly to first-person on foot.
- **[Open]** Which other ambiances exactly. Candidates: foothills and mountains, inside a dish, van interior, company office and post office, night, salt storm.
- **[Open]** "Photorealistic everywhere" versus the GDD's "stylized photorealistic": the asset volume differs a lot.

## 3. Losing the van

- **[Decided]** The van can be destroyed (and so lost) by the player's own mistakes.
- **[Decided]** No game over when the van is destroyed.
- **[Decided]** A player who destroys the van is stranded, for example in the mountains. It must feel like a real setback ("I have no van, I am in the middle of nowhere"). It must not be a normal thing to blow up one's work tool.
- **[Decided]** The player then chooses:
  1. reload a save (the "I played badly" option);
  2. walk everything on foot if they want, the game does not forbid it;
  3. play it as survival: call another technician by radio, shelter for the night, and so on;
  4. a rescue call, where someone comes to pick the player up. It must be **very costly**.
- **[Lead]** The survival mode must be immersive: the player has to feel the danger, not coast through it.
- **[Open]** Exact cost of the rescue, what is lost with the van (cargo, upgrades, the onboard AI?), what survival needs (night shelter, resources, body condition).

## 3b. Two zones, two moods

- **[Lead]** *(to confirm)* The salt desert is the early and mid-game safe zone: flat and open, so the player can always flee. The only pressure is the chrono of a repair. Sound: lo-fi music and calm ambient pads.
- **[Lead]** *(to confirm)* The foothills and mountains are mid and endgame: dangerous, no room to flee, enemies appear suddenly. Reached through later missions.
- **[Lead]** *(to confirm)* Intended contrast: the desert, a little hostile at first, becomes reassuring once the player knows the mountains.
- This matches GDD section 9 (home zone about 99% safe, outside the desert about 90% chance of trouble).

## 4. Dangers in the mountains

- **[Decided]** Foothills and mountains hold potential enemies and dangers: natural ones, or factions.
- **[Lead]** Leris IV is not Earth, so there is local fauna and flora (a given).
- **[Lead]** A semi-intelligent, rather archaic species that tries to stop the player from doing their job.
- **[Open]** Which ones are actually kept: fauna, the archaic species, factions, machines (see the lore bible, section 8.4).
- Point of attention already in the GDD: rare, memorable dangers, not constant fights.

## 5. Van defense and customization

- **[Decided]** The van has customizable armor plates.
- **[Decided]** The van can carry weapons, such as an automatic turret that defends the player long enough to get back to the van. This extends GDD 5.4, where the turret is "possible and recommended, not mandatory".
- **[Decided]** A mechanic NPC (robot) (confirmed by Jo) at the office customizes van parts: resistance, speed, off-road ability.
- **[Open]** Exact role of the turret (automatic only, or also manual), ammunition, link with the van AI.

## 6. First breakdown into blocks (Claude's proposal, **[Lead]**)

Each block should be buildable and testable alone.

**A. Technical foundations**
1. First-person controller and interaction system (grab, use, inspect). New: required by the FPS choice.
2. Single game clock, day/night, weather.
3. Save system (also the "reload after losing the van" path).
4. Diegetic interface (van screens, radio) or minimal HUD.

**B. Gameplay**
5. Circuit model (pure C++, tested without the editor).
6. Hands-on repair in first person (wires, fuses, contactors, multimeter).
7. Fault catalog in data files (`Data/`).
8. Van driving and resources (fuel, battery), plus the cockpit/third-person camera toggle.
9. Cargo and preparation.
10. Van upgrades and customization (plates, tires, chassis, turret), including the mechanic.
11. Travel: terrains, routes, time estimate.
12. Missions: radio, schedule, urgency, deadlines, cascades.
13. Economy: office, orders, lead times, reputation, rescue cost.
14. Van AI.
15. Van loss and survival mode, and mountain dangers (later, mostly open).

**C. Story and content** (no code, can run in parallel)
16. Tone, memories, personalities of the 2 or 3 robots (office, radio, mechanic), radio voice.
17. Teaching plan: which electricity, electronics and mechanics notions, in which order, with which fault each.
18. Fault texts and radio clues.
19. Whether there is a background storyline or only an atmosphere.

**D. Ambiances** (one block each: lighting, sound, asset kit)
20. Salt desert and line of dishes. 21. Foot and inside of a dish. 22. Foothills and mountains. 23. Van interior. 24. Office and post office. 25. Night and storm variants.

**E. Production**
26. Hero models (van, dish, robots). 27. Audio. 28. Build and test pipeline (already in place).

Suggested order: blocks 5 to 7 (the repair core) can be prototyped in a gray room, with no desert or van. Blocks 17 and 20 need no code and can go in parallel.

## 7. Open questions for the next session

1. Start with the pleasure of repairing (5 to 7) or with the ambiance (20 plus driving)?
2. Which ambiances, and what level of realism?
3. One large open map, or separate zones with loading screens (much simpler for a beginner)?
4. Is the technician's body visible (hands, reflection)? Links with the open "body maintenance" lore question.
5. What exactly does losing the van cost (section 3)?
