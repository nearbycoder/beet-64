<#
.SYNOPSIS
Compile Beet 64's Bloodshot scenes and verify the six game meshes.
.DESCRIPTION
Uses a project-local checkout of anomalyco/bloodshot set up with its Windows
toolchain. Regenerates eleven effects in its target directory. By default the
game assets are left untouched. Use -UpdateMeshes to replace both mesh files.
#>
param([switch]$UpdateMeshes)
$ErrorActionPreference='Stop'
$Root=Split-Path -Parent $PSScriptRoot
$Studio=Join-Path $Root '.tools\bloodshot'
if (!(Test-Path "$Studio\target\win\env.ps1")) {
    throw 'Prepare .tools\bloodshot with scripts\windows-setup.ps1 as described in README.md.'
}
$Python=if (Test-Path "$Root\.tools\py\Scripts\python.exe") {
    "$Root\.tools\py\Scripts\python.exe"
} else { (Get-Command python.exe -CommandType Application).Source }
$OldPath=$env:Path
$OldBash=$env:BLOOD_BASH
Push-Location -LiteralPath $Studio
try {
    if (!$env:BLOOD_BASH -and (Test-Path "$env:USERPROFILE\scoop\apps\git\current\bin\bash.exe")) {
        $env:BLOOD_BASH="$env:USERPROFILE\scoop\apps\git\current\bin\bash.exe"
    }
    $env:Path="$Studio\target\win\bin;$Root\.tools\llvm\bin;$env:Path"
    foreach($Name in @('nursery','sprouts')) {
        $Source="$Root\Art\$Name.blood"
        $Film="src\examples\flagship\$Name.blood"
        if (!(Test-Path $Film) -or (Get-FileHash $Film).Hash -ne (Get-FileHash $Source).Hash) {
            Copy-Item -LiteralPath $Source -Destination $Film -Force
        }
        & .\scripts\bloodshot.cmd build $Name
        if ($LASTEXITCODE) { throw "Could not compile $Name" }
    }
    & .\target\nursery.exe --export-glb target/nursery.glb --at f0
    if ($LASTEXITCODE) { throw 'GLB export failed' }
    $GLB=Join-Path $Studio 'target\nursery.glb'
    $Arguments=@('--source',$GLB)
    if (!$UpdateMeshes) { $Arguments+='--verify' }
    & $Python "$PSScriptRoot\Nursery.py" @Arguments
    if ($LASTEXITCODE) { throw 'Mesh conversion or verification failed' }
    if ($UpdateMeshes) { Copy-Item -LiteralPath $GLB -Destination "$Root\Art\nursery.glb" -Force }
    & .\target\sprouts.exe
    if ($LASTEXITCODE) { throw 'Sound effect export failed' }
    foreach($Clip in @('Bell','Bounce','Button','Flower','Hop','Land','Ouch','Seed','Splash','Swoosh','Thud')) {
        $Wave=[IO.File]::ReadAllBytes("$Studio\target\$Clip.wav")
        if ($Wave.Length -le 44 -or [Text.Encoding]::ASCII.GetString($Wave,0,4) -ne 'RIFF' -or
            [Text.Encoding]::ASCII.GetString($Wave,8,4) -ne 'WAVE' -or [BitConverter]::ToInt32($Wave,24) -ne 48000) {
            throw "Invalid 48 kHz effect $Clip"
        }
    }
    Write-Output 'Built 11 sound effects at 48 kHz in .tools\bloodshot\target.'
} finally {
    Pop-Location
    $env:Path=$OldPath
    $env:BLOOD_BASH=$OldBash
}
