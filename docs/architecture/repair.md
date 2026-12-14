# Repair system (puzzles)

The educational core: each fault is a small puzzle that teaches electricity, electronics and mechanics. Design: [game-design.md §4](../game-design.md).

## Principle

- **[Decided]** Both approaches at once: hands-on manipulation (wires, fuses, contactors, gears) and logical deduction (multimeter, tracing a fault back to its source).
- **[Lead]** A fault is a **simulated model**, not a script: a circuit (or a mechanism) with its components and their states. The player measures, deduces, replaces. The repair succeeds when the simulation produces the right result again (the antenna is powered, the motor turns). Benefits: puzzles teach by themselves (the physics is consistent), and an agent can write and test new faults without the editor.

## The circuit model

`FCircuitModel`, pure struct, tested:

- **Nodes**: connection points (terminals).
- **Components** between two nodes: source (voltage), wire, fuse (rating), switch or contactor (open/closed), resistor, load (motor, lamp, receiver), diode later.
- **Fault states**: cut wire, blown fuse, contactor stuck closed or stuck open, loose contact, dead component.
- **Solving**: compute voltages and currents (simple nodal analysis, DC circuits to start with). The result says which loads are powered and which fuses blow.
- **Measurements**: `MeasureVoltage(A, B)`, `MeasureContinuity(A, B)`, `MeasureResistance(A, B)`. This is what the player's multimeter reads.
- **Actions**: replace a component (consumes a part from the van), reconnect a wire, flip a switch.

Mechanics (gears, belts, bearings) will follow the same pattern with an `FMechanismModel` when we get there.

## Planned classes

| Class | Type | Role |
| --- | --- | --- |
| `FCircuitModel` | struct | Electrical simulation. Pure, tested |
| `FFaultDefinition` | struct (DataTable row) | A fault type: starting circuit, injected faults, likely parts, radio clue |
| `URepairSession` | UObject | A repair in progress: model, player actions, time spent, parts consumed. Event `OnRepaired` |
| `ARepairStation` | Actor | The dish base: entry point of the repair, camera, 3D interactions |
| `UMultimeterComponent` | Component | The player's tool, forwards measurements to the model |
| `WBP_` / widgets | Representation | Schematic view of the circuit if needed, multimeter readout |

## Data

- `Data/Repair/Faults.json`: fault catalog. Each fault describes its circuit in text (nodes, components, injected faults), so new ones can be written without the editor.
- Spare parts come from `Data/Van/Parts.json`.

## Links with other systems

- **Missions** creates the `URepairSession` from the mission's fault, and listens to `OnRepaired`.
- **Van** provides the parts: if the right part is not in the cargo, the player improvises (workaround) or leaves.
- **Van AI** listens to measurements and may comment (hint), without giving the solution.

## Open points

- **[Open]** Exact puzzle format and difficulty progression (GDD §4).
- **[Open]** Interaction: in 3D directly on the parts, on a 2D schematic, or both.
- **[Open]** Can a repair be improvised with the wrong part, and at what cost (a temporary repair that will fail later?).
