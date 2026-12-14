---
name: test
description: Run Silicate's Unreal automation tests without opening a window and summarize the results. Use after a successful build, before proposing a PR, or when Jo asks to run the tests. Takes an optional filter (e.g. Silicate.Repair).
---

# Test Silicate

1. The project must be built: otherwise run the `build` skill first.

2. Run (optional filter, `Silicate` by default, i.e. all the game's tests):

   ```powershell
   .\Scripts\Test.ps1 -Filter $ARGUMENTS
   ```

   With no argument: `.\Scripts\Test.ps1`. Allow one to two minutes: the editor starts without rendering (`-NullRHI`), runs the tests, then exits.

3. Read the summary: one `[OK]` or `[FAIL]` line per test, with the error message of failed tests. The exit code is 0 only if all tests pass and at least one test ran.

4. If no report is produced, read the end of `Saved\Logs\Silicate.log` to see why the editor did not start.

Reminders (see `docs/conventions.md`):
- Tests live in `Source/Silicate/Private/Tests/<System>/`, named `Silicate.<System>.<Case>`.
- Model tests need no world: flags `EditorContext | EngineFilter`.
- Every model rule has at least one test.
