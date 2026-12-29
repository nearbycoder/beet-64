<#
.SYNOPSIS
Creates the 1080p60 input replay video. Build the editor target first.
.DESCRIPTION
Requires Clang with C++20, Python with NumPy and SciPy, FFmpeg with libx264,
and 32 GB free disk space. The output is Builds\Beet64-Gameplay.mp4. Raw
video is kept on failure, or when KeepFrames or ReuseFrames is set.
#>
param(
    [string]$Engine=$env:UE_59_ROOT,
    [switch]$KeepFrames,
    [switch]$ReuseFrames
)
$ErrorActionPreference='Stop'
$Root=Split-Path -Parent $PSScriptRoot
if (!$Engine) {
    $Engine=(Get-ItemProperty -Path 'HKCU:\Software\Epic Games\Unreal Engine\Builds' -ErrorAction SilentlyContinue).'5.9'
}
if (!$Engine) { $Engine='D:\Epic Games\UE_5.9' }
$Editor=Join-Path $Engine 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$Project=Join-Path $Root 'Beet64.uproject'
Push-Location -LiteralPath $Root
try {
    $Python=if (Test-Path .tools/py/Scripts/python.exe) {'.tools/py/Scripts/python.exe'} else {'python.exe'}
    $FFmpeg=(Get-Command ffmpeg.exe -CommandType Application).Source
    $Probe=(Get-Command ffprobe.exe -CommandType Application).Source
    $Raw=Join-Path $Root 'Saved\Footage\Reel.bgra'
    New-Item -ItemType Directory -Force .tools/Pilgrimage,Builds | Out-Null
    if (!$ReuseFrames) {
        if ((Get-Item -LiteralPath $Root).PSDrive.Free -lt 32GB) { throw '32 GB free space required for raw BGRA.' }
        $Compiler=if (Test-Path '.tools/llvm/bin/clang++.exe') {'.tools/llvm/bin/clang++.exe'} else {'clang++.exe'}
        $Sources=@('Tests/Reel.cpp','Source/Beet64/Garden.cpp','Source/Beet64/Courses.cpp','Source/Beet64/Castle.cpp',
            'Source/Beet64/Challenges.cpp','Source/Beet64/TideCourses.cpp','Source/Beet64/SummitCourses.cpp','Source/Beet64/Boss.cpp')
        & $Compiler -std=c++20 -O2 -ffp-contract=off -ISource/Beet64 @Sources -o .tools/Pilgrimage/Record.exe
        if ($LASTEXITCODE) { throw 'Failed to compile the input recorder' }
        & .tools/Pilgrimage/Record.exe
        if ($LASTEXITCODE) { throw 'Input recorder failed' }
        & "$Root\Scripts\Viewport.ps1" -Engine $Engine -Views Reel
    }
    & $Editor $Project -run=pythonscript "-script=$Root\Scripts\ExportMix.py" -unattended -nop4 -nosplash -nullrhi -stdout -NoLogTimes -FullStdOutLogOutput *> .tools/ExportMix.log
    if ($LASTEXITCODE) { throw 'Cannot export game audio. See .tools/ExportMix.log' }
    & $Python Scripts/ReelMix.py
    if ($LASTEXITCODE) { throw 'Cannot mix the recording' }
    $FrameCount=[int]((Get-Item -LiteralPath $Raw).Length/(1920*1080*4))
    $Filter="scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p,fade=t=out:s=$($FrameCount-20):n=20"
    $Work=Join-Path $Root 'Saved\Footage\Edit.mp4'
    & $FFmpeg -hide_banner -v error -y -f rawvideo -pixel_format bgra -video_size 1920x1080 -framerate 60 -i $Raw -i Saved/Footage/Reel.wav -vf $Filter -color_primaries bt709 -colorspace bt709 -color_trc bt709 -c:v libx264 -preset fast -crf 16 -threads 10 -pix_fmt yuv420p -c:a aac -b:a 192k -movflags +faststart -shortest -metadata 'title=Beet 64 | Rootspire Castle and eight paintings' $Work
    if ($LASTEXITCODE) { throw 'Encoding failed' }
    $Media=(& $Probe -v error -show_streams -of json $Work | Out-String | ConvertFrom-Json).streams
    if ($Media.Count -ne 2 -or $Media[0].nb_frames -ne $FrameCount -or $Media[0].avg_frame_rate -ne '60/1' -or $Media[1].sample_rate -ne '48000') { throw 'Recording is incomplete' }
    & $FFmpeg -v error -xerror -i $Work -f null -
    if ($LASTEXITCODE) { throw 'Decode verification failed' }
    Move-Item -LiteralPath $Work -Destination "$Root\Builds\Beet64-Gameplay.mp4" -Force
    if (!$KeepFrames -and !$ReuseFrames) { Remove-Item -LiteralPath $Raw }
    Write-Output "Verified $FrameCount frames in Builds\Beet64-Gameplay.mp4"
} finally { Pop-Location }
