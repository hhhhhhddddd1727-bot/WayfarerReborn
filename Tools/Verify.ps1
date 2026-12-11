param([string]$EngineRoot='D:\UE_5.8')
$ErrorActionPreference='Stop'
$ProjectRoot=Split-Path $PSScriptRoot -Parent
$Log=Join-Path $ProjectRoot 'Evidence\automation.log'
& "$EngineRoot\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$ProjectRoot\WayfarerReborn.uproject" -unattended -nullrhi -nosplash -DDC=InstalledNoZenLocalFallback "-LocalDataCachePath=$ProjectRoot\DerivedDataCache" '-ExecCmds=Automation RunTests Wayfarer.Milestone1' '-TestExit=Automation Test Queue Empty' "-ReportExportPath=$ProjectRoot\Evidence\Automation" "-abslog=$Log"
$Code=$LASTEXITCODE
$Text=Get-Content $Log -Raw
if($Code -ne 0 -or $Text -match 'Fatal error:|Result=\{Fail') { throw 'Unreal automation failed; inspect Evidence/automation.log' }
foreach($Name in @('CharacterBindings','PhysicalLocomotion')) {
    if($Text -notmatch "Result=\{Success\} Name=\{$Name\}") { throw "Missing successful final result for $Name" }
}
Write-Output 'WAYFARER_AUTOMATION_PASS: bindings and physical fixture only; visual/native-input/environment acceptance remains separate.'
