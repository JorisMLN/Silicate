# Checks that the machine can build Silicate: Unreal engine, MSVC compiler
# (Visual Studio) and Windows SDK, compared to the versions the engine requires.
# Changes nothing. Run it when a build fails for no obvious reason.

. "$PSScriptRoot\Common.ps1"

$Problems = 0
function Write-Ok([string] $Message) { Write-Host "[OK]   $Message" -ForegroundColor Green }
function Write-Bad([string] $Message) { Write-Host "[FAIL] $Message" -ForegroundColor Red; $script:Problems++ }

# Compares two version numbers ("14.44.35207", "10.0.22621.0").
function Test-VersionAtLeast([string] $Found, [string] $Required)
{
	return [version]$Found -ge [version]$Required
}

Write-Step 'Unreal engine'
try
{
	$EngineRoot = Get-UnrealEngineRoot
	Write-Ok "Engine found: $EngineRoot"
}
catch
{
	Write-Bad $_.Exception.Message
	exit 1
}

# The engine's requirements live in this file: we do not copy them here.
$SdkFile = Join-Path $EngineRoot 'Engine\Config\Windows\Windows_SDK.json'
$Req = Get-Content $SdkFile -Raw | ConvertFrom-Json

Write-Step 'Visual Studio and the MSVC compiler'
# Read the install folders directly (vswhere may see nothing if the Visual
# Studio installer has lost track of an install).
$Msvc = @()
foreach ($Base in @($env:ProgramFiles, ${env:ProgramFiles(x86)}))
{
	foreach ($ToolsDir in Get-ChildItem "$Base\Microsoft Visual Studio\*\*\VC\Tools\MSVC" -Directory -ErrorAction SilentlyContinue)
	{
		foreach ($Version in Get-ChildItem $ToolsDir.FullName -Directory)
		{
			Write-Host "       MSVC $($Version.Name) in $($ToolsDir.Parent.Parent.Parent.FullName)"
			$Msvc += $Version.Name
		}
	}
}
$GoodMsvc = $Msvc | Where-Object { Test-VersionAtLeast $_ $Req.MinimumVisualCppVersion }
if ($GoodMsvc)
{
	Write-Ok "MSVC $($GoodMsvc -join ', ') (minimum $($Req.MinimumVisualCppVersion))"
}
else
{
	$Found = if ($Msvc) { $Msvc -join ', ' } else { 'none' }
	Write-Bad "MSVC too old or missing (found: $Found; minimum $($Req.MinimumVisualCppVersion), preferred: $($Req.PreferredVisualCppVersions -join ' or '))."
	Write-Host "       Update Visual Studio 2022 (17.14 minimum) through the Visual Studio Installer."
}

Write-Step 'Windows SDK'
$KitsDir = "${env:ProgramFiles(x86)}\Windows Kits\10\Include"
$Sdks = @()
if (Test-Path $KitsDir)
{
	$Sdks = Get-ChildItem $KitsDir -Directory | Where-Object { $_.Name -match '^10\.' } | ForEach-Object { $_.Name }
}
$GoodSdk = $Sdks | Where-Object { Test-VersionAtLeast $_ $Req.MinVersion }
if ($GoodSdk)
{
	Write-Ok "Windows SDK $($GoodSdk -join ', ') (minimum $($Req.MinVersion))"
}
else
{
	$Found = if ($Sdks) { $Sdks -join ', ' } else { 'none' }
	Write-Bad "Windows SDK too old (found: $Found; minimum $($Req.MinVersion), preferred: $($Req.MainVersion))."
	Write-Host "       In the Visual Studio Installer, tick 'Windows 11 SDK ($($Req.MainVersion))' under Individual components."
}

Write-Step 'Summary'
if ($Problems -eq 0)
{
	Write-Host 'Everything is ready to build.' -ForegroundColor Green
	exit 0
}
Write-Host "$Problems problem(s) to fix before building." -ForegroundColor Red
exit 1
