# Work blocks and next questions

Legend as in the design document: **[Decided]**, **[Lead]**, **[Open]**. A point marked *(to confirm)* was reported second-hand and must be checked with Jo. Source: voice brainstorm of 2026-12-15 (speech-recognition transcript, wording may be slightly off). Back to the [index](README.md).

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
17. ~~Teaching plan~~ **Dropped**: the game is not educational (see [gap-analysis.md](gap-analysis.md)). Replaced by: list of fault types and their repair action sequences.
18. Fault texts and radio clues.
19. Whether there is a background storyline or only an atmosphere.

**D. Ambiances** (one block each: lighting, sound, asset kit)
20. Salt desert and line of dishes. 21. Foot and inside of a dish. 22. Foothills and mountains. 23. Van interior. 24. Office and post office. 25. Night and storm variants.

**E. Production**
26. Hero models (van, dish, robots). 27. Audio. 28. Build and test pipeline (already in place).

Suggested order: blocks 5 to 7 (the repair core) can be prototyped in a gray room, with no desert or van. Blocks 17 and 20 need no code and can go in parallel.


## Open questions for the next session

1. Start with the pleasure of repairing (5 to 7) or with the ambiance (20 plus driving)?
2. Which ambiances, and what level of realism?
3. One large open map, or separate zones with loading screens (much simpler for a beginner)?
4. Is the technician's body visible (hands, reflection)? Links with the open "body maintenance" lore question.
5. What exactly does losing the van cost (section 3)?
