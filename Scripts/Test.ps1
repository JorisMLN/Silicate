# Runs the automation tests without a window and prints a summary.
# The project must be built first (.\Scripts\Build.ps1).
#
# Examples:
#   .\Scripts\Test.ps1                         # all Silicate tests
#   .\Scripts\Test.ps1 -Filter Silicate.Repair # a single system
#
# The full report is written to Saved\Automation\Report\index.json, and the
# engine log to Saved\Logs\Silicate.log.

param(
	[string] $Filter = 'Silicate'
)

. "$PSScriptRoot\Common.ps1"

$EngineRoot = Get-UnrealEngineRoot
$EditorCmd = Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$ReportDir = Join-Path $ProjectRoot 'Saved\Automation\Report'

if (Test-Path $ReportDir)
{
	Remove-Item $ReportDir -Recurse -Force
}

Write-Step "Tests '$Filter' with $EngineRoot"
$Start = Get-Date

# -NullRHI: no rendering; -TestExit: quit when the test queue is empty.
& $EditorCmd $ProjectFile `
	"-ExecCmds=Automation RunTests $Filter" `
	'-TestExit=Automation Test Queue Empty' `
	"-ReportExportPath=$ReportDir" `
	-unattended -nopause -NullRHI -nosplash -nosound -stdout -FullStdOutLogOutput |
	Where-Object { $_ -match 'LogAutomation|Error:|Fatal' }
$Code = $LASTEXITCODE

$Duration = [int]((Get-Date) - $Start).TotalSeconds
$ReportFile = Join-Path $ReportDir 'index.json'
if (-not (Test-Path $ReportFile))
{
	Write-Host "No report produced (code $Code): the editor could not run the tests. See Saved\Logs\Silicate.log." -ForegroundColor Red
	exit 1
}

# The report is UTF-8; read it explicitly with that encoding.
$Report = [System.IO.File]::ReadAllText($ReportFile, [System.Text.Encoding]::UTF8) | ConvertFrom-Json

Write-Step 'Results'
foreach ($Test in $Report.tests)
{
	$Ok = $Test.state -eq 'Success'
	$Mark = if ($Ok) { '[OK]  ' } else { '[FAIL]' }
	$Color = if ($Ok) { 'Green' } else { 'Red' }
	Write-Host "$Mark $($Test.fullTestPath)" -ForegroundColor $Color
	if (-not $Ok)
	{
		foreach ($Entry in $Test.entries)
		{
			if ($Entry.event.type -in @('Error', 'Warning'))
			{
				Write-Host "       $($Entry.event.type): $($Entry.event.message)"
			}
		}
	}
}

$Total = @($Report.tests).Count
Write-Host ""
Write-Host "$($Report.succeeded) passed, $($Report.failed) failed out of $Total, in $Duration s."

if ($Total -eq 0)
{
	Write-Host "No test matches the filter '$Filter'." -ForegroundColor Yellow
	exit 1
}
if ($Report.failed -gt 0)
{
	exit 1
}
exit 0
