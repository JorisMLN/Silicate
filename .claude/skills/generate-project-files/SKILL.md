---
name: generate-project-files
description: Regenerate Silicate's VS Code workspace (Silicate.code-workspace, .vscode/) with UnrealBuildTool. Use after adding, removing or moving a C++ file, or when VS Code autocompletion no longer finds the Unreal headers.
---

# Regenerate the VS Code workspace

1. Run from the repository root:

   ```powershell
   .\Scripts\GenerateProjectFiles.ps1
   ```

   It is the equivalent of *Tools > Refresh Visual Studio Code Project* in the Unreal editor.

2. The generated files (`Silicate.code-workspace`, `.vscode/*` except `extensions.json`) are machine-specific and ignored by Git: never commit them.

3. Tell Jo to reload the VS Code window (*Ctrl+Shift+P > Developer: Reload Window*) if it is open, so autocompletion picks up the changes.
