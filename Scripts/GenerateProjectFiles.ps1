# Regenerates the VS Code workspace (Silicate.code-workspace and .vscode/).
# Run it after adding, removing or moving a C++ file, otherwise VS Code
# autocompletion does not see the changes.
#
# Equivalent in the Unreal editor: Tools > Refresh Visual Studio Code Project.

. "$PSScriptRoot\Common.ps1"

$EngineRoot = Get-UnrealEngineRoot
$BuildBat = Join-Path $EngineRoot 'Engine\Build\BatchFiles\Build.bat'

Write-Step "Generating the VS Code workspace with $EngineRoot"
& $BuildBat -ProjectFiles "-Project=$ProjectFile" -Game -VSCode -Progress
$Code = $LASTEXITCODE

if ($Code -eq 0)
{
	Write-Host "Workspace regenerated: open Silicate.code-workspace in VS Code." -ForegroundColor Green
}
else
{
	Write-Host "Generation failed (code $Code)." -ForegroundColor Red
}
exit $Code
