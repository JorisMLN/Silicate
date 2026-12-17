# Silicate: game design document

Project code name (provisional). Single-player game on Unreal Engine, developed by one person (no designer or 3D modeler: design choices take this constraint into account).

Legend: **[Decided]** = settled, **[Lead]** = preferred direction, not settled, **[Open]** = to be decided.

## 1. Vision

On Leris IV, a communications relay planet, the player is a transhuman technician, a human consciousness in a mechanical body, under an eternal contract with Interstellar Com Corp. With a workshop van, they repair huge radio telescopes in a salt desert. Each repair is a small puzzle (not a minigame) that naturally teaches electricity, electronics and mechanics.

### Pillars

1. Repair puzzles that teach without looking like lessons.
2. The van as gameplay in its own right: upgrades, resources, driving shaped by the vehicle.
3. A schedule of faults with varying urgency, replacing "FedEx" quest logic.
4. A mood of solitude: an eternal being, tiny next to steel giants.

### Typical game loop

Radio call → preparation (which parts to load?) → trip (route choices, weather, day/night) → diagnosis and repair (puzzle) → return, reputation and profitability, stock and upgrade management.

## 2. World and lore

Detailed version: [lore.md](lore.md) (in French).

- **[Decided]** Another planet, hundreds of years after interstellar travel began.
- **[Decided]** Leris IV: a freight and communications relay planet, fairly central in the galaxy. The dishes handle space communications and freight traffic.
- **[Decided]** Transhumanism: some humans choose immortality by transferring their consciousness to a chip, installed in a mechanical body. In return, they work for eternity (or nearly) to keep space travel and communications running.
- **[Decided]** The player is one of them: a human consciousness that lived as a human, now in a body of titanium, copper, brass, steel and silicon.
- **[Decided]** Open-ended contract with Interstellar Com Corp ("the company"). The player is a subcontractor, not a direct employee: the van is theirs.
- Fits the production constraints: the other technicians are robots too, so there are no human faces to model.

### Open lore questions

- **[Open]** What does the player keep or lose from their human life (memories, emotions)? Overall tone: melancholic, humorous, or both?
- **[Open]** Does the player's body need maintenance and repair (puzzle or resource)?
- **[Open]** What are the enemies in this world (raiders, rogue machines, local fauna)?

## 3. Art direction

Reference: an image of a small white truck at the foot of a huge orange dish, on white ground, with a line of dishes stretching to the horizon.

![Inspiration image](references/inspiration-paraboles.png)

- **[Decided]** Reduced palette: rust orange, deep blue, glaring white (salt ground).
- **[Decided]** Wide shots: the player is always tiny compared to the architecture.
- **[Decided]** Dishes lined up to the horizon. Details: a beacon on a mast, metal stairs and ladders.
- **[Decided]** The big orange block at the foot of the dish is the dish's base (where repairs happen), not a hut.
- **[Decided]** Stylized photorealistic look. The creator's warning: art direction alone does not make a good game; the gameplay has to stand on its own.

## 4. Repair puzzles

- **[Decided]** Both approaches at once: hands-on manipulation (wires, fuses, contactors, gears) AND logical deduction (multimeter, tracing a fault back to its source).
- **[Open]** Exact puzzle format, difficulty progression, fault catalog. The idea is still very recent.

## 5. The van

### 5.1 Role

- **[Decided]** Mobile base AND workshop: all the equipment is inside.
- **[Decided]** Limited inventory: the load has to be prepared according to the announced fault.

### 5.2 Resources

- **[Decided]** Fuel and battery.
- **[Decided]** Consumables (contactors, wires, fuses...): when they run out, they must be bought again.

### 5.3 Supply

- **[Decided]** A company office where parts are ordered, with a lead time (real stock management: plan ahead before running out of red wire).
- **[Decided]** Since the player is a subcontractor, what they buy themselves (parts for the van or anything else) is also delivered to the company post office.

### 5.4 Upgrades and driving

- **[Decided]** Driving and managing the van are gameplay in themselves, not just transit time.
- **[Decided]** Upgrade choices: tires, chassis, reinforcements and other parts. The player then drives according to the van they built.
- Example: a van fitted for soft sand and salt crosses those areas very fast and saves time, but it is a deliberate choice (and so a sacrifice elsewhere).
- Consequence: two different vans lead to different routes for the same fault.
- **[Decided]** A turret is possible and recommended, but not mandatory.

### 5.5 The van AI

- **[Decided]** The van carries an AI the player talks with: a full character, company in the solitude.
- It is a natural interface: van status, recommended upgrades, help interpreting a fault's clues.
- **[Decided]** Personality: cold and technical at first, then more and more humorous. Its humor remains a way to give the player hints.
- **[Open]** What it can do on its own, and its limits (it must not solve puzzles for the player). Link with the post office robot.

## 6. Trips

A trip is a management decision, not just transport.

### Factors

1. Day/night cycle: visibility, risk, temperature, available energy.
2. Van condition: fuel, battery, wear, upgrades.
3. Weather: storms (salt, sand, wind) that slow down, block or force the player to take shelter.
4. Route: several paths with trade-offs. Example: soft sand is shorter in distance but much longer and harder in practice (getting stuck, higher consumption, slowness).

### Pacing constraints

- A trip must not take an hour, but not a minute either (immersion and charm would disappear).
- **[Open]** How does the player feel that a trip is tight: does driving really change the time (soft sand, night, battery), or is it a simple timer?

### Dynamic weather and the forecast ([Lead], idea from Jo, not settled)

- **[Lead]** A fairly dynamic weather system, especially in the mountains but also in the desert.
  - Desert: mostly wind, maybe a little rain.
  - Mountains: wind and rain.
- **[Lead]** A weather bulletin shown as a timeline, per zone. It tells the player what is coming in the zone they are in ("in 10 minutes, 8 minutes, 7 minutes...", this or that episode), and it scrolls forward as time passes.
- **[Lead]** The bulletin depends on the network. With network, the bulletin is available and can alert the player. Without network, it does not exist (it is no longer displayed), and the player can no longer foresee what is coming. Example: in the mountains, the network drops, the bulletin disappears.
- **[Lead]** Relay mechanic: the player tries to "reach" some high points to place a relay there, to improve the network in the mountains.
- **[Open]** Weather types, intensity and effects on driving, repairs and the van (see Factors above).
- **[Open]** Forecast horizon and how the timeline is displayed and alerts are raised.
- **[Open]** Network model: how coverage is computed per zone and terrain, and how the signal drops.
- **[Open]** Relay mechanic: how high points are reached, whether relays cost resources, and whether they can be damaged by weather.
- Link with section 7: the network also matters for radio missions (to check when this is designed).

## 7. Missions, radio and urgency (the anti-FedEx core)

Main risk: FedEx quests (go to A, pick up a parcel, bring it to B, return to A...) are repetitive. Avoid "I spend my life driving to start a minigame and come back".

### Chosen solutions

- **[Decided]** Main missions ALWAYS arrive by radio, at any time (while managing the van, during another repair, or on the road).
- **[Decided]** The post office gives lighter side quests.
- **[Decided]** The game becomes schedule management: several repairs in progress, and the player decides the order.
- **[Decided]** Urgency scale: from quiet, non-urgent maintenance up to the critical fault (nothing answers in a sector anymore, the player has to go).
- **[Decided]** Preparation before leaving: the work order is incomplete, and a radio clue must be interpreted to guess which parts to load. A wrong guess costs time or forces improvisation on site.

### Deadlines and consequences

- **[Decided]** A countdown computed by the game from the player's position. Example: 20 minutes of travel for 23 minutes allowed, so drop everything and rush.
- **[Decided]** Arriving late is never game over: things simply do not get done on time.
- **[Decided]** Reputation with the company: a failure or a delay hurts profitability (pay, income), not survival.
- **[Decided]** Cascading reactions: a critical fault can trigger others (a neighboring dish that depends on it), with a timer.
- Implementation details (scales, exact durations): to be decided later.

### Refusing a mission ([Open], two leads)

- "I'm not available": another technician takes the fault.
- Bounty hunting: faults come in and the first technician to grab one gets it. In both cases, no penalty for a fault left aside because another one was taken.
- Underlying question: real dilemmas, or freedom without penalty?

## 8. Solitude and characters

- **[Decided]** No human characters (production constraint).
- **[Lead]** Feeling of solitude: the post office is run by a robot; only two or three bots to talk to.
- **[Lead]** The other technicians exist but are never seen (cataclysmic distances). They are felt through their absence: radio voices, a fault already repaired, tire tracks in the salt, a forgotten tool.
- Alternative set aside: meeting two or three technicians at the office (costly: faces, characters).
- **[Open]** The radio voice: cold and procedural, or more human (silences, static)?
- **[Open]** Personality of the two or three bots (post office, radio, van AI) that carry the mood.

## 9. Zones and dangers

- **[Decided]** Main zone: the salt desert, surrounded by foothills, even mountains. This is where the dishes are.
- **[Decided]** The foothills and mountains hold dangers, including enemies.
- **[Decided]** Home zone: about 99% safe. Outside the desert: about 90% chance of trouble. This gives weight to "outside the desert" calls (e.g. relay 424) and to preparing the van.
- **[Open]** Enemy types (creatures, drones, machines, raiders) and the exact role of the turret.
- **[Open]** Nature of the dangers outside the desert: fights, natural traps, van breakdowns?
- Point of attention: enemies change the tone of the game (contemplative solitude versus threat). Keep them in check: rare, memorable dangers rather than constant fights.

## 10. Cross-cutting open questions

1. What balance between preparation/deduction before leaving and management/survival on the road?
2. How to vary missions so that each fault has a unique reason to exist?
3. What concretely triggers a cascade, and how to make it readable for the player?
4. What happens when several emergencies hit at once?
5. Is there a progression (limited sector at first, then the map expands)?
6. What minimal prototype scope validates the loop (one dish, one van, one trip, one puzzle)?
