# Supply Unreal's SwarmInterface with Microsoft's .NET 4.6.2 SDK headers on
# Build Tools-only machines. No Visual Studio or global registry changes.
$ErrorActionPreference = 'Stop'
$ToolsPath = Join-Path (Split-Path $PSScriptRoot) '.tools'
$Kit = Join-Path $ToolsPath 'SDKs\HostWin64\Win64\Windows Kits\NETFXSDK\4.6.2'
$Cache = Join-Path $ToolsPath 'NetFxFiles'
$Cab = Join-Path $ToolsPath 'netfx.cab'
$Hash = 'efa71d8fa8e5711d8fc6a7a1bfa761bb9cd97760dea0eb4b779bbadef8b49a6c'
New-Item -ItemType Directory -Force $Cache,"$Kit\Include\um","$Kit\Lib\um\x64" | Out-Null
if (!(Test-Path $Cab)) {
    Invoke-WebRequest "https://download.visualstudio.microsoft.com/download/pr/3e04be02-cc29-4ce0-aea5-2ad7c040b6f9/$Hash/sdk_tools462.cab" -OutFile $Cab -UseBasicParsing
}
if ((Get-FileHash $Cab).Hash -ne $Hash) { throw 'Unexpected .NET SDK payload' }
& "$env:WINDIR\System32\expand.exe" $Cab '-F:SDK_netfx_*' $Cache | Out-Null
Get-ChildItem -LiteralPath $Cache -File | ForEach-Object {
    if ($_.Name -match '^SDK_netfx_headers_(.+)_F$') { Copy-Item -LiteralPath $_.FullName -Destination "$Kit\Include\um\$($Matches[1])" -Force }
    if ($_.Name -match '^SDK_netfx_libs_amd64_(.+)_F$') { Copy-Item -LiteralPath $_.FullName -Destination "$Kit\Lib\um\x64\$($Matches[1])" -Force }
}
if (!(Test-Path "$Kit\Include\um\mscoree.h") -or !(Test-Path "$Kit\Lib\um\x64\mscoree.lib")) { throw 'Incomplete .NET SDK' }
