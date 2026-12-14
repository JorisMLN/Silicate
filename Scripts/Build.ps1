# Builds the project with UnrealBuildTool.
#
# Examples:
#   .\Scripts\Build.ps1                       # editor, Development (the usual case)
#   .\Scripts\Build.ps1 -Target Silicate      # the game alone, without the editor
#   .\Scripts\Build.ps1 -Clean                # rebuild everything from scratch
#
# If the Unreal editor is open with Live Coding, the build is refused:
# close the editor, or build from the editor (Ctrl+Alt+F11).

param(
	[ValidateSet('SilicateEditor', 'Silicate')]
	[string] $Target = 'SilicateEditor',

	[ValidateSet('Debug', 'DebugGame', 'Development', 'Shipping')]
	[string] $Configuration = 'Development',

	[switch] $Clean
)

. "$PSScriptRoot\Common.ps1"

$EngineRoot = Get-UnrealEngineRoot
$BatchFiles = Join-Path $EngineRoot 'Engine\Build\BatchFiles'
$Action = if ($Clean) { 'Rebuild.bat' } else { 'Build.bat' }

Write-Step "Building $Target ($Configuration) with $EngineRoot"
$Start = Get-Date

& (Join-Path $BatchFiles $Action) $Target Win64 $Configuration "-Project=$ProjectFile" -WaitMutex -NoHotReloadFromIDE
$Code = $LASTEXITCODE

$Duration = [int]((Get-Date) - $Start).TotalSeconds
if ($Code -eq 0)
{
	Write-Host "Build succeeded in $Duration s." -ForegroundColor Green
}
else
{
	Write-Host "Build failed (code $Code) after $Duration s." -ForegroundColor Red
}
exit $Code
