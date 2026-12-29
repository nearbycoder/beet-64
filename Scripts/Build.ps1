param(
    [ValidateSet('Editor','Game','Package')][string]$Target='Editor',
    [string]$Engine=$env:UE_59_ROOT
)
$ErrorActionPreference = 'Stop'
$Root = Split-Path $PSScriptRoot
if (!$env:UE_SDKS_ROOT -and (Test-Path "$Root\.tools\SDKs\HostWin64\Win64\Windows Kits\NETFXSDK\4.6.2\Include\um\mscoree.h")) {
    $env:UE_SDKS_ROOT = "$Root\.tools\SDKs"
}
$Project = Join-Path $Root "Beet64.uproject"
if (!$Engine) {
    $Engine = (Get-ItemProperty -Path 'HKCU:\Software\Epic Games\Unreal Engine\Builds' -ErrorAction SilentlyContinue).'5.9'
}
if (!$Engine) { $Engine = 'D:\Epic Games\UE_5.9' }
$Batch = Join-Path $Engine 'Engine\Build\BatchFiles'
if ($Target -eq 'Package') {
    & "$Batch\RunUAT.bat" -WaitForUATMutex BuildCookRun "-project=$Project" -noP4 -platform=Win64 -clientconfig=Shipping -build -cook -stage -prereqs -pak -iostore -compressed -nodebuginfo -archive "-archivedirectory=$Root\Builds" -unattended -utf8output -nocompileeditor
} else {
    $Name = if ($Target -eq 'Editor') { 'Beet64Editor' } else { 'Beet64' }
    & "$Batch\Build.bat" $Name Win64 Development "-Project=$Project" -WaitMutex -NoHotReloadFromIDE -MaxParallelActions=5
}
exit $LASTEXITCODE
