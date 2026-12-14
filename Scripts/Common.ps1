# Functions shared by the scripts in Scripts/. Do not run directly:
# the other scripts load it with `. "$PSScriptRoot\Common.ps1"`.

$ErrorActionPreference = 'Stop'

# Repository root and project file.
$script:ProjectRoot = Split-Path -Parent $PSScriptRoot
$script:ProjectFile = Join-Path $ProjectRoot 'Silicate.uproject'

# Finds the Unreal engine folder (the one that contains Engine\).
# Search order:
#   1. the SILICATE_UE_ROOT environment variable (to force an engine);
#   2. the version requested by Silicate.uproject (EngineAssociation), looked up
#      in the registry (Launcher installs and registered engines).
function Get-UnrealEngineRoot
{
	if ($env:SILICATE_UE_ROOT)
	{
		if (-not (Test-Path (Join-Path $env:SILICATE_UE_ROOT 'Engine')))
		{
			throw "SILICATE_UE_ROOT points to '$env:SILICATE_UE_ROOT', which has no Engine folder."
		}
		return $env:SILICATE_UE_ROOT
	}

	$Association = (Get-Content $ProjectFile -Raw | ConvertFrom-Json).EngineAssociation
	$Installed = Get-InstalledUnrealEngines

	$Match = $Installed | Where-Object { $_.Version -eq $Association } | Select-Object -First 1
	if ($Match)
	{
		return $Match.Root
	}

	$List = ($Installed | ForEach-Object { "  - $($_.Version): $($_.Root)" }) -join "`n"
	if (-not $List) { $List = '  (none)' }
	throw @"
Unreal Engine $Association not found (version requested by Silicate.uproject).
Engines found on this machine:
$List
Install the right version through the Epic Games Launcher, or force an engine with:
  `$env:SILICATE_UE_ROOT = 'D:\Path\To\UE_5.x'
"@
}

# Lists the Unreal engines known to the registry: [Version, Root].
function Get-InstalledUnrealEngines
{
	$Engines = @()

	# Installs made by the Epic Games Launcher.
	foreach ($Key in Get-ChildItem 'HKLM:\SOFTWARE\EpicGames\Unreal Engine' -ErrorAction SilentlyContinue)
	{
		$Dir = (Get-ItemProperty $Key.PSPath -ErrorAction SilentlyContinue).InstalledDirectory
		if ($Dir -and (Test-Path (Join-Path $Dir 'Engine')))
		{
			$Engines += [pscustomobject]@{ Version = $Key.PSChildName; Root = $Dir }
		}
	}

	# Engines registered by the user (version name or identifier).
	$Builds = Get-ItemProperty 'HKCU:\Software\Epic Games\Unreal Engine\Builds' -ErrorAction SilentlyContinue
	if ($Builds)
	{
		foreach ($Prop in $Builds.PSObject.Properties | Where-Object { $_.Name -notlike 'PS*' })
		{
			if (Test-Path (Join-Path $Prop.Value 'Engine'))
			{
				$Engines += [pscustomobject]@{ Version = $Prop.Name; Root = $Prop.Value }
			}
		}
	}

	return $Engines
}

# Writes a section title, to keep the output readable.
function Write-Step([string] $Message)
{
	Write-Host ""
	Write-Host "== $Message" -ForegroundColor Cyan
}
