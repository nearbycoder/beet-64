<#
.SYNOPSIS
Runs non-shipping Beet 64 viewport checks or captures on an offscreen GPU.
.EXAMPLE
.\Scripts\Viewport.ps1 -Views Inputs,Crossings,Benchmark
.EXAMPLE
.\Scripts\Viewport.ps1 -Views 'PadGuide+TouchLevel0+Result' -Width 1200 -Height 900
#>
param(
    [string[]]$Views = @('Inputs','Crossings'),
    [ValidateRange(640,7680)][int]$Width=1920,
    [ValidateRange(360,4320)][int]$Height=1080,
    [string]$Engine=$env:UE_59_ROOT
)
$ErrorActionPreference='Stop'
$Root=Split-Path -Parent $PSScriptRoot
if (!$Engine) {
    $Engine=(Get-ItemProperty -Path 'HKCU:\Software\Epic Games\Unreal Engine\Builds' -ErrorAction SilentlyContinue).'5.9'
}
if (!$Engine) { $Engine='D:\Epic Games\UE_5.9' }
$Editor=Join-Path $Engine 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$Project=Join-Path $Root 'Beet64.uproject'
if (!(Test-Path -LiteralPath $Editor)) { throw 'Set UE_59_ROOT to the Unreal Engine installation.' }
$Checks=@{
    Inputs=@('Controls KeyboardMouse PASS','Controls Xbox PASS','Controls Touch PASS','Controls Handoff PASS','Controls Tuning PASS')
    Crossings=@('Crossing 24 PASS','Crossings PASS')
    Pacing=@('Camera wall |','Pacing PASS')
    Benchmark=@('Voyage PASS')
    Voyage=@('Voyage PASS')
    Reel=@('Reel finish')
    Proof=@('Reel finish')
}
New-Item -ItemType Directory -Force "$Root\.tools" | Out-Null
foreach ($View in $Views) {
    if ($View -notmatch '^[a-zA-Z0-9+]+$') { throw "Invalid photo name $View" }
    $Log=Join-Path $Root ".tools\$View.log"
    $EngineLog=Join-Path $Root ".tools\$View-engine.log"
    Write-Output "Running $View at $Width x $Height"
    & $Editor $Project -game -NoSound -NoSplash -NoP4 -Unattended -RenderOffscreen -Windowed -ForceRes "-ResX=$Width" "-ResY=$Height" "-BeetShot=$View" -NoScreenMessages -FixedSeed -stdout -FullStdOutLogOutput "-abslog=$EngineLog" *> $Log
    $Exit=$LASTEXITCODE
    $Lines=Get-Content -LiteralPath $Log
    $Lines | Select-String -Pattern 'LogTemp: (Display|Error): (Controls |Pacing |Camera wall |Crossing|Voyage |Reel (cut|finish))|Fatal error:|Ensure condition failed' | ForEach-Object Line
    if ($Exit -ne 0 -or ($Lines -match '(Fatal error:|Ensure condition failed|LogTemp: Error:)')) { throw "Check failed. See $Log" }
    foreach ($Marker in $Checks[$View]) {
        if (!($Lines -match [regex]::Escape($Marker))) { throw "Missing '$Marker' in $Log" }
    }
}
