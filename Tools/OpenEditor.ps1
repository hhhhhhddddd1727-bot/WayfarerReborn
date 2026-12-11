param([string]$EngineRoot='D:\UE_5.8')
$ProjectRoot=Split-Path $PSScriptRoot -Parent
& "$EngineRoot\Engine\Binaries\Win64\UnrealEditor.exe" "$ProjectRoot\WayfarerReborn.uproject" -DDC=InstalledNoZenLocalFallback "-LocalDataCachePath=$ProjectRoot\DerivedDataCache"
