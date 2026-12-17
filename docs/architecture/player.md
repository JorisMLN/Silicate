# Architecture: player on foot

The technician walking around, outside the van. The van has its own sheet ([van.md](van.md)).

Legend: **[Decided]**, **[Lead]**, **[Open]**, as in the design document.

## What exists

- **[Decided]** `ASilicateCharacter` (`Public/Player/`): first-person `ACharacter` with a camera at eye height. Walk (WASD or ZQSD, left stick), look (mouse, right stick), jump (Space, A button), interact (E, X button).
- **[Decided]** Input uses **Enhanced Input**. The actions and the key bindings are built in code by `USilicateInputConfig`, so no editor asset is needed to walk. A Blueprint can swap in real `IA_` / `IMC_` assets later (`InputConfigOverride`).
- **[Decided]** `ASilicateGameModeBase` spawns this character by default.
- **[Lead]** Tuning values (walk speed 450 cm/s, jump 420, eye height 74) are first guesses, to adjust by feel in the editor.

## Interaction

- `IInteractable` (`Public/Interaction/`): the interface an object implements to be usable: `CanInteract`, `GetInteractionPrompt`, `Interact`. It can be implemented in C++ or in a Blueprint.
- `UInteractionComponent` on the character: ten times a second (a timer, no Tick) it traces a line from the eyes and remembers the interactable being looked at. `OnFocusChanged` fires when it changes, with the prompt text, for the future UI. `TryInteract()` uses it.
- `AInteractableActor`: ready-made actor (mesh, prompt, `OnInteracted` event) to try the system. Real systems implement `IInteractable` themselves.
- **[Open]** How the prompt looks on screen (the contextual interface rule of [interface.md](../brainstorm/interface.md)). The component only exposes the event.
- **[Open]** Holding the button for long actions, and the reach distance (300 cm for now).

## Getting in and out of a vehicle

- `AVehicleEntryPoint` (`Public/Van/`): a door placed in the map next to a vehicle (or attached to it). Set its **Vehicle**, move its **ExitPoint**. Looking at the box and pressing E hides the character and possesses the vehicle; pressing E again puts the character back on foot at ExitPoint.
- **[Decided]** The exit key is handled by the entry point itself (a small input context at high priority), so any vehicle Blueprint works without change.
- **[Lead]** No door animation, no cockpit transition, no check that the exit spot is free.

## Not done yet

Crouch, sprint, stamina, footsteps by terrain.
