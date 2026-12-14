---
name: doctor
description: Check that the machine can build Silicate (Unreal engine, Visual Studio's MSVC compiler, Windows SDK) against the versions the engine requires. Use when the build fails for an installation reason (SDK, MSVC, engine not found) or on a new machine.
---

# Environment check

1. Run from the repository root (changes nothing):

   ```powershell
   .\Scripts\Doctor.ps1
   ```

2. The script reads the requirements from the engine's `Engine\Config\Windows\Windows_SDK.json` and prints `[OK]` or `[FAIL]` for the engine, MSVC and the Windows SDK, with the fix to apply.

3. Fixes go through installers (Epic Games Launcher, Visual Studio Installer): Jo does them. Never start an installation yourself. Give Jo the steps simply, for example:
   - *Visual Studio Installer > Visual Studio 2022 > Update* (for MSVC);
   - *Modify > Individual components > Windows 11 SDK (10.0.26100)*.

4. To use an engine other than the one in `Silicate.uproject` (trying a new version), set the `SILICATE_UE_ROOT` environment variable to its folder. The other scripts honor it too.
