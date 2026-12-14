---
name: build
description: Build the Silicate project (Unreal C++) with UnrealBuildTool and explain the errors. Use after any change in Source/, before running the tests, or when Jo asks to build or compile.
---

# Build Silicate

1. Run from the repository root (several minutes the first time, a few seconds afterwards):

   ```powershell
   .\Scripts\Build.ps1
   ```

   Options: `-Target Silicate` (the game alone, without the editor), `-Configuration DebugGame`, `-Clean` (rebuild everything).

2. Read the end of the output:
   - `Build succeeded`: done.
   - C++ errors (`error C2065`, `LNK2019`…): they point to `file(line)`. Fix the code, run again.
   - `Unable to build while Live Coding is active`: the Unreal editor is open. Ask Jo to close it (or to build from the editor with Ctrl+Alt+F11). Never kill the editor process yourself: Jo may have unsaved work.
   - `SDK validation failed`, `MSVC`, `Unreal Engine x.y not found`: an installation problem, not a code problem. Run the `doctor` skill.

3. After adding, removing or moving a `.h`/`.cpp` file, also run the `generate-project-files` skill so VS Code sees the change.

Common pitfalls in an Unreal module:
- A type used from another module needs that module in `Source/Silicate/Silicate.Build.cs` (`LNK2019 unresolved external` errors).
- A `UCLASS`/`USTRUCT` header must include its `*.generated.h` as the last include.
- Explain each error to Jo in one simple sentence: Jo is new to Unreal.
