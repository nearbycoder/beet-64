$ErrorActionPreference = 'Stop'
$Root = Split-Path $PSScriptRoot
Push-Location $Root
try {
    New-Item -ItemType Directory -Force .tools | Out-Null
    $Compiler = if (Test-Path .tools\llvm\bin\clang++.exe) { '.tools\llvm\bin\clang++.exe' } else { 'clang++.exe' }
    & $Compiler -std=c++20 -Wall -Wextra -Werror -O2 -ISource/Beet64 Tests/Sim.cpp Source/Beet64/Garden.cpp Source/Beet64/Courses.cpp Source/Beet64/Challenges.cpp Source/Beet64/Boss.cpp Source/Beet64/Castle.cpp Source/Beet64/TideCourses.cpp Source/Beet64/SummitCourses.cpp -o .tools/simulation.exe
    if ($LASTEXITCODE) { throw 'Simulation build failed' }
    & .tools\simulation.exe
    if ($LASTEXITCODE) { throw 'Simulation failed' }
} finally {
    Pop-Location
}
