# Roadmap

The living plan of the project, phase by phase. **It is updated at every step, every decision and every phase change**, in the same PR as the work (see [CLAUDE.md](../CLAUDE.md), "Way of working").

Last update: 2026-12-15 (Landscape exercise of phase 0.5 done).

## How to read it

- Each **phase title is in bold**, with its steps as bullet lists below it (steps can have sub-bullets).
- A **done step** is marked with a green check and struck through: ✅ ~~Step done~~
- A step not done yet is a plain bullet.
- When **all the steps of a phase are done**, the phase title gets the same mark: ✅ ~~**Phase title**~~
- So, at a glance: a struck-through phase is complete, a phase with some struck-through steps is in progress, a phase with none is untouched.
- Phase 0 is written. Phases 0.5 and 1 are **proposals to discuss with Jo** (marked as such). Anything after phase 1 is still to be discussed.
- Sources of ideas: [docs/brainstorm/](brainstorm/README.md), the [design document](game-design.md), the [architecture](architecture/README.md).

## Phases

**Phase 0: setup and connections**

Goal: have a machine, an engine project and tools that let Jo and the agents work without friction, before writing the first line of game code.

- ✅ ~~Unreal project in the repository, on Unreal Engine 5.9, with Git LFS for binary assets~~ ([ADR 0001](decisions/0001-unreal-version.md), [ADR 0003](decisions/0003-git-lfs.md))
- ✅ ~~The project compiles: Visual Studio 2026 Community, MSVC 14.50 toolset, Windows SDK 10.0.26100~~
- ✅ ~~Agent setup in `.claude/` and `Scripts/`~~
  - ✅ ~~`developer` and `reviewer` subagents~~
  - ✅ ~~Skills and scripts for building, testing, regenerating the project files and checking the install~~
- ✅ ~~Design documents: game design, lore bible (in French), architecture sheets, conventions, technical decisions~~
- ✅ ~~Brainstorm notes merged into `main` (PR #5): 22 notes in [docs/brainstorm/](brainstorm/README.md), with a [gap analysis](brainstorm/gap-analysis.md)~~
- Buy an SSD: 1 TB recommended, 512 GB at minimum
  - The current SSD is nearly full, and the hard disk is used only for backups
  - Machine for reference: RTX 2070 class graphics card, 32 GB of RAM
- ✅ ~~Connect the official Epic Unreal MCP server to Claude Code, so agents can act in the Unreal editor~~ (done and verified on Jo's PC: unreal-mcp connected to the editor, `list_toolsets` returned about 100 toolsets, Epic's plugin installed)
- ✅ ~~Check the Shader Model 6 setting that the editor asked for (needed for virtual shadow maps and the photorealistic look), on Jo's machine~~ (done, confirmed by Jo)

Exit criterion: the SSD is in place, the Unreal MCP server is connected and working, and the editor opens the project with the right settings.

Decisions:

- 2026-12-15: the roadmap lives in `docs/roadmap.md` and is updated at every step, decision and phase change (Jo's request).
- 2026-12-15: the next phases will be discussed with Jo before being written.
- 2026-12-15: phase 0.5 (trying the tools) approved by Jo. Phase 1 is real development: **no small proof of concept and no pre-validation** (Jo: a few square kilometres of desert and a barely coded van would prove nothing).
- 2026-12-15: first exercise of phase 0.5 passed: Claude drives the Unreal editor through MCP (cube spawned, placed on the ground, camera moved), checked by Jo.
- 2026-12-15: second exercise of phase 0.5 passed: a clickable Blueprint cube (hover, hand cursor, spin on click) works in Play, checked by Jo.
- 2026-12-15: third exercise of phase 0.5 passed: build, tests and Live Coding work. Phase 0.5 is tests only: nothing is kept in the repository (Jo).
- 2026-12-15: fourth exercise of phase 0.5 passed: a hill sculpted in a Landscape through MCP, seen by Jo (nothing saved).
- 2026-12-15: roadmap format: bold phase titles, bulleted steps, done steps in green check and struck through, same for a finished phase (Jo's request).

**Phase 0.5: trying the tools together (approved, content to detail with Jo)**

Goal: check that everything works between Jo, Claude and Unreal, and that Jo knows each tool, before the real development. Nothing here is thrown into the game: it is exercises. Each tool below is explained simply, with what we try to do with it. **The list is a starting proposal, to complete with Jo.**

- ✅ ~~Unreal MCP and Epic's plugin for Claude Code~~ (first exercise done and confirmed by Jo)
  - What it is: a bridge that lets Claude send commands to the Unreal editor while it is open, instead of only editing text files. The page of Epic's documentation: [Unreal MCP in Unreal Editor](https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-mcp-in-unreal-editor).
  - ✅ ~~To try: connect it, then ask Claude something small in the editor and see what it can and cannot do.~~
  - Result (2026-12-15): Claude spawned a cube through MCP, moved it onto the ground at the centre of the map (0, 0) and moved the editor viewport camera to it. Jo confirmed visually that the cube sits on the ground and that the camera is there. Still to explore: the rest of the toolsets (about 100 were listed).
- ✅ ~~Blueprints~~ (first exercise done and confirmed by Jo)
  - What it is: Unreal's **visual scripting**. Instead of writing code, you connect boxes with wires (an event, then an action). In this project the rules are written in C++; a Blueprint is only used to **assemble content and tune values** (for example a van Blueprint that takes the C++ van and adds its meshes and sounds).
  - ✅ ~~To try: create a Blueprint, change one value, place it in a map and play.~~
  - Result (2026-12-15): a test Blueprint, `BP_TestCube`, made a cube that reacts to the mouse. The cursor turns into a hand and the cube grows when hovered; a click spins it about three turns, slowing down until it stops. Jo confirmed in Play that it works. (The cube sits slightly above the ground, as Jo noticed.) Still to try: a Blueprint built from a C++ class, as the project will do for real.
- ✅ ~~Building the C++ and running the tests with the scripts~~ (done, confirmed by Jo)
  - What it is: `Build.ps1` compiles the game code, `Test.ps1` runs the automatic tests with no window.
  - ✅ ~~To try: a tiny change in the code, build, run a test, see it pass and then fail.~~
  - Result (2026-12-15): the install check (`Doctor`), the build (22 seconds) and the tests (1 of 1) all passed. With the editor open, **Live Coding** (recompiling the code without closing the editor) applied a test log line in 1.6 seconds.
  - Per Jo, **nothing from this test is kept**: the test changes were thrown away and left nothing in the repository.
- Free assets from Fab and Megascans
  - What it is: **Fab** is Epic's store for 3D assets, sounds and materials; **Megascans** is a library of scanned real-world surfaces and objects (rock, sand, ground). The press reported in November 2026 that Megascans is [free again for good](https://cgchannel.com/2026/11/epic-has-made-megascans-free-again-for-good-this-time). To verify: the exact licence terms before using anything in the game.
  - To try: download one asset, import it, put it in a map, check the licence.
- ✅ ~~Landscape~~ (first exercise done and seen by Jo)
  - What it is: Unreal's **terrain tool**: a big ground you can sculpt and paint with materials (salt, sand, rock). It is how the salt desert will be made.
  - ✅ ~~To try: sculpt a small terrain.~~
  - Result (2026-12-15): through MCP, Claude sculpted a hill about 4 m high, 20 m from the test cube, and Jo saw it in the editor. Nothing was saved. Still to try: painting a salt material and walking on it.
  - Note for later: to build terrain from a real topographic map, the best way is to import a **grayscale heightmap** (a picture where lighter means higher).
  - Dev tool added on the way (2026-12-16): a minimap window bound to the real landscape and showing the pickup's position (key `M`), see [world.md](architecture/world.md#dev-map-development-tool). Built; to check in the editor.
- Git LFS
  - What it is: a Git add-on that stores big binary files (maps, textures, Blueprints) outside the normal history, so the repository stays light.
  - To try: add a small binary asset, commit, push, and check that it goes through LFS.
- Other tools to look at (to confirm with Jo): Enhanced Input (the key bindings system), DataTables (importing the JSON files of `Data/` into the game), Lumen and Nanite (lighting and detailed geometry), World Partition (large maps cut in pieces), Chaos Vehicles (the vehicle physics), the Output Log (reading errors).

Exit criterion: each tool above has been tried once, in front of Jo, and we know what works, what does not, and what is hard.

**Phase 1: real foundations of the game (proposal, to discuss with Jo)**

No proof of concept, no pre-validation: this is real development, and every piece built here stays in the final game, at final structure and scale. **What follows is a proposal for what to start with and in what order. It is not decided.**

- Why this order: each step only needs the previous ones, nothing is thrown away, and the first steps need no art.
- Step 1: the project's real skeleton (agent work, no editor needed)
  - The folders by system in `Source/Silicate/`, the game mode and player controller, the core Gameplay Tags
  - The pipeline that imports the JSON files of `Data/` into DataTables
  - The **game clock** as a tested model (time, day and night, with the length of a day as a setting)
- Step 2: the first-person character and interaction
  - ✅ ~~Movement, camera, Enhanced Input~~ (C++ `ASilicateCharacter`, see [player.md](architecture/player.md))
  - The interaction system: look at an object, a prompt appears only when on it, use it
    - ✅ ~~The C++ side: interface, look-at detection, use button~~
    - The on-screen prompt
    - ✅ ~~Getting in and out of a vehicle with the interaction button~~ (C++ `AVehicleEntryPoint`, to try in the editor)
  - The first interface pieces that never disappear (the compass strip) and the contextual rule of the [interface note](brainstorm/interface.md)
- Step 3: the real world, at real scale
  - The salt desert as a large Landscape, with World Partition (the large map is cut in pieces that load as needed)
    - ✅ ~~Test version in `L_TerrainTest`: a 20 km island (`Data/Terrain/Silicate_Ile_Douce_4065_16bit.png`), salt south of the mountains, rounded hills and shore, powder-salt ground material, placeholder office, spawn point and test pickup capped at 50 km/h on flat ground~~ (2026-12-17, confirmed by Jo)
    - Worked salt around buildings (tracks, heaps): a first procedural try was rejected, to be redone with real textures and models
    - ✅ ~~Heat haze on the horizon: whitening with distance and a fine shimmer (`/Game/Environment/Horizon`)~~ (2026-12-17, confirmed by Jo)
  - The sun and sky driven by the game clock; first lighting with Lumen
  - The dish line and the base placed as simple blocks, to be replaced later
- Step 4: the van
  - Drivable van with Chaos Vehicles, cockpit view and the toggle to third person, getting in and out
  - Fuel and battery, cargo
- Step 5: the first end-to-end slice of the real game: leave the base, drive across the desert to a dish and come back, in the real world, at night too
- Public free assets to look at (to verify licences)
  - Megascans surfaces and rocks for salt, sand and the foothills (see phase 0.5)
  - Free content on Fab: search for a **van or small truck**, metal props, ladders, antennas and sound effects (wind, engine)
  - Epic's own templates: a **first-person template** for the character and a **vehicle template** for the van physics (to check in Unreal 5.9)
- Decisions to settle before starting
  - One large map or separate zones (asked in [work-blocks.md](brainstorm/work-blocks.md); a large map with World Partition is assumed here, to confirm)
  - Level of realism and asset sources
  - The length of a day

Exit criterion: to define with Jo.

**Phase 2 and the following: to be discussed with Jo**

- Nothing planned yet.
