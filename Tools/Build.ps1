param([string]$EngineRoot='D:\UE_5.8', [switch]$Package)
$ErrorActionPreference='Stop'
$ProjectRoot=Split-Path $PSScriptRoot -Parent
$Project=Join-Path $ProjectRoot 'WayfarerReborn.uproject'
& "$EngineRoot\Engine\Build\BatchFiles\Build.bat" WayfarerRebornEditor Win64 Development "-Project=$Project" -gather -WaitMutex -NoHotReloadFromIDE
if($LASTEXITCODE -ne 0) { throw "Editor compilation failed ($LASTEXITCODE)" }
if($Package) {
    & "$EngineRoot\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun "-project=$Project" -noP4 -platform=Win64 -clientconfig=Development -build -cook -stage -pak -archive "-archivedirectory=$ProjectRoot\Builds" -utf8output
    if($LASTEXITCODE -ne 0) { throw "Packaging failed ($LASTEXITCODE)" }
}
