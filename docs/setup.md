# Getting started on your machine (Windows + VS Code)

Do this once, in order. We code in **VS Code**, but Unreal needs **Microsoft's C++ compiler (MSVC)**, which only installs through the Visual Studio installer. So Visual Studio is installed only for its tools, not used as an editor.

## 1. Install the tools

1. **Unreal Engine 5.9**: through the Epic Games Launcher.
2. **MSVC compiler**: download the [Visual Studio 2022 Community](https://visualstudio.microsoft.com/vs/community/) installer (free) and select:
   - the **Game development with C++** workload, with the *Unreal Engine installer* option;
   - the **Desktop development with C++** workload;
   - under *Individual components*: **.NET SDK** and a recent **Windows 10 or 11 SDK**.

   Visual Studio 2022 must be **version 17.14 or later** (MSVC compiler 14.44), with the **Windows 11 SDK (10.0.26100)**. An older install makes the build fail with "SDK validation failed": `.\Scripts\Doctor.ps1` says exactly what is missing. The exact versions the engine expects are listed in its [release notes](https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-5-9-release-notes) (*Platform SDK Upgrades* section). If a version is missing, Unreal says so at build time: just tick the component it names in the installer.
3. **VS Code** and its extensions: when the repository is opened, VS Code offers to install the recommended extensions (`.vscode/extensions.json`):
   - **C/C++** (Microsoft): highlighting, autocompletion and debugger;
   - **C#** (Microsoft): to read the `*.Build.cs` and `*.Target.cs` files;
   - **EditorConfig**: applies the project style (tabs).
4. **Git LFS**: install [Git LFS](https://git-lfs.com), then in the repository: `git lfs install`.

## 2. First launch

1. Clone the repository.
2. Double-click `Silicate.uproject`. Unreal offers to build the `Silicate` module: accept. The first build takes several minutes.
3. In the Unreal editor, check that VS Code is the code editor: *Edit > Editor Preferences > General > Source Code > Source Code Editor* = **Visual Studio Code** (the project sets it by default).
4. *Tools > Refresh Visual Studio Code Project*: generates `Silicate.code-workspace` and the `.vscode/` folder (ignored by Git, everyone regenerates them locally). `.\Scripts\GenerateProjectFiles.ps1` does the same from the command line.
5. Open `Silicate.code-workspace` in VS Code (*File > Open Workspace from File*). Always open the workspace, not just the folder: it is what gives autocompletion the Unreal paths.

## 3. Day to day in VS Code

- **Build**: *Terminal > Run Build Task* (`Ctrl+Shift+B`), task `SilicateEditor Win64 Development Build`. Close the Unreal editor first, or use *Live Coding* (`Ctrl+Alt+F11` in the editor) for small `.cpp` changes.
- **Run with the debugger**: *Run and Debug* tab, configuration `Launch SilicateEditor (Development)`, then `F5`. Breakpoints set in the C++ work.
- **After adding or removing a C++ file**: *Tools > Refresh Visual Studio Code Project* in the Unreal editor (or `.\Scripts\GenerateProjectFiles.ps1`), otherwise autocompletion does not see the new file.

## 4. Check that everything works

From the command line, at the repository root (PowerShell):

```powershell
.\Scripts\Doctor.ps1   # engine, MSVC compiler and Windows SDK at the right versions?
.\Scripts\Build.ps1    # builds the editor
.\Scripts\Test.ps1     # runs the tests without a window
```

If PowerShell refuses to run the scripts ("running scripts is disabled on this system"), allow local scripts once: `Set-ExecutionPolicy -Scope CurrentUser RemoteSigned`.

Or in the Unreal editor: *Tools > Session Frontend > Automation*, tick `Silicate` and run. The smoke test `Silicate.Smoke.ModuleLoads` must pass.

## 5. First steps in the editor

- Create the map `Content/Silicate/Maps/L_Prototype`, then set it as the startup map (*Project Settings > Maps & Modes*). The game mode `SilicateGameModeBase` is already set.
- Save and commit: the `.umap` goes to Git LFS automatically.

## 6. Optional: let Claude Code drive the editor

See [unreal-mcp.md](unreal-mcp.md) (Epic's official Unreal MCP server, experimental).
