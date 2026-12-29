<#
.SYNOPSIS
Builds and runs the input-only Beet 64 course and checkpoint regression.
.DESCRIPTION
Uses the standalone C++20 simulation at 120 Hz. No Unreal build or save
files are needed. Each course begins with empty progress. The tests cover
gameplay in the courses, excluding castle access, rendering and hardware
input. A failure reports the course, route step and simulation position.
.PARAMETER Course
Select one course from 1 to 24. By default all 24 run.
.PARAMETER DelayTicks
Wait this many 120 Hz ticks at the start to reproduce a moving-platform
or patrol timing. The delay is part of the input replay.
.PARAMETER Trace
Show waypoint arrivals, pickups, guardian hits and checkpoint results.
.PARAMETER Sweep
Test all 721 starts from zero to six seconds in single-tick steps. All
starts must finish. The times shown are for the immediate start.
.PARAMETER Compiler
Optional path or command for a C++20 Clang or GCC compiler. The default
uses the local LLVM installation first, then clang++ or g++ on PATH.
.EXAMPLE
./Scripts/Pilgrimage.ps1
.EXAMPLE
./Scripts/Pilgrimage.ps1 -Course 24 -Trace
.EXAMPLE
./Scripts/Pilgrimage.ps1 -Sweep
.EXAMPLE
./Scripts/Pilgrimage.ps1 -Course 6 -DelayTicks 135 -Trace
.EXAMPLE
./Scripts/Pilgrimage.ps1 -Compiler g++
#>
[CmdletBinding(DefaultParameterSetName='Run')]
param(
    [ValidateRange(1,24)] [int]$Course,
    [Parameter(ParameterSetName='Run')] [switch]$Trace,
    [Parameter(ParameterSetName='Run')] [ValidateRange(0,720)] [int]$DelayTicks,
    [Parameter(ParameterSetName='Sweep')] [switch]$Sweep,
    [string]$Compiler
)

$ErrorActionPreference = 'Stop'
$Root = Split-Path -Parent $PSScriptRoot
if ($Compiler) {
    $Compiler = (Get-Command $Compiler -CommandType Application -ErrorAction Stop).Source
}
Push-Location -LiteralPath $Root
try {
    if (-not $Compiler) {
        if (Test-Path -LiteralPath '.tools/llvm/bin/clang++.exe') {
            $Compiler = '.tools/llvm/bin/clang++.exe'
        } elseif (Get-Command clang++ -CommandType Application -ErrorAction SilentlyContinue) {
            $Compiler = 'clang++'
        } else {
            $Compiler = 'g++'
        }
    }
    $Sources = @(
        'Tests/Pilgrimage.cpp'
        'Source/Beet64/Garden.cpp'
        'Source/Beet64/Challenges.cpp'
        'Source/Beet64/Castle.cpp'
        'Source/Beet64/Boss.cpp'
        'Source/Beet64/Courses.cpp'
        'Source/Beet64/TideCourses.cpp'
        'Source/Beet64/SummitCourses.cpp'
    )
    New-Item -ItemType Directory -Force '.tools/Pilgrimage' | Out-Null
    $Binary = './.tools/Pilgrimage/Pilgrimage.exe'
    & $Compiler -std=c++20 -Wall -Wextra -Werror -O2 -ffp-contract=off -ISource/Beet64 @Sources -o $Binary
    if ($LASTEXITCODE) { throw 'Pilgrimage build failed' }
    $Options = @()
    if ($Course) { $Options += "$Course" }
    if ($Trace) { $Options += '--trace' }
    if ($DelayTicks) { $Options += @('--delay',"$DelayTicks") }
    if ($Sweep) { $Options += '--sweep' }
    & $Binary @Options
    if ($LASTEXITCODE) { throw 'Pilgrimage regression failed' }
} finally {
    Pop-Location
}
