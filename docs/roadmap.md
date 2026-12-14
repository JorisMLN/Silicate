# Roadmap

Proposed milestones. Each milestone breaks down into short PRs, one system at a time.

## M0: setup (done)

Design and lore documents, architecture, conventions, buildable Unreal skeleton, Git LFS, local agentic tooling (scripts, Claude Code settings, skills and subagents).

## M1: loop prototype

Goal: validate the full loop with the minimum (GDD §10, question 6). Everything is temporary: simple shapes, no final art.

1. **World**: clock and day/night (`UWorldClockSubsystem`), a flat salt test map with a soft salt area.
2. **Van**: drivable `AVanPawn`, fuel and battery, simple cargo.
3. **Repair**: `FCircuitModel` with its tests, one fault (blown fuse behind a contactor), minimal multimeter.
4. **Travel**: two routes (short through soft salt, long through hard salt), `FRouteEstimator` with its tests.
5. **Missions**: one radio announcement with a clue, a computed deadline, an on-time or late result.
6. **Loop**: office → loading → trip → repair → return, playable end to end.

## M2 and beyond (to be refined)

Scheduling several missions and cascades, economy and reputation, van upgrades, onboard AI, weather, mechanics, art.
